#ifndef MASTERSYSTEMEMULATOR_VDP_H
#define MASTERSYSTEMEMULATOR_VDP_H

#include "../types.h"

typedef struct vdp_t {
    byte registers[10];         // the 10 VDP registers
    byte command_registers[2];  // 2 registers that are used for command decoding
    byte v_counter;             // vertical (line) counter
    byte h_counter;             // horizontal counter
    byte line_int_counter;      // line interrupt counter
} vdp_t;

extern vdp_t vdp;

#endif //MASTERSYSTEMEMULATOR_VDP_H