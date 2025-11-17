#ifndef MASTERSYSTEMEMULATOR_DECODERS_H
#define MASTERSYSTEMEMULATOR_DECODERS_H

#include "../types.h"
#include "handlers.h"
typedef struct cpu_t cpu_t;
typedef struct decoded_opcode
{
    byte x, y, z, p, q;
}decoded_opcode_t;

decoded_opcode_t split_opcode(byte opcode);

byte decode(byte opcode);

byte x0_decode(decoded_opcode_t* decoded);

byte x0_z0_decode(decoded_opcode_t* decoded);
byte x0_z0_y4to7_decode(decoded_opcode_t* decoded);
byte x0_z0_y2_decode();
byte x0_z0_y3_decode();

byte x0_z1_decode(decoded_opcode_t* decoded);
byte x0_z1_q0_decode(decoded_opcode_t* decoded);
byte x0_z1_q1_decode(decoded_opcode_t* decoded);

byte x0_z2_decode(decoded_opcode_t* decoded);
byte x0_z2_p_even_decode(decoded_opcode_t* decoded);
byte x0_z2_p_odd_decode(decoded_opcode_t* decoded);

byte x0_z3_decode(decoded_opcode_t* decoded);
byte x0_z4_decode(decoded_opcode_t* decoded);
byte x0_z5_decode(decoded_opcode_t* decoded);
byte x0_z6_decode(decoded_opcode_t* decoded);
byte x0_z7_decode(decoded_opcode_t* decoded);

byte x1_decode(decoded_opcode_t* decoded);

byte x2_decode(decoded_opcode_t* decoded);

byte x3_decode(decoded_opcode_t* decoded);

byte x3_z1_decode(decoded_opcode_t* decoded);
byte x3_z1_q1_decode(decoded_opcode_t* decoded);

byte x3_z2_decode(decoded_opcode_t* decoded);

byte x3_z3_decode(decoded_opcode_t* decoded);
byte x3_z3_y0_decode();
byte x3_z3_y2_decode();
byte x3_z3_y3_decode();

byte x3_z4_decode(decoded_opcode_t* decoded);

byte x3_z5_decode(decoded_opcode_t* decoded);
byte x3_z5_q1_decode(decoded_opcode_t* decoded);

byte x3_z6_decode(decoded_opcode_t* decoded);


byte CB_prefix();
byte _D_prefix(bool is_ix); // NOLINT(*-reserved-identifier)
byte ED_prefix();
byte ED_z0(decoded_opcode_t* ED_decoded);
byte ED_z1(decoded_opcode_t* ED_decoded);
byte ED_z2(decoded_opcode_t* ED_decoded);
byte ED_z3(decoded_opcode_t* ED_decoded);
byte ED_z5(decoded_opcode_t* ED_decoded);
byte ED_z7(decoded_opcode_t* ED_decoded);



#endif //MASTERSYSTEMEMULATOR_DECODERS_H
