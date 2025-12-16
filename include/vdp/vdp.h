#ifndef MASTERSYSTEMEMULATOR_VDP_H
#define MASTERSYSTEMEMULATOR_VDP_H

#include "types.h"

#define WIDTH 256
#define HEIGHT 192

#define WIDTH 256
#define HEIGHT 192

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
extern video_data_t video_data[WIDTH][HEIGHT];




void init_vdp();

bool run_vdp();

bool gen_vdp_interrupt();

void clear_vdp_interrupt();
void line_constructor(int line);
#endif //MASTERSYSTEMEMULATOR_VDP_H