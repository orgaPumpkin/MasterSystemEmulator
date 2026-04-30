#include <stdio.h>
#include "vdp/vdp.h"
#include "ports/ports.h"
#include "vdp/vram.h"
#include "gui/video.h"


#define VISIBLE_SCREEN_HEIGHT 192
#define TOTAL_SCREEN_HEIGHT 313
#define FRAME_INTERRUPT_ENABLED (vdp.registers[1] & (1 << 5))
#define LINE_INTERRUPT_ENABLED (vdp.registers[0] & (1 << 4))
vdp_t vdp;

video_data_t video_data[HEIGHT][WIDTH];
// output: initializes VDP registers and state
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
    vdp.received_first_byte = false;
}


// input: screen coordinates, color byte, and priority flag
// output: writes one pixel to the video buffer
void render_tile(int y, int x, int color, int priority)
{
    video_data[y][x].RR = color & 3;
    video_data[y][x].GG = (color >> 2) & 3;
    video_data[y][x].BB = (color >> 4) & 3;
    video_data[y][x].priority = priority;
}

// output: renders the current scanline's background tiles to the video buffer
void construct_background_tiles()
{
    int h_scroll_lock = (vdp.registers[0] & (1 << 6)) != 0;
    int v_scroll_lock = (vdp.registers[0] & (1 << 7)) != 0;

    // scrolling registers
    int h_scroll = vdp.registers[8];
    int v_scroll = vdp.registers[9];

    int scrolled_v = (vdp.v_counter + v_scroll) % 224; // vertical scroll wraps every 224 pixels ((24 visible tiles + 4 offscreen) * 8 pixels)
    int unscrolled_v = vdp.v_counter % 224;


    for (int tile_x = 0; tile_x < 32; tile_x++) // 32 tiles per row (256 / 8)
    {
        for (int px = 0; px < 8; px++)
        {
            int screen_x = (tile_x * 8) + px;

            // apply horizontal scroll (if not locked)
            if (!(h_scroll_lock && vdp.v_counter <16))
                screen_x = (screen_x + h_scroll) % 256; // horizontal scroll wraps every 256 pixels

            // lock vertical scroll if enabled and past 192 pixels (tiles 24 - 31)
            int v = scrolled_v;
            if (v_scroll_lock && screen_x >= 192)
                v = unscrolled_v;

            int tile_y = v / 8; // each tile is 8 pixels high
            int row_in_tile = v % 8; // row inside the tile

            tile_t tile = get_tile(tile_x, tile_y);
            pattern_t pat = get_pattern(tile.pattern_index);

            // calculate row according to vertical flip
            int actual_row = tile.v_flip ? 7 - row_in_tile : row_in_tile;


            int bit = tile.h_flip ? px : 7 - px;
            byte cram_index = 0;
            for (int p = 0; p < 4; p++) cram_index |= ((pat.data[actual_row][p] >> bit) & 1) << p;

            if ((vdp.registers[0] & (1 << 5)) && screen_x < 8)
            {
                cram_index = vdp.registers[7] & 0x0F;
                render_tile(vdp.v_counter, screen_x, get_color(cram_index, 1), tile.priority);
                continue;
            }

            if (cram_index == 0)
            {
                // use backdrop color for transparent pixels (lower 4 bits)
                byte backdrop_color = get_color(vdp.registers[7] & 0x0F, 0);
                render_tile(vdp.v_counter, screen_x, backdrop_color, 0);
                continue;
            }

            byte color = get_color(cram_index, tile.palette);

            // write to video data
            render_tile(vdp.v_counter, screen_x, color, tile.priority);

        }
    }
}

// input: a sprite, x offset and y offset in the sprite
// output: a 4 bit pixel color index from the sprite pattern
byte get_sprite_pixel(sprite_t sprite, int x_in_sprite, int y_in_sprite)
{
    pattern_t pattern = get_sprite_pattern(sprite.pattern_index);
    int pixel = 0;
    int bit = 7 - x_in_sprite;

    byte* line = pattern.data[y_in_sprite];

    for (int byte_in_row = 0; byte_in_row < 4; byte_in_row++) {
        pixel |= ((line[byte_in_row] >> bit) & 1) << byte_in_row;
    }

    return pixel;
}


// output: renders visible scanline sprites and updates collision/overflow flags
void construct_sprites()
{
    int sprite_counter = 0;
    bool expand_sprite = (vdp.registers[1] & (1 << 1)) != 0; // check if sprite size is 8x16
    for (int i = 0; i < 64; i++)
    {
        sprite_t sprite = get_sprite(i);
        if (sprite.vert_pos == 0xD0) break;
        byte x = sprite.horiz_pos;
        int y = sprite.vert_pos + 1;
        if (y > 0xF0) y -= 256; // wrap around for out of bound clipping
        int sprite_height = expand_sprite ? 16 : 8;

        if (!(y > vdp.v_counter - sprite_height && y <= vdp.v_counter)) continue;
        sprite_counter++;
        if (sprite_counter > 8)
        {
            set_vdp_status_bit(6);
            break;
        }

        int row_inside_sprite = vdp.v_counter - y; // which row inside the sprite are we rendering

        for (int px = 0; px < 8; px++)
        {
            byte pixel;
            if (expand_sprite && row_inside_sprite >= 8)
            {
                // bottom half of 16x8 sprite
                sprite_t bottom_sprite = sprite;
                bottom_sprite.pattern_index++;
                pixel = get_sprite_pixel(bottom_sprite, px, row_inside_sprite - 8);
            }
            else pixel = get_sprite_pixel(sprite, px, row_inside_sprite); // top half of 16x8 or normal 8x8 sprite

            int screen_x = x + px;
            int screen_y = vdp.v_counter;
            if ((vdp.registers[0] & (1 << 5)) && screen_x < 8)
                pixel = vdp.registers[7] & 0x0F;
            if (pixel == 0) continue; // transparent pixel

            if (video_data[screen_y][screen_x].collision)
            {
                set_vdp_status_bit(5);
                continue;
            }

            if (video_data[screen_y][screen_x].priority) continue;

            video_data[screen_y][screen_x].collision = 1;
            byte color = get_color(pixel, 1);
            video_data[screen_y][screen_x].RR = color & 3;
            video_data[screen_y][screen_x].GG = (color >> 2) & 3;
            video_data[screen_y][screen_x].BB = (color >> 4) & 3;
        }


    }
}

// output: builds one scanline of background and sprite pixels
void line_constructor()
{
    if (vdp.v_counter < 0 || vdp.v_counter >= HEIGHT) return;
    bool screen_enabled = (vdp.registers[1] & (1 << 6));

    for (int x = 0; x < WIDTH; x++)
        video_data[vdp.v_counter][x] = (video_data_t){0};

    // render black if screen is disabled
    if (!screen_enabled)
    {
        for (int x = 0; x < WIDTH; x++)
        {
            video_data[vdp.v_counter][x].RR = 0;
            video_data[vdp.v_counter][x].GG = 0;
            video_data[vdp.v_counter][x].BB = 0;
        }
        return;
    }
    construct_background_tiles();
    construct_sprites();
}


// output: whether there is a new interrupt from the VDP
bool gen_vdp_interrupt()
{
    bool new_interrupt = 0;

    // reload line interrupt counter if out of visible screen
    if (vdp.v_counter > VISIBLE_SCREEN_HEIGHT) {
        vdp.line_int_counter = vdp.registers[0xA];
    }

    // if last line in frame and frame int enabled
    if (vdp.v_counter == VISIBLE_SCREEN_HEIGHT) {
        set_vdp_status_bit(7);  // set frame interrupt flag
        refresh_screen();
        if (FRAME_INTERRUPT_ENABLED)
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

// output: clears pending VDP interrupt request
void clear_vdp_interrupt()
{
    vdp.pending_interrupt = 0;
}


// output: constructs one scanline and updates the VDP state, returns whether there is a pending interrupt
bool run_vdp()
{
    line_constructor();

    vdp.pending_interrupt |= gen_vdp_interrupt();

    vdp.v_counter = (vdp.v_counter + 1) % TOTAL_SCREEN_HEIGHT;  // increment vertical counter
    return vdp.pending_interrupt;
}
