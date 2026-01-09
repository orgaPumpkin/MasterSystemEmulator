#include "cpu/cpu.h"
cpu_t cpu;

void init_cpu()
{
    cpu.F = 0x40;
    cpu.SP = 0xDFF0;
    cpu.I = 0x00;
    cpu.IX = 0xFFFF;
    cpu.IY = 0xFFFF;
    cpu.IFF = 0;    // both IFF1 and IFF2 cleared
    cpu.IM = 1; // only support interrupt mode 1
    cpu.MI_delayed = false;
}


void set_flag(byte mask){cpu.F |= mask;}
void clear_flag(byte mask) {cpu.F &= ~mask;}
byte check_flag(byte mask) {return (cpu.F & mask) != 0;}
void update_flag(byte flag_mask, bool condition)
{
    if (condition) cpu.F |= flag_mask;
    else cpu.F &= ~flag_mask;
}

void update_pos_flags(byte value)
{
    // set bits 5 and 3 according to src
    cpu.F = (cpu.F & ~0x28) | (value & 0x28);
}

void update_parity(byte value)
{
    int parity = 0;
    byte tmp = value;
    for (int i = 0; i < 8; i++)
    {
        if (tmp & 1) parity++;
        tmp >>= 1;
    }
    update_flag(FLAG_PV, parity % 2 == 0);
}

void update_zero(word value)
{
    update_flag(FLAG_Z, value == 0);
}

void update_sign(byte value)
{
    update_flag(FLAG_S, value & 0x80);
}

void update_overflow_add(byte old_val, byte new_val, byte operand)
{
    // if the sign of both operands are different from the result, overflow occurred
    update_flag(FLAG_PV, (old_val ^ new_val) & (operand ^ new_val) & 0x80);
}

void update_overflow_sub(byte old_val, byte new_val, byte operand)
{
    update_flag(FLAG_PV, (old_val ^ operand) & (old_val ^ new_val) & 0x80);
}
