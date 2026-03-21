#ifndef MASTERSYSTEMEMULATOR_PSG_H
#define MASTERSYSTEMEMULATOR_PSG_H

#include "types.h"


typedef struct
{
    byte latch_channel : 2;
    bool latch_volume;

    byte volume[4];
    word tone[3];
    byte noise : 4;

    word counter[4];
    bool output[4];

    word noise_lfsr;
    word noise_counter;

} psg_t;


void init_psg();
void send_psg_command(byte command);

void generate_sound();

#endif //MASTERSYSTEMEMULATOR_PSG_H