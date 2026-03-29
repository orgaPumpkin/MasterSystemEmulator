#ifndef MASTERSYSTEMEMULATOR_PSG_H
#define MASTERSYSTEMEMULATOR_PSG_H

#include "types.h"

#define CYCLES_PER_SECOND 3579540

typedef struct
{
    bool latch_volume;
    byte latch_channel : 2;

    byte noise : 4;
    word noise_lfsr;

    byte volume[4];
    word tone[3];

    word counter[4];
    bool output[4];
} psg_t;


void init_psg(bool open_audio_device);
void send_psg_command(byte command);

void generate_sound();

#endif //MASTERSYSTEMEMULATOR_PSG_H