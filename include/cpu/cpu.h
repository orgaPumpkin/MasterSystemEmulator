#ifndef MASTERSYSTEMEMULATOR_CPU_H
#define MASTERSYSTEMEMULATOR_CPU_H

#include "../types.h"

typedef struct cpu_t
{
    byte A, B, C, D, E, F, H, L;            // 8-bit registers
    byte _A, _B, _C, _D, _E, _F, _H, _L;    // shadow registers NOLINT(*-reserved-identifier)
    word SP, PC, IX, IY;                    // 16-bit registers
} cpu_t;



#endif //MASTERSYSTEMEMULATOR_CPU_H
