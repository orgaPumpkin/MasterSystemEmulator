#include "../../include/vdp/vram.h"

#include <stdio.h>
#include <string.h>

#include "../../include/vdp/vdp.h"

vram_t vram;

void init_vdp_test()
{
    vram.cram[1] = 0b00001111;
    vram.data[0x3801] = 0;
    vram.data[0x3800] = 1;
    vram.data[0x3801 + 32 * 2] = 0;
    vram.data[0x3800 + 32 * 2] = 1;
    for (int i = 0; i < 32; i++) {
        vram.data[i+32] = 0x11;
    }
}

tile_t get_tile(byte h, byte v) {
    // 32 horizontal tiles, 24 visible vertical tiles + 4 offscreen
    if (h >= 32 || v >= 28) {
        h = 0;
        v = 0;
        printf("Warning: access to invalid tile (%d, %d)\n", h, v);
    }

    // R2 bits 1 through 3 times 2k define the name table base address
    word tile_addr = (vdp.registers[2] & 0b00001110) << 10;
    tile_addr += (v * 32 + h) * 2; // each tile is 2 bytes, 32 tiles per row

    tile_t tile;

    tile.pattern_index = (*(word*)(vram.data + tile_addr)) & 0x1FF;   // 9 bits for pattern index
    tile.h_flip = vram.data[tile_addr + 1] & 0x2;               // bit 1 in second byte - horizontal flip
    tile.v_flip = vram.data[tile_addr + 1] & 0x4;               // bit 2 - vertical flip
    tile.palette = vram.data[tile_addr + 1] & 0x8;              // bit 3 - palette select
    tile.priority = vram.data[tile_addr + 1] & 0x10;            // bit 4 - priority flag
    tile.unused = vram.data[tile_addr + 1] >> 5;                // bits 5-7 - unused (for software use)

    return tile;
}

sprite_t get_sprite(byte index)
{
    // up to 64 sprites
    if (index >= 64) {
        index = 0;
        printf("Warning: access to invalid sprite index %d\n", index);
    }
    // R5 bits 1 through 6 lsh 8 define the sprite attribute table base address
    word base = (vdp.registers[5] & 0b01111110) << 7;

    sprite_t sprite;
    sprite.vert_pos = vram.data[base + index];
    // horiz pos and pattern index are stored interleaved, with offset of 128 bytes from base
    sprite.horiz_pos = vram.data[base + 128 + index * 2];
    sprite.pattern_index = vram.data[base + 129 + index * 2];

    return sprite;
}

pattern_t get_pattern(word index)
{
    // addr must be inside VRAM
    if (index * 32 >= 0x4000) {
        index = 0;
        printf("Warning: access to invalid pattern index %d\n", index);
    }

    pattern_t pattern;
    memcpy(pattern.data, &vram.data[index * 32], 32); // each pattern is 32 bytes
    return pattern;
}

pattern_t get_sprite_pattern(byte index)
{
    word pattern_index = (word)index | (vdp.registers[6] & 0b100) << 7; // bit 3 of R6 is the 9th bit of pattern index
    return get_pattern(pattern_index);
}

byte get_color(byte index, bool palette)
{
    index = (index & 0x0F) | ((int)palette) << 5; // select palette by setting bit 5
    return vram.cram[index];
}

vram_t* get_vram()
{
    return &vram;
}
