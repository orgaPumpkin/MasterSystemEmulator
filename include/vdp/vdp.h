#ifndef MASTERSYSTEMEMULATOR_VDP_H
#define MASTERSYSTEMEMULATOR_VDP_H

#include "../types.h"

#define WIDTH 256
#define HEIGHT 192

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

typedef struct
{
    byte priority : 1;
    byte collision : 1;
    struct
    {
        byte RR : 2;
        byte GG : 2;
        byte BB : 2;
    };
}video_data_t;

extern vdp_t vdp;



void init_vdp();

#endif //MASTERSYSTEMEMULATOR_VDP_H