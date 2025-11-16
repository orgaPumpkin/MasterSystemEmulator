#pragma ide diagnostic ignored "bugprone-reserved-identifier"
#ifndef MASTERSYSTEMEMULATOR_CPU_H
#define MASTERSYSTEMEMULATOR_CPU_H

#include "../types.h"
#include "tables.h"

typedef struct cpu_t
{
    // 8-bit registers and their 16-bit combinations
    union{struct{byte C, B;}; word BC;};
    union{struct{byte E, D;}; word DE;};
    union{struct{byte L, H;}; word HL;};
    union{struct{byte F, A;}; word AF;};

    // Shadow 8-bit registers and their 16-bit combinations
    union{struct{byte _C, _B;}; word _BC;};
    union{struct{byte _E, _D;}; word _DE;};
    union{struct{byte _L, _H;}; word _HL;};
    union{struct{byte _F, _A;}; word _AF;};

    // Lower and Higher bytes of the index registers and their 16-bit combinations
    union {struct {byte IXL, IXH;}; word IX;};
    union {struct {byte IYL, IYH;}; word IY;};

    // Memory Refresh and Interrupt Vector 8-bit registers
    byte R, I;

    // 16-bit registers
    word SP, PC;
} cpu_t;

extern cpu_t cpu;



#endif //MASTERSYSTEMEMULATOR_CPU_H