#include "cpu/flags.h"

// input: flag bit mask to set
// output: sets the selected flag bit in register F
void set_flag(byte mask){cpu.F |= mask;}
// input: flag bit mask to clear
// output: clears the selected flag bit
void clear_flag(byte mask) {cpu.F &= ~mask;}
// input: flag bit mask to check
// output: whether the selected flag is set
byte check_flag(byte mask) {return (cpu.F & mask) != 0;}
// input: flag mask and condition value
// output: sets or clears the flag bits based on condition
void update_flag(byte flag_mask, bool condition)
{
    if (condition) cpu.F |= flag_mask;
    else cpu.F &= ~flag_mask;
}

// input: value whose undocumented bits are mirrored to flags
// output: updates F3/F5 in register F
void update_pos_flags(byte value)
{
    // set bits 5 and 3 according to src
    cpu.F = (cpu.F & ~0x28) | (value & 0x28);
}

// input: byte value to evaluate
// output: updates parity/overflow according to the value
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

// input: a value
// output: updates zero flag according to the value
void update_zero(word value)
{
    update_flag(FLAG_Z, value == 0);
}

// input: a value
// output: updates sign flag according to the value's bit 7
void update_sign(byte value)
{
    update_flag(FLAG_S, value & 0x80);
}

// input: old value, new value, and add operand
// output: updates overflow flag based on whether there an overflow occurred
void update_overflow_add(byte old_val, byte new_val, byte operand)
{
    // if the sign of both operands are different from the result, overflow occurred
    update_flag(FLAG_PV, (old_val ^ new_val) & (operand ^ new_val) & 0x80);
}

// input: old value, new value, and subtract operand
// output: updates overflow flag based on whether there an overflow occurred
void update_overflow_sub(byte old_val, byte new_val, byte operand)
{
    update_flag(FLAG_PV, (old_val ^ operand) & (old_val ^ new_val) & 0x80);
}

// input: rotate result, shifted out bit, and whether the operation was on the accumulator
// output: updates flags effect by rotate operations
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
