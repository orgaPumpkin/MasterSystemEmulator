#pragma ide diagnostic ignored "bugprone-reserved-identifier"
#ifndef MASTERSYSTEMEMULATOR_CPU_H
#define MASTERSYSTEMEMULATOR_CPU_H

#include "../types.h"
#include "tables.h"

#define FLAG_Z  (1 << 6)   // Zero flag
#define FLAG_N  (1 << 1)   // Add/Subtract
#define FLAG_H  (1 << 4)   // Half Carry
#define FLAG_C  (1 << 0)   // Carry flag
#define FLAG_PV (1 << 2)   // Parity/Overflow
#define FLAG_S  (1 << 7)   // Sign flag
#define FLAG_F5 (1 << 5)   // undocumented flag bit 5
#define FLAG_F3 (1 << 3)   // undocumented flag bit 3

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

    // interrupts:
    byte IFF; // Interrupt Flip-Flop (IFF1 - bit 0 and IFF2 - bit 1), to check if set use (cpu.IFF & 1) or (cpu.IFF & 2)
    byte IM; // Interrupt Mode (Only support mode 1)

    bool MI_delayed; // whether the maskable interrupt is disabled for one instruction
} cpu_t;

extern cpu_t cpu;

void init_cpu();

void set_flag(byte mask);
void clear_flag(byte mask);
byte check_flag(byte mask);
void update_flag(byte flag_mask, bool condition);
void update_pos_flags(byte src);
void update_parity(byte value);
void update_zero(word value);
void update_sign(byte value);
void update_overflow_add(byte old_val, byte new_val, byte operand);
void update_overflow_sub(byte old_val, byte new_val, byte operand);

#endif //MASTERSYSTEMEMULATOR_CPU_H