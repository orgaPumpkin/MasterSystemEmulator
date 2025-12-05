#ifndef MASTERSYSTEMEMULATOR_VRAM_H
#define MASTERSYSTEMEMULATOR_VRAM_H

#include "../types.h"

typedef struct vram_t {
    byte data[0x4000];  // 16KB of VRAM
    byte cram[32];      // 32 bytes of CRAM
} vram_t;
extern vram_t vram;
#endif //MASTERSYSTEMEMULATOR_VRAM_H