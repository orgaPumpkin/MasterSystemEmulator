#include <stdio.h>
#include "vdp/vdp.h"
#include "ports/ports.h"
#include "vdp/vram.h"
#include "gui/gui.h"


#define VISIBLE_SCREEN_HEIGHT 192
#define TOTAL_SCREEN_HEIGHT 262
#define FRAME_INTERRUPT_ENABLED (vdp.registers[1] & (1 << 5))
#define LINE_INTERRUPT_ENABLED (vdp.registers[0] & (1 << 4))
vdp_t vdp;

video_data_t video_data[HEIGHT][WIDTH];
void init_vdp()
{
    // Initialize VDP registers to power-on values
    vdp.registers[0] = 0x36;
    vdp.registers[1] = 0xA0;
    vdp.registers[2] = 0xFF;
    vdp.registers[3] = 0xFF;
    vdp.registers[4] = 0xFF;
    vdp.registers[5] = 0xFF;
    vdp.registers[6] = 0xFB;
    vdp.registers[7] = 0x00;
    vdp.registers[8] = 0x00;
    vdp.registers[9] = 0x00;
    vdp.registers[0xA] = 0xFF;
    vdp.line_int_counter = vdp.registers[0xA];
    vdp.v_counter = 0;
    vdp.pending_interrupt = 0;
}

// return: is there an interrupt waiting
bool run_vdp()
{
    line_constructor();

    vdp.pending_interrupt |= gen_vdp_interrupt();

    vdp.v_counter = (vdp.v_counter + 1) % TOTAL_SCREEN_HEIGHT;  // increment vertical counter
    return vdp.pending_interrupt;
}

bool gen_vdp_interrupt()
{
    bool new_interrupt = 0;

    // reload line interrupt counter if out of visible screen
    if (vdp.v_counter > VISIBLE_SCREEN_HEIGHT) {
        vdp.line_int_counter = vdp.registers[0xA];
    }

    // if last line in frame and frame int enabled
    if (vdp.v_counter == VISIBLE_SCREEN_HEIGHT && FRAME_INTERRUPT_ENABLED) {
        set_vdp_status_bit(7);  // set frame interrupt flag
        new_interrupt = 1;  // assert interrupt
    }

    // if line interrupt counter reaches zero
    if (vdp.line_int_counter == 0) {
        vdp.line_int_counter = vdp.registers[0xA];  // reload line interrupt counter
        if (LINE_INTERRUPT_ENABLED) {
            new_interrupt = 1;  // assert interrupt
        }

    } else {
        vdp.line_int_counter--;  // decrement line interrupt counter
    }

    return new_interrupt;
}

void clear_vdp_interrupt()
{
    vdp.pending_interrupt = 0;
}


void construct_background_tiles()
{
    int tile_y = vdp.v_counter / 8; // each tile is 8 pixels high
    int row_in_tile = vdp.v_counter % 8; // row inside the tile

    for (int tile_x = 0; tile_x < 32; tile_x++) // 32 tiles per row (256 / 8)
    {
        tile_t tile = get_tile(tile_x, tile_y);
        pattern_t pat = get_pattern(tile.pattern_index);

        if (tile.v_flip) row_in_tile = 7 - row_in_tile;
        // pixel bytes
        for (int i = 0; i < 4; i++)
        {
            // pixel
            for (int j = 0; j < 2; j++)
            {
                // 0000 0000 0000 FF FF :8p
                int px = i * 2 + j;
                int screen_x = (tile_x * 8) + px;


                int bit = tile.h_flip ? px : 7 - px;
                byte cram_index = 0;
                for (int p = 0; p < 4; p++) cram_index |= ((pat.data[row_in_tile][p] >> bit) & 1) << p;

//                byte cram_index = pat.data[row_in_tile][tile.h_flip ? 7 - i : i];
//                // one tile from msb, one from lsb, when h_flip, order is reversed
//                cram_index = (tile.h_flip == !j) ? cram_index >> 4 : cram_index & 0b1111;

                if (cram_index == 0)
                {
                    video_data[vdp.v_counter][screen_x].priority = 0;
                    continue; // transparent pixel
                }
                byte color = get_color(cram_index, tile.palette);

                // write to video data
                video_data[vdp.v_counter][screen_x].priority = tile.priority;
                video_data[vdp.v_counter][screen_x].RR = (color & 3);
                video_data[vdp.v_counter][screen_x].GG = (color >> 2) & 3;
                video_data[vdp.v_counter][screen_x].BB = (color >> 4) & 3;

            }
        }
    }
}

byte get_sprite_pixel(sprite_t sprite, int px)
{
    pattern_t pattern = get_sprite_pattern(sprite.pattern_index);

    // calculate which row in the sprite tile we are rendering
    int row_inside_tile = vdp.v_counter - sprite.vert_pos;

    // get the 4 bits for that row
    byte b0 = pattern.data[row_inside_tile][0];
    byte b1 = pattern.data[row_inside_tile][1];
    byte b2 = pattern.data[row_inside_tile][2];
    byte b3 = pattern.data[row_inside_tile][3];

    int bit = 7 - px;

    byte pixel =
            ((b0 >> bit) & 1) |
            (((b1 >> bit) & 1) << 1) |
            (((b2 >> bit) & 1) << 2) |
            (((b3 >> bit) & 1) << 3);

    return pixel; // 0 = transparent
}


void construct_sprites()
{
    int sprite_counter = 0;

    for (int i = 0; i < 64; i++)
    {
        sprite_t sprite = get_sprite(i);
        if (sprite.vert_pos == 0xD0) break;
        byte x = sprite.horiz_pos;
        byte y = sprite.vert_pos;

        if (!(y > vdp.v_counter - 8 && y < vdp.v_counter)) continue;
        sprite_counter++;
        if (sprite_counter > 8)
        {
            // TODO: set OVR flag
            break;
        }

        for (int px = 0; px < 8; px++)
        {
            byte pixel = get_sprite_pixel(sprite, px);
            if (pixel == 0) continue; // transparent pixel

            int screen_x = x + px;
            int screen_y = vdp.v_counter;

            if (video_data[screen_y][screen_x].collision)
            {
                // TODO: set COL flag
                continue;
            }

            if (video_data[screen_y][screen_x].priority) continue;

            video_data[screen_y][screen_x].collision = 1;
            byte color = get_color(pixel, false);
            video_data[screen_y][screen_x].RR = (color & 3);
            video_data[screen_y][screen_x].GG = (color >> 2) & 3;
            video_data[screen_y][screen_x].BB = (color >> 4) & 3;
        }


    }
}

void line_constructor()
{
    if (vdp.v_counter < 0 || vdp.v_counter >= HEIGHT) return;
    for (int x = 0; x < WIDTH; x++)
        video_data[vdp.v_counter][x] = (video_data_t){0};
    construct_background_tiles();
    construct_sprites();
}