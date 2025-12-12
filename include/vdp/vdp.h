#ifndef MASTERSYSTEMEMULATOR_VDP_H
#define MASTERSYSTEMEMULATOR_VDP_H

#include "types.h"

typedef struct vdp_t {
    byte registers[11];         // the 11 VDP registers
    word v_counter;             // vertical (line) counter
    byte h_counter;             // horizontal counter
    byte line_int_counter;      // line interrupt counter
    byte first_command;         // first byte of vdp command
    bool received_first_byte;   // whether the first byte of vdp command has been received
    word addr;                  // address for vdp data port
    byte mode;                  // current vdp mode
    bool pending_interrupt;     // whether a vdp interrupt is pending
} vdp_t;

extern vdp_t vdp;

void init_vdp();

bool run_vdp();

bool gen_vdp_interrupt();

void clear_vdp_interrupt();

#endif //MASTERSYSTEMEMULATOR_VDP_H