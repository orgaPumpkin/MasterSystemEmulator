#include "cpu/flags.h"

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

void update_flags_rotate(byte result, byte rotated_out_bit, int is_acc)
{
    // Carry flag
    update_flag(FLAG_C, rotated_out_bit);

    update_pos_flags(result);
    // N and H always reset
    clear_flag(FLAG_N);
    clear_flag(FLAG_H);

    // for rotation of registers, also set/unst sign, zero and parity flags
    if (!is_acc)
    {
        update_sign(result);
        update_zero(result);
        update_parity(result);
    }
}
