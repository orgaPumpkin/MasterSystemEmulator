#ifndef MASTERSYSTEMEMULATOR_DECODERS_H
#define MASTERSYSTEMEMULATOR_DECODERS_H

#include "types.h"
#include "handlers.h"
typedef struct cpu_t cpu_t;
typedef struct decoded_opcode
{
    byte x, y, z, p, q;
}decoded_opcode_t;

decoded_opcode_t split_opcode(byte opcode);

byte decode(byte opcode);

extern int opcode_bytes;

#endif //MASTERSYSTEMEMULATOR_DECODERS_H
