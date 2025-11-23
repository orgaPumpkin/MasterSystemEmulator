//
// Created by Cyber_User on 11/16/2025.
//

#ifndef MASTERSYSTEMEMULATOR_HELPERS_H
#define MASTERSYSTEMEMULATOR_HELPERS_H

#include "../types.h"

void stack_push(byte value);
void stack_push_w(word value);
byte stack_pop();
word stack_pop_w();



void LD_W(word* dst, const word* src);
void LD_B(byte* dst, const byte* src);
void ADD_W(word* dst, const word* src);
void ADD_B(byte* dst, const byte* src);
void INC_W(word* dst);
void INC_B(byte* dst);
void DEC_W(word* dst);
void DEC_B(byte* dst);
void JP(const word* addr);
void CALL(const word* addr);


// ALU helpers
void ADC_B(byte* dst, byte* src);
void ADC_W(word* dst, word* src);

void SUB_B(byte* dst, byte* src);
void SUB_W(word* dst, word* src);

void SBC_B(byte* dst, byte* src);
void SBC_W(word* dst, word* src);

void AND_B(byte* src);
void AND_W(word* dst, word* src);

void XOR_B(byte* src);
void OR_B(byte* src);
void CP_B(byte* src);

void EX_W(word* mem_1, word* mem_2);
void EX_B(byte* mem_1, byte* mem_2);

void update_flags_rotate(byte result, byte rotated_out_bit, int is_acc);
void update_flags(bool z_flag, bool s_flag, bool pv_flag, bool is_parity, byte old_val, byte new_val, byte operand);
#endif //MASTERSYSTEMEMULATOR_HELPERS_H