#ifndef MASTERSYSTEMEMULATOR_VDP_H
#define MASTERSYSTEMEMULATOR_VDP_H

#include "../types.h"

typedef struct vdp_t {
    byte registers[11];         // the 11 VDP registers
    byte command_registers[2];  // 2 registers that are used for command decoding
    byte v_counter;             // vertical (line) counter
    byte h_counter;             // horizontal counter
    byte line_int_counter;      // line interrupt counter
} vdp_t;

extern vdp_t vdp;

void init_vdp();

#endif //MASTERSYSTEMEMULATOR_VDP_H