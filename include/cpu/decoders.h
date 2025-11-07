//
// Created by Cyber_User on 11/5/2025.
//

#ifndef MASTERSYSTEMEMULATOR_DECODERS_H
#define MASTERSYSTEMEMULATOR_DECODERS_H
#include "../types.h"

typedef struct cpu_t cpu_t;
typedef struct decoded_opcode
{
    uint8_t x, y, z, p, q;
}decoded_opcode_t;

decoded_opcode_t decode_opcode(byte opcode);

byte x_0_decode(byte opcode);

byte z_0_decode(decoded_opcode_t decoded);

byte z_1_decode(decoded_opcode_t decoded);

byte z_2_decode(decoded_opcode_t decoded);

byte z_3_decode(decoded_opcode_t decoded);

byte z_4_decode(decoded_opcode_t decoded);

byte z_5_decode(decoded_opcode_t decoded);

byte z_6_decode(decoded_opcode_t decoded);

byte z_7_decode(decoded_opcode_t decoded);

#endif //MASTERSYSTEMEMULATOR_DECODERS_H
