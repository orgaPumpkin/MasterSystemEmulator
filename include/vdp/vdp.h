#ifndef MASTERSYSTEMEMULATOR_VDP_H
#define MASTERSYSTEMEMULATOR_VDP_H

#include "../types.h"

typedef struct vdp_t {
    byte registers[11];         // the 11 VDP registers
    byte v_counter;             // vertical (line) counter
    byte h_counter;             // horizontal counter
    byte line_int_counter;      // line interrupt counter
    byte first_command;         // first byte of vdp command
    bool received_first_byte;   // whether the first byte of vdp command has been received
    word addr;                   // address for vdp data port
    byte mode;                  // current vdp mode
} vdp_t;

extern vdp_t vdp;

void init_vdp();

#endif //MASTERSYSTEMEMULATOR_VDP_H