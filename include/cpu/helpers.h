//
// Created by Cyber_User on 11/16/2025.
//

#ifndef MASTERSYSTEMEMULATOR_HELPERS_H
#define MASTERSYSTEMEMULATOR_HELPERS_H

#include "../types.h"


byte LD_W(word* dst, const word* src);
byte LD_B(byte* dst, const byte* src);
byte ADD_W(word* dst, const word* src);
byte ADD_B(byte* dst, const byte* src);
byte INC_W(word* dst);
byte INC_B(byte* dst);
byte DEC_W(word* dst);
byte DEC_B(byte* dst);
byte JP(const word* addr);
byte CALL(const word* addr);







#endif //MASTERSYSTEMEMULATOR_HELPERS_H
