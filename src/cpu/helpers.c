#include "cpu/helpers.h"
#include "cpu/cpu.h"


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
    // check for half carry and set half carry
    // ((*dst & 0x0FFF) + (*src & 0x0FFF)) > 0x0FFF ? set_flag(FLAG_H) : clear_flag(FLAG_H);
    update_flag(FLAG_H, ((*dst & 0x0FFF) + (*src & 0x0FFF)) > 0x0FFF);
    // ((*dst) + (*src)) > 0xFFFF ? set_flag(FLAG_C) : clear_flag(FLAG_C); // Check for carry and set carry flag
    update_flag(FLAG_C, ((*dst) + (*src)) > 0xFFFF); // Check for carry and set carry flag
    update_pos_flags((byte)(*dst >> 8));
    *dst += *src;
}
void ADD_B(byte* dst, const byte* src)
{
    word sum = (word)(*dst) + (word)(*src);

    clear_flag(FLAG_N); // N - reset
    // Half carry (bits 3 - 4)
    // ((*dst & 0x0F) + (*src & 0x0F)) > 0x0F ? set_flag(FLAG_H) : clear_flag(FLAG_H);
    update_flag(FLAG_H, ((*dst & 0x0F) + (*src & 0x0F)) > 0x0F);
    // Carry flag (bit 7 - 8)
    // sum > 0xFF ? set_flag(FLAG_C) : clear_flag(FLAG_C);
    update_flag(FLAG_C, sum > 0xFF);

    // detect overflow
    // ((*dst ^ sum) & (*src ^ sum) & 0x80) != 0 ? set_flag(FLAG_PV) : clear_flag(FLAG_PV);
    update_flag(FLAG_PV, ((*dst ^ sum) & (*src ^ sum) & 0x80) != 0);

    // detect sign
    // sum & 0x80 ? set_flag(FLAG_S) : clear_flag(FLAG_S);
    update_flag(FLAG_S, sum & 0x80);
    update_pos_flags((byte)sum);

    // detect zero
    // (byte) sum == 0 ? set_flag(FLAG_Z) : clear_flag(FLAG_Z);
    update_flag(FLAG_Z, (byte) sum == 0);
    *dst += *src;
}

void INC_W(word* dst) {(*dst)++;}
void INC_B(byte* dst)
{
    byte original = *dst;
    (*dst)++;
    clear_flag(FLAG_N); // N - reset
    // original == 0x7F ? set_flag(FLAG_PV) : clear_flag(FLAG_PV); // detects overflow
    update_flag(FLAG_PV, original == 0x7F); // detects overflow
    // (original & 0x0F) + 1 > 0x0F ? set_flag(FLAG_H) : clear_flag(FLAG_H); // half carry
    update_flag(FLAG_H, (original & 0x0F) + 1 > 0x0F); // half carry
    // *dst & 0x80 ? set_flag(FLAG_S) : clear_flag(FLAG_S); // sign
    update_flag(FLAG_S, *dst & 0x80); // sign
    update_pos_flags(*dst);
    // *dst == 0 ? set_flag(FLAG_Z) : clear_flag(FLAG_Z); // zero
    update_flag(FLAG_Z, *dst == 0); // zero
}
void DEC_W(word* dst) {(*dst)--;}
void DEC_B(byte* dst)
{
    byte original = *dst;
    (*dst)--;

    set_flag(FLAG_N); // N - set
    // original == 0x80 ? set_flag(FLAG_PV) : clear_flag(FLAG_PV); // detects overflow
    update_flag(FLAG_PV, original == 0x80); // detects overflow
    // (original & 0x0F) == 0x00 ? set_flag(FLAG_H) : clear_flag(FLAG_H); // half carry
    update_flag(FLAG_H, (original & 0x0F) == 0x00); // half carry
    // *dst & 0x80 ? set_flag(FLAG_S) : clear_flag(FLAG_S); // sign
    update_flag(FLAG_S, *dst & 0x80); // sign
    update_pos_flags(*dst);
    // *dst == 0 ? set_flag(FLAG_Z) : clear_flag(FLAG_Z); // zero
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
    // update flags: S, Z, PV
    update_flags(true, true, true, false, old, result, *src);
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
    update_flag(FLAG_C, (full & 0x10000) != 0);
    update_flag(FLAG_H, ((hl ^ rp ^ result) & 0x1000) != 0);
    update_flag(FLAG_PV, (~(hl ^ rp) & (hl ^ result) & 0x8000) != 0);
    update_flag(FLAG_S, (result & 0x8000) != 0);
    update_pos_flags((byte)(result >> 8));
    update_flag(FLAG_Z, result == 0);

    *dst = result;
}

void SUB_B(byte* dst, byte* src)
{
    byte old = *dst;
    word sum = (word)old - (word)(*src);
    byte result = (byte)sum;
    update_flags(true, true, true, false, old, result, *src);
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
    update_flags(true, true, true, false, old, result, *src + carry);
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
    update_flag(FLAG_C, (full & 0x10000) != 0);
    update_flag(FLAG_H, ((hl ^ rp ^ result) & 0x1000) != 0);
    update_flag(FLAG_PV, ((hl ^ rp) & (hl ^ result) & 0x8000) != 0);
    update_flag(FLAG_S, (result & 0x8000) != 0);
    update_pos_flags((byte)(result >> 8));
    update_flag(FLAG_Z, result == 0);

    *dst = result;
}




void AND_B(byte* src)
{
    cpu.A &= *src;
    update_flags(true, true, true, true, 0, cpu.A, 0);
    clear_flag(FLAG_C); // carry
    clear_flag(FLAG_N); // not subtract
    set_flag(FLAG_H); // half carry
}
void AND_W(word* dst, word* src) {}

void XOR_B(byte* src)
{
    cpu.A ^= *src;
    update_flags(true, true, true, true, 0, cpu.A, 0);
    clear_flag(FLAG_C); // carry
    clear_flag(FLAG_N); // not subtract
    clear_flag(FLAG_H); // half carry
}
void OR_B(byte* src)
{
    cpu.A |= *src;
    update_flags(true, true, true, true, 0, cpu.A, 0);
    clear_flag(FLAG_C); // carry
    clear_flag(FLAG_N); // not subtract
    clear_flag(FLAG_H); // half carry
}
void CP_B(byte* src)
{
    byte old = cpu.A;
    byte result = cpu.A - *src;
    update_flags(true, true, true, false, old, result, *src);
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
    rotated_out_bit ? set_flag(FLAG_C) : clear_flag(FLAG_C);

    // pos flags
    update_pos_flags(result);

    // N and H always reset
    clear_flag(FLAG_N);
    clear_flag(FLAG_H);

    // for rotation of registers, also set/unset sign, zero and parity flags
    if (!is_acc)
    {
        // sign flag
        (result & 0x80) ? set_flag(FLAG_S) : clear_flag(FLAG_S);
        // zero flag
        (result == 0) ? set_flag(FLAG_Z) : clear_flag(FLAG_Z);

        // parity flag
        int parity = 0;
        byte val = result;
        for (int i = 0; i < 8; i++)
        {
            if (val & 1) parity++;
            val >>= 1;
        }
        (parity % 2 == 0) ? set_flag(FLAG_PV) : clear_flag(FLAG_PV);
    }
}

void update_flags(bool z_flag, bool s_flag, bool pv_flag, bool is_parity, byte old_val, byte new_val, byte operand)
{
    if (z_flag) update_flag(FLAG_Z, new_val == 0);
    if (s_flag) {
        update_flag(FLAG_S, new_val & 0x80);
        update_pos_flags(new_val);
    }
    if (pv_flag)
    {
        if (is_parity)
        {
            int parity = 0;
            byte tmp = new_val;
            for (int i = 0; i < 8; i++)
            {
                if (tmp & 1) parity++;
                tmp >>= 1;
            }
            update_flag(FLAG_PV, parity % 2 == 0);
        }
        else update_flag(FLAG_PV, ((~old_val ^ operand) & (old_val ^ new_val) & 0x80) != 0);
    }
}