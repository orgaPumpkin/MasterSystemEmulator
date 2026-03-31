#ifndef MASTERSYSTEMEMULATOR_VRAM_H
#define MASTERSYSTEMEMULATOR_VRAM_H

#include "types.h"

#define VRAM_SIZE 0x4000

typedef struct vram_t {
    byte data[VRAM_SIZE];  // 16KB of VRAM
    byte cram[32];      // 32 bytes of CRAM
} vram_t;


typedef struct pattern_t {
    byte data[8][4];   // 8 data of 4 bytes (half a byte per pixel)
} pattern_t;

typedef struct tile_t {
    word pattern_index : 9; // 9 bits of pattern index
    bool h_flip : 1;        // horizontal flip
    bool v_flip : 1;        // vertical flip
    bool palette : 1;       // select second palette
    bool priority : 1;      // priority flag (background over sprites)
    byte unused : 3;        // unused bits
} tile_t;

typedef struct sprite_t {
    byte vert_pos;
    byte horiz_pos;
    byte pattern_index; // 8 bits of pattern index, the 9th one is at R6
} sprite_t;


tile_t get_tile(byte h, byte v);
sprite_t get_sprite(byte index);
pattern_t get_pattern(word index);
pattern_t get_sprite_pattern(byte index);
byte get_color(byte index, bool palette);

extern vram_t vram;

// for debug purposes only!
vram_t* get_vram();
void init_vdp_test();

#endif //MASTERSYSTEMEMULATOR_VRAM_H