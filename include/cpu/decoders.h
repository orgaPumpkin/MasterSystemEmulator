#ifndef MASTERSYSTEMEMULATOR_DECODERS_H
#define MASTERSYSTEMEMULATOR_DECODERS_H

#include "../types.h"

typedef struct cpu_t cpu_t;
typedef struct decoded_opcode
{
    byte x, y, z, p, q;
}decoded_opcode_t;

decoded_opcode_t split_opcode(byte opcode);

byte decode(byte opcode);


byte x0_decode(decoded_opcode_t decoded);

byte x0_z0_decode(decoded_opcode_t decoded);
byte x0_z0_y4to7_decode(decoded_opcode_t decoded);
byte x0_z0_y2_decode(decoded_opcode_t decoded);
byte x0_z0_y3_decode(decoded_opcode_t decoded);

byte x0_z1_decode(decoded_opcode_t decoded);
byte x0_z1_q0_decode(decoded_opcode_t decoded);
byte x0_z1_q1_decode(decoded_opcode_t decoded);

byte x0_z2_decode(decoded_opcode_t decoded);
byte x0_z2_p_even_decode(decoded_opcode_t decoded);
byte x0_z2_p_odd_decode(decoded_opcode_t decoded);

byte x0_z3_decode(decoded_opcode_t decoded);
byte x0_z4_decode(decoded_opcode_t decoded);
byte x0_z5_decode(decoded_opcode_t decoded);
byte x0_z6_decode(decoded_opcode_t decoded);
byte x0_z7_decode(decoded_opcode_t decoded);

byte x1_decode(decoded_opcode_t decoded);

byte x1_ld_decode(decoded_opcode_t decoded);

byte x2_decode(decoded_opcode_t decoded);

byte x3_decode(decoded_opcode_t decoded);

#endif //MASTERSYSTEMEMULATOR_DECODERS_H
