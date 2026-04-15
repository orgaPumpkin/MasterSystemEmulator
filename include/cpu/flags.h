#ifndef MASTERSYSTEMEMULATOR_FLAGS_H
#define MASTERSYSTEMEMULATOR_FLAGS_H

#include "cpu/cpu.h"

#define FLAG_Z  (1 << 6)   // Zero flag
#define FLAG_N  (1 << 1)   // Add/Subtract
#define FLAG_H  (1 << 4)   // Half Carry
#define FLAG_C  (1 << 0)   // Carry flag
#define FLAG_PV (1 << 2)   // Parity/Overflow
#define FLAG_S  (1 << 7)   // Sign flag
#define FLAG_F5 (1 << 5)   // undocumented flag bit 5
#define FLAG_F3 (1 << 3)   // undocumented flag bit 3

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
void update_flags_rotate(byte result, byte rotated_out_bit, int is_acc);

#endif //MASTERSYSTEMEMULATOR_FLAGS_H