#include "vdp/vdp.h"
#include "ports/ports.h"
#include "vdp/vram.h"
#include <intrin.h>
#include <stdio.h>

#define VISIBLE_SCREEN_HEIGHT 192
#define TOTAL_SCREEN_HEIGHT 262
#define FRAME_INTERRUPT_ENABLED (vdp.registers[1] & (1 << 5))
#define LINE_INTERRUPT_ENABLED (vdp.registers[0] & (1 << 4))
vdp_t vdp;
video_data_t video_data[WIDTH][HEIGHT];

void init_vdp() {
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
    line_constructor(vdp.v_counter);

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



void construct_background_tiles(int line)
{
    int tile_row = line / 8; // each tile is 8 pixels high
    int row_inside = line % 8; // row inside the tile
    for (int tile_x = 0; tile_x < 32; tile_x++) // 32 tiles per row (256 / 8)
    {
        tile_t tile = get_tile(tile_x, tile_row);
        pattern_t pat = get_pattern(tile.pattern_index);

        // vertical flip
        int row = tile.v_flip ? (7 - row_inside) : row_inside;

        // tile row's 4 bits
        byte b0 = pat.rows[row][0];
        byte b1 = pat.rows[row][1];
        byte b2 = pat.rows[row][2];
        byte b3 = pat.rows[row][3];

        for (int pixel_x = 0; pixel_x < 8; pixel_x++)
        {
            int screen_x = (tile_x * 8) + pixel_x;

            // horizontal flip
            int bit = tile.h_flip ? pixel_x : (7 - pixel_x);

            // get pixel value from the bits
            byte pixel =
                    ((b0 >> bit) & 1) |
                    (((b1 >> bit) & 1) << 1) |
                    (((b2 >> bit) & 1) << 2) |
                    (((b3 >> bit) & 1) << 3);


            if (pixel == 0) continue; // pixel is transparent
            // set priority and color
            video_data[screen_x][line].priority = tile.priority;
            byte color = get_color(pixel, tile.palette);
            video_data[screen_x][line].RR = (color & 0b00000011);
            video_data[screen_x][line].GG = (color >> 2) & 3;
            video_data[screen_x][line].BB = (color >> 4) & 3;
        }
    }
}

byte get_sprite_pixel(sprite_t sprite, int line, int px)
{
    pattern_t pattern = get_sprite_pattern(sprite.pattern_index);

    // calculate which row in the sprite tile we are rendering
    int row_inside_tile = line - sprite.vert_pos;

    // get the 4 bits for that row
    byte b0 = pattern.rows[row_inside_tile][0];
    byte b1 = pattern.rows[row_inside_tile][1];
    byte b2 = pattern.rows[row_inside_tile][2];
    byte b3 = pattern.rows[row_inside_tile][3];

    int bit = 7 - px;

    byte pixel =
            ((b0 >> bit) & 1) |
            (((b1 >> bit) & 1) << 1) |
            (((b2 >> bit) & 1) << 2) |
            (((b3 >> bit) & 1) << 3);

    return pixel; // 0 = transparent
}


void construct_sprites(int line)
{
    int sprite_counter = 0;

    for (int i = 0; i < 64; i++)
    {
        sprite_t sprite = get_sprite(i);
        if (sprite.vert_pos == 0xD0) break;
        byte x = sprite.horiz_pos;
        byte y = sprite.vert_pos;

        if (!(y > line - 8 && y < line)) continue;
        sprite_counter++;
        if (sprite_counter > 8)
        {
            // TODO: set OVR flag
            break;
        }

        for (int px = 0; px < 8; px++)
        {
            byte pixel = get_sprite_pixel(sprite, line, px);
            if (pixel == 0) continue; // transparent pixel

            int screen_x = x + px;
            int screen_y = line;

            if (video_data[screen_x][screen_y].collision)
            {
                // TODO: set COL flag
                continue;
            }

            if (video_data[screen_x][screen_y].priority) continue;

            video_data[screen_x][screen_y].collision = 1;
            byte color = get_color(pixel, false);
            video_data[screen_x][screen_y].RR = (color & 0b11);
            video_data[screen_x][screen_y].GG = (color >> 2) & 3;
            video_data[screen_x][screen_y].BB = (color >> 4) & 3;
        }


    }
}

void line_constructor(int line)
{
    if (line < 0 || line >= HEIGHT) return;
    memset(video_data + line, 0, sizeof(video_data_t) * HEIGHT);
    construct_background_tiles(line);
    construct_sprites(line);
}