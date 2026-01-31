#include "cpu/helpers.h"
#include "cpu/cpu.h"
#include "cpu/flags.h"

void stack_push(byte value)
{
    cpu.SP--;
    *get_mem_write(cpu.SP) = value;
}

void stack_push_w(word value)
{
    byte high = (byte)(value >> 8);
    byte low = (byte)value;
    stack_push(high); // push high byte
    stack_push(low); // push low byte
}

byte stack_pop()
{
    byte value = *get_mem_read(cpu.SP);
    cpu.SP++;
    return value;
}

word stack_pop_w()
{
    byte low = stack_pop(); // low byte
    byte high = stack_pop(); // high byte

    return ((word)high) << 8 | low;
}


void LD_W(word* dst, const word* src) {*dst = *src;}
void LD_B(byte* dst, const byte* src) {*dst = *src;}
void ADD_W(word* dst, const word* src)
{
    clear_flag(FLAG_N); // N - reset
    update_flag(FLAG_H, ((*dst & 0x0FFF) + (*src & 0x0FFF)) > 0x0FFF);
    update_flag(FLAG_C, ((int)*dst + *src) > 0xFFFF); // Check for carry and set carry flag
    update_pos_flags((byte)((*dst + *src) >> 8));
    *dst += *src;
}
void ADD_B(byte* dst, const byte* src)
{
    word sum = (word)*dst + (word)*src;

    clear_flag(FLAG_N); // N - reset
    update_sign((byte)sum);
    update_zero((byte)sum);
    update_pos_flags((byte)sum);
    // Half carry (bits 3 - 4)
    update_flag(FLAG_H, ((*dst & 0x0F) + (*src & 0x0F)) > 0x0F);
    // Carry flag (bit 7 - 8)
    update_flag(FLAG_C, sum > 0xFF);
    update_overflow_add(*dst, (byte)sum, *src);

    *dst += *src;
}

void INC_W(word* dst) {(*dst)++;}
void INC_B(byte* dst)
{
    byte original = *dst;
    (*dst)++;
    clear_flag(FLAG_N); // N - reset
    update_sign(*dst);
    update_zero(*dst);
    update_pos_flags(*dst);
    update_flag(FLAG_H, (original & 0x0F) + 1 > 0x0F); // half carry
    update_overflow_add(original, *dst, 1);

}
void DEC_W(word* dst) {(*dst)--;}
void DEC_B(byte* dst)
{
    byte original = *dst;
    (*dst)--;

    set_flag(FLAG_N); // N - set
    update_flag(FLAG_PV, original == 0x80); // detects overflow
    update_flag(FLAG_H, (original & 0x0F) == 0x00); // half carry
    update_flag(FLAG_S, *dst & 0x80); // sign
    update_pos_flags(*dst);
    update_flag(FLAG_Z, *dst == 0); // zero
}
void JP(const word* addr) {cpu.PC = *addr;}

void CALL(const word* addr)
{
    stack_push_w(cpu.PC);
    cpu.PC = *addr;
}



// ALU helpers
void ADC_B(byte* dst, byte* src)
{
    byte old = *dst;
    byte carry = check_flag(FLAG_C);
    word sum = (word)old + (word)(*src) + (word)carry;
    byte result = (byte)sum;

    clear_flag(FLAG_N);
    update_zero(result);
    update_sign(result);
    update_pos_flags(result);
    update_overflow_add(old, result, *src);
    // half carry
    update_flag(FLAG_H, ((old & 0x0F) + (*src & 0x0F) + carry) > 0x0F);
    // carry
    update_flag(FLAG_C, sum > 0xFF);

    *dst = result;
}
void ADC_W(word* dst, word* src)
{
    word hl = *dst;
    word rp = *src;
    word carry = check_flag(FLAG_C);

    int full = hl + rp + carry;
    word result = (word)full;
    clear_flag(FLAG_N);
    update_sign((byte)(result >> 8));
    update_zero(result);
    update_pos_flags((byte)(result >> 8));
    update_flag(FLAG_C, (full & 0x10000) != 0);
    update_flag(FLAG_H, ((hl ^ rp ^ result) & 0x1000) != 0);
    update_overflow_add((byte)(hl >> 8), (byte)(result >> 8), (byte)(rp >> 8));
    *dst = result;
}

void SUB_B(byte* dst, byte* src)
{
    byte old = *dst;
    word sum = (word)old - (word)(*src);
    byte result = (byte)sum;
    set_flag(FLAG_N);
    update_zero(result);
    update_sign(result);
    update_pos_flags(result);
    update_overflow_sub(old, result, *src);
    // half carry
    update_flag(FLAG_H, (old & 0x0F) < (*src & 0x0F));
    // carry
    update_flag(FLAG_C, old < *src);
    *dst = result;
}
void SUB_W(word* dst, word* src) {}

void SBC_B(byte* dst, byte* src)
{
    byte old = *dst;
    byte carry = check_flag(FLAG_C);
    word sum = (word)old - (word)(*src) - (word)carry;
    byte result = (byte)sum;
    set_flag(FLAG_N);
    update_zero(result);
    update_sign(result);
    update_pos_flags(result);
    update_overflow_sub(old, result, *src);
    // half carry
    update_flag(FLAG_H, (old & 0x0F) < ((*src & 0x0F) + carry));
    // carry
    update_flag(FLAG_C, old < (*src + carry));
    *dst = result;
}
void SBC_W(word* dst, word* src)
{
    word hl = *dst;
    word rp = *src;
    word carry = check_flag(FLAG_C);

    int full = hl - rp - carry;
    word result = (word)full;
    set_flag(FLAG_N);
    update_sign((byte)(result >> 8));
    update_zero(result);
    update_pos_flags((byte)(result >> 8));
    update_flag(FLAG_H, ((hl ^ rp ^ result) & 0x1000) != 0);
    update_flag(FLAG_C, (full & 0x10000) != 0);
    update_overflow_sub((byte)(hl >> 8), (byte)(result >> 8), (byte)(rp >> 8));
    *dst = result;
}


void AND_B(byte* src)
{
    cpu.A &= *src;
    update_zero(cpu.A);
    update_sign(cpu.A);
    update_pos_flags(cpu.A);
    update_parity(cpu.A);
    clear_flag(FLAG_C); // carry
    clear_flag(FLAG_N); // not subtract
    set_flag(FLAG_H); // half carry
}
void AND_W(word* dst, word* src) {}

void XOR_B(byte* src)
{
    cpu.A ^= *src;
    update_zero(cpu.A);
    update_sign(cpu.A);
    update_pos_flags(cpu.A);
    update_parity(cpu.A);
    clear_flag(FLAG_C); // carry
    clear_flag(FLAG_N); // not subtract
    clear_flag(FLAG_H); // half carry
}
void OR_B(byte* src)
{
    cpu.A |= *src;
    update_zero(cpu.A);
    update_sign(cpu.A);
    update_pos_flags(cpu.A);
    update_parity(cpu.A);
    clear_flag(FLAG_C); // carry
    clear_flag(FLAG_N); // not subtract
    clear_flag(FLAG_H); // half carry
}
void CP_B(byte* src)
{
    byte old = cpu.A;
    byte result = cpu.A - *src;
    update_zero(result);
    update_sign(result);
    update_pos_flags(*src); // CP uses src for pos flags
    update_overflow_sub(old, result, *src);
    // half carry
    update_flag(FLAG_H, (old & 0x0F) < (*src & 0x0F));
    // carry
    update_flag(FLAG_C, old < *src);
    set_flag(FLAG_N);
}

void EX_W(word* mem_1, word* mem_2)
{
    word temp = *mem_1;
    *mem_1 = *mem_2;
    *mem_2 = temp;
}
void EX_B(byte* mem_1, byte* mem_2)
{
    byte temp = *mem_1;
    *mem_1 = *mem_2;
    *mem_2 = temp;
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
