#ifndef MASTERSYSTEMEMULATOR_PORTS_H
#define MASTERSYSTEMEMULATOR_PORTS_H

#include "../types.h"

byte read_port(byte port);
void write_port(byte port, byte value);
void write_vdp_status(byte value);

#endif //MASTERSYSTEMEMULATOR_PORTS_H
