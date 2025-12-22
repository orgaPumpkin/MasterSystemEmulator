#include "../../include/vdp/vram.h"

#include <stdio.h>
#include <string.h>

#include "../../include/vdp/vdp.h"

vram_t vram;

void init_vdp_test()
{
    // vram.cram[1] = 0b00001111;
    // vram.data[0x3801] = 0;
    // vram.data[0x3800] = 1;
    // vram.data[0x3801 + 32 * 2] = 0;
    // vram.data[0x3800 + 32 * 2] = 1;
    // for (int i = 0; i < 32; i++) {
    //     vram.data[i+32] = 0x11;
    // }

    FILE* vram_file = fopen("../vram.bin", "rb");
    if (vram_file == NULL ||
        fread(vram.data, 1, 0x4000, vram_file) != 0x4000)
    {
        printf("Warning: could not read VRAM file\n");
    }
    fclose(vram_file);

    FILE* cram_file = fopen("../cram.bin", "rb");
    if (cram_file == NULL ||
        fread(vram.cram, 1, 32, cram_file) != 32) {
        printf("Warning: could not read CRAM file\n");
    }
    fclose(cram_file);

}

tile_t get_tile(byte h, byte v) {
    // 32 horizontal tiles, 24 visible vertical tiles + 4 offscreen
    if (h >= 32 || v >= 28) {
        printf("Warning: access to invalid tile (%d, %d)\n", h, v);
        h = 0;
        v = 0;
    }

    // R2 bits 1 through 3 times 2k define the name table base address
    word tile_addr = (vdp.registers[2] & 0b00001110) << 10;
    tile_addr += (v * 32 + h) * 2; // each tile is 2 bytes, 32 tiles per row

    tile_t tile;

    tile.pattern_index = vram.data[tile_addr] | ((vram.data[tile_addr + 1] & 1) << 8);   // 9 bits for pattern index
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
        printf("Warning: access to invalid sprite index %d\n", index);
        index = 0;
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
        printf("Warning: access to invalid pattern index %d\n", index);
        index = 0;
    }

    pattern_t pattern;
    memcpy(pattern.data, &vram.data[index * 32], 32); // each pattern is 32 bytes
    return pattern;
}

pattern_t get_sprite_pattern(byte index)
{
    word pattern_index = (word)index | (vdp.registers[6] & 0b100) << 6; // bit 3 of R6 is the 9th bit of pattern index
    return get_pattern(pattern_index);
}

byte get_color(byte index, bool palette)
{
    index = (index & 0x0F) | ((int)palette) << 4; // select palette by setting bit 4
    return vram.cram[index];
}

vram_t* get_vram()
{
    return &vram;
}
