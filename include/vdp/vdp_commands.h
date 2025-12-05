#ifndef MASTERSYSTEMEMULATOR_VDP_COMMANDS_H
#define MASTERSYSTEMEMULATOR_VDP_COMMANDS_H

#include "types.h"

void send_vdp_command(byte command);
void send_vdp_data(byte data);
void get_vdp_data(byte* port);

#endif //MASTERSYSTEMEMULATOR_VDP_COMMANDS_H
