#include <stdarg.h>
#include <stdio.h>
#include "cpu/handlers.h"
#include "cpu/cpu.h"
#include "cpu/helpers.h"
#include "ports/ports.h"
#include "gui/debug/trace.h"
#include "gui/gui.h"
#include "gui/video.h"
#include "cpu/flags.h"

#define RP_LO(reg) ((byte*)(reg))
#define RP_HI(reg) ((byte*)(reg) + 1)

char* str_cc(byte index)
{
    switch (index)
    {
        case 0: return "NZ";
        case 1: return "Z";
        case 2: return "NC";
        case 3: return "C";
        case 4: return "PO";
        case 5: return "PE";
        case 6: return "P";
        case 7: return "M";
        default: return "??";
    }
}


void trace_instruction(const char* format, ...);

byte get_reg_cycles(byte default_cycles, byte hl_cycles, byte ixiy_d_cycles, byte ixiy_l_h_cycles, const byte* reg)
{
    if (reg == TABLE_R_READ(2)) return hl_cycles;
    if (table_state == IX_D || table_state == IY_D) return ixiy_d_cycles;
    if (reg == &cpu.IXL || reg == &cpu.IXH || reg == &cpu.IYL || reg == &cpu.IYH) return ixiy_l_h_cycles;
    return default_cycles;
}

byte get_rp_cycles(byte default_cycles, byte ixiy_cycles, const word* reg)
{
    if (table_state == IX_D || table_state == IY_D) return ixiy_cycles;
    return default_cycles;
}

char* rp_to_str(const word* reg)
{
    if (reg == &cpu.AF) return "AF";
    if (reg == &cpu.PC) return "PC";
    if (reg == &cpu.SP) return "SP";
    if (reg == &cpu.HL) return "HL";
    if (reg == &cpu.BC) return "BC";
    if (reg == &cpu.DE) return "DE";
    if (reg == &cpu.IY) return "IY";
    if (reg == &cpu.IX) return "IX";

    if (reg == &cpu._AF) return "AF'";
    if (reg == &cpu._HL) return "HL'";
    if (reg == &cpu._BC) return "BC'";
    if (reg == &cpu._DE) return "DE'";
    return 0;
}

char* r_to_str(const byte* reg)
{
    if (reg == &cpu.A) return "A";
    if (reg == &cpu.B) return "B";
    if (reg == &cpu.C) return "C";
    if (reg == &cpu.D) return "D";
    if (reg == &cpu.E) return "E";
    if (reg == &cpu.F) return "F";
    if (reg == &cpu.H) return "H";
    if (reg == &cpu.L) return "L";
    if (reg == &cpu.I) return "I";
    if (reg == &cpu.R) return "R";

    if (reg == &cpu._A) return "A'";
    if (reg == &cpu._B) return "B'";
    if (reg == &cpu._C) return "C'";
    if (reg == &cpu._D) return "D'";
    if (reg == &cpu._E) return "E'";
    if (reg == &cpu._F) return "F'";
    if (reg == &cpu._H) return "H'";
    if (reg == &cpu._L) return "L'";
    static char buf[10];
    if (table_state == IX_D) {snprintf(buf, sizeof(buf), "(IX + %d)", d); return buf;}
    if (table_state == IY_D) {snprintf(buf, sizeof(buf), "(IY + %d)", d); return buf;}
    return "(HL)";
}

// ALU_r handlers
byte ADD_A(byte* reg)
{
    trace_instruction("ADD A, %s\n", r_to_str(reg));
    ADD_B(&cpu.A, reg);
    return get_reg_cycles(4, 7, 19, 8, reg);
}
byte ADC_A(byte* reg)
{
    trace_instruction("ADC A, %s\n", r_to_str(reg));
    ADC_B(&cpu.A, reg);
    return get_reg_cycles(4, 7, 19, 8, reg);
}
byte SUB(byte* reg)
{
    trace_instruction("SUB %s\n", r_to_str(reg));
    SUB_B(&cpu.A, reg);
    return get_reg_cycles(4, 7, 19, 8, reg);
}
byte SBC_A(byte* reg)
{
    trace_instruction("SBC A, %s\n", r_to_str(reg));
    SBC_B(&cpu.A, reg);
    return get_reg_cycles(4, 7, 19, 8, reg);
}
byte AND(byte* reg)
{
    trace_instruction("AND %s\n", r_to_str(reg));
    AND_B(reg);
    return get_reg_cycles(4, 7, 19, 8, reg);
}
byte XOR(byte* reg)
{
    trace_instruction("XOR %s\n", r_to_str(reg));
    XOR_B(reg);
    return get_reg_cycles(4, 7, 19, 8, reg);
}
byte OR(byte* reg)
{
    trace_instruction("OR %s\n", r_to_str(reg));
    OR_B(reg);
    return get_reg_cycles(4, 7, 19, 8, reg);
}
byte CP(byte* reg)
{
    trace_instruction("CP %s\n", r_to_str(reg));
    CP_B(reg);
    return get_reg_cycles(4, 7, 19, 8, reg);
}

// ALU_n handlers
byte ADD_A_N(byte* n)
{
    trace_instruction("ADD A, 0x%02X\n", *n);
    ADD_B(&cpu.A, n);
    return 7;
}
byte ADC_A_N(byte* n)
{
    trace_instruction("ADC A, 0x%02X\n", *n);
    ADC_B(&cpu.A, n);
    return 7;
}
byte SUB_N(byte* n)
{
    trace_instruction("SUB 0x%02X\n", *n);
    SUB_B(&cpu.A, n);
    return 7;
}
byte SBC_A_N(byte* n)
{
    trace_instruction("SBC A, 0x%02X\n", *n);
    SBC_B(&cpu.A, n);
    return 7;
}
byte AND_N(byte* n)
{
    trace_instruction("AND 0x%02X\n", *n);
    AND_B(n);
    return 7;
}
byte XOR_N(byte* n)
{
    trace_instruction("XOR 0x%02X\n", *n);
    XOR_B(n);
    return 7;
}
byte OR_N(byte* n)
{
    trace_instruction("OR 0x%02X\n", *n);
    OR_B(n);
    return 7;
}
byte CP_N(byte* n)
{
    trace_instruction("CP 0x%02X\n", *n);
    CP_B(n);
    return 7;
}



// ROT handlers
byte RLC(byte* reg)
{
    trace_instruction("RLC %s\n", r_to_str(reg));
    byte rotated_out = (*reg & 0x80) >> 7;
    *reg = (*reg << 1) | rotated_out;
    update_flags_rotate(*reg, rotated_out, 0);
    return get_reg_cycles(8,15, 23, 0, reg);
}
byte RRC(byte* reg)
{
    trace_instruction("RRC %s\n", r_to_str(reg));
    byte rotated_out = *reg & 0x01;
    *reg = (*reg >> 1) | (rotated_out << 7);
    update_flags_rotate(*reg, rotated_out, 0);
    return get_reg_cycles(8,15, 23, 0, reg);
}
byte RL(byte* reg)
{
    trace_instruction("RL %s\n", r_to_str(reg));
    byte old_c = check_flag(FLAG_C);
    byte rotated_out = (*reg & 0x80) >> 7;
    *reg = (*reg << 1) | old_c;
    update_flags_rotate(*reg, rotated_out, 0);
    return get_reg_cycles(8,15, 23, 0, reg);
}
byte RR(byte* reg)
{
    trace_instruction("RR %s\n", r_to_str(reg));
    byte old_c = check_flag(FLAG_C);
    byte rotated_out = *reg & 0x01;
    *reg = (*reg >> 1) | (old_c << 7);
    update_flags_rotate(*reg, rotated_out, 0);
    return get_reg_cycles(8,15, 23, 0, reg);
}
byte SLA(byte* reg)
{
    trace_instruction("SLA %s\n", r_to_str(reg));
    byte rotated_out = (*reg & 0x80) >> 7;
    *reg = *reg << 1;
    update_flags_rotate(*reg, rotated_out, 0);
    return get_reg_cycles(8,15, 23, 0, reg);
}
byte SRA(byte* reg)
{
    trace_instruction("SRA %s\n", r_to_str(reg));
    byte rotated_out = *reg & 0x01;
    *reg = (*reg >> 1) | (*reg & 0x80);
    update_flags_rotate(*reg, rotated_out, 0);
    return get_reg_cycles(8,15, 23, 0, reg);
}
byte SLL(byte* reg)
{
    trace_instruction("SLL %s\n", r_to_str(reg));
    byte rotated_out = (*reg & 0x80) >> 7;
    *reg = (*reg << 1) | 1;
    update_flags_rotate(*reg, rotated_out, 0);
    return get_reg_cycles(8,15, 23, 0, reg);
}
byte SRL(byte* reg)
{
    trace_instruction("SRL %s\n", r_to_str(reg));
    byte rotated_out = *reg & 0x01;
    *reg = *reg >> 1;
    update_flags_rotate(*reg, rotated_out, 0);
    return get_reg_cycles(8,15, 23, 0, reg);
}


byte NOP()
{
    trace_instruction("NOP\n");
    return 4;
}
byte EX_RP_RP(word* reg_1, word* reg_2)
{
    trace_instruction("EX %s, %s\n", rp_to_str(reg_1), rp_to_str(reg_2));
    EX_W(reg_1, reg_2);
    return get_rp_cycles(4, 0, reg_1);
}
byte EX_MEM_RP_RP(word* reg_1, word* reg_2)
{
    trace_instruction("EX (%s), %s\n", rp_to_str(reg_1), rp_to_str(reg_2));
    EX_B(get_mem_write(*reg_1), RP_LO(reg_2));
    EX_B(get_mem_write((*reg_1 + 1)), RP_HI(reg_2));
    return get_rp_cycles(19, 23, reg_1);
}
byte DJNZ(byte _d)
{
    trace_instruction("DJNZ 0x%04X [%d]\n", (cpu.PC + (int8_t) _d), (int8_t) _d);
    cpu.B--;
    if (cpu.B != 0)
    {
        cpu.PC += (int8_t) _d;
        return 13;
    }
    return 8;
}
byte JR(byte _d)
{
    trace_instruction("JR 0x%04X [%d]\n", (cpu.PC + (int8_t) _d), (int8_t) _d);
    cpu.PC += (int8_t) _d;
    return 12;
}
byte JR_CC(byte index, byte _d)
{
    trace_instruction("JR %s, 0x%04X [%d]\n", str_cc(index), (cpu.PC + (int8_t) _d), (int8_t) _d);
    if (table_cc_get(index))
    {
        cpu.PC += (int8_t) _d;
        return 12;
    }
    return 7;
}

byte LD_RP_NN(word* rp, word nn)
{
    trace_instruction("LD %s, 0x%04X\n", rp_to_str(rp), nn);
    LD_W(rp, &nn);
    return get_rp_cycles(10, 14, rp);
}
byte ADD_RP_RP(word* reg_1, word* reg_2)
{
    trace_instruction("ADD %s, %s\n", rp_to_str(reg_1), rp_to_str(reg_2));
    ADD_W(reg_1, reg_2);
    return get_rp_cycles(11, 15, reg_1);
}

byte LD_MEM_RP_R(word* rp, byte* reg)
{
    trace_instruction("LD (%s), %s\n", rp_to_str(rp), r_to_str(reg));
    LD_B(get_mem_write(*rp), reg);
    return 7;
}

byte LD_R_MEM_RP(byte* reg, word* rp)
{
    trace_instruction("LD %s, (%s)\n", r_to_str(reg), rp_to_str(rp));
    LD_B(reg, get_mem_read(*rp));
    return 7;
}
byte LD_MEM_NN_RP(word nn, word* rp)
{
    trace_instruction("LD (0x%04X), %s\n", nn, rp_to_str(rp));
    LD_W(get_mem_write_w(nn), rp);
    if (rp == &cpu.HL) return 16;
    return 20;
}
byte LD_MEM_NN_R(word nn, byte* reg)
{
    trace_instruction("LD (0x%04X), %s\n", nn, r_to_str(reg));
    LD_B(get_mem_write(nn), reg);
    return 13;
}
byte LD_RP_MEM_NN(word* rp, word nn)
{
    trace_instruction("LD %s, (0x%04X)\n", rp_to_str(rp), nn);
    LD_W(rp, get_mem_read_w(nn));
    // if (rp == &cpu.HL) return 16;
    return 20;
}
byte LD_R_MEM_NN(byte* r, word nn)
{
    trace_instruction("LD %s, (0x%04X)\n", r_to_str(r), nn);
    LD_B(r, get_mem_read(nn));
    return 13;
}
byte LD_R_N(byte* r, byte n)
{
    trace_instruction("LD %s, 0x%02X\n", r_to_str(r), n);
    LD_B(r, &n);
    return get_reg_cycles(7, 10, 19, 11, r);
}

byte LD_R_Special(byte *reg_1, byte *reg_2)
{
    trace_instruction("LD %s, %s\n", r_to_str(reg_1), r_to_str(reg_2));
    LD_B(reg_1, reg_2);
    update_sign(*reg_2);
    update_zero(*reg_2);
    clear_flag(FLAG_H);
    update_flag(FLAG_PV, cpu.IFF >> 1); // IFF2
    clear_flag(FLAG_N);
    update_pos_flags(*reg_2);
    return 9;
}

byte INC_RP(word* rp)
{
    trace_instruction("INC %s\n", rp_to_str(rp));
    INC_W(rp);
    return get_rp_cycles(6, 10, rp);
}
byte DEC_RP(word* rp)
{
    trace_instruction("DEC %s\n", rp_to_str(rp));
    DEC_W(rp);
    return get_rp_cycles(6, 10, rp);
}
byte INC_R(byte* reg)
{
    trace_instruction("INC %s\n", r_to_str(reg));
    INC_B(reg);
    return get_reg_cycles(4, 11, 23, 8, reg);
}
byte DEC_R(byte* reg)
{
    trace_instruction("DEC %s\n", r_to_str(reg));
    DEC_B(reg);
    return get_reg_cycles(4, 11, 23, 8, reg);
}



byte RLCA()
{
    trace_instruction("RLCA\n");
    byte rotated_out = (cpu.A & 0x80) >> 7;
    cpu.A = (cpu.A << 1) | rotated_out;
    update_flags_rotate(cpu.A, rotated_out, 1);   // accumulator mode
    update_pos_flags(cpu.A);
    return 4;
}
byte RRCA()
{
    trace_instruction("RRCA\n");
    byte rotated_out = cpu.A & 0x01;
    cpu.A = (cpu.A >> 1) | (rotated_out << 7);
    update_flags_rotate(cpu.A, rotated_out, 1);    // accumulator mode
    return 4;
}
byte RLA()
{
    trace_instruction("RLA\n");
    byte old_c = check_flag(FLAG_C);
    byte rotated_out = (cpu.A & 0x80) >> 7;
    cpu.A = (cpu.A << 1) | old_c;
    update_flags_rotate(cpu.A, rotated_out, 1);
    return 4;
}
byte RRA()
{
    trace_instruction("RRA\n");
    byte old_c = check_flag(FLAG_C);
    byte rotated_out = cpu.A & 0x01;
    cpu.A = (cpu.A >> 1) | (old_c << 7);
    update_flags_rotate(cpu.A, rotated_out, 1);
    return 4;
}
byte DAA()
{
    trace_instruction("DAA\n");
    byte correction;
    // get the flags of the previous instruction
    bool carry = check_flag(FLAG_C);
    bool half_carry = check_flag(FLAG_H);
    bool sub = check_flag(FLAG_N);

    byte high = cpu.A >> 4;
    byte low = cpu.A & 0x0F;
    // if there was a carry before daa, we check the lower byte and the half carry according to the table
    if (carry) correction = ((low <= 9) && !half_carry) ? 0x60 : 0x66;
    else
    {
        // if there was not a carry before daa, we check the higher byte according to the table
        if (low >= 10) correction = (high <= 8) ? 0x06 : 0x66;
        else
        {
            // map using the table
            if (high >= 10) correction = half_carry ? 0x66 : 0x60;
            else correction = half_carry ? 0x06 : 0x00;
        }
    }
    // sub/add according to the n flag of the previous instruction
    if (sub) cpu.A -= correction;
    else cpu.A += correction;

    // calculate the carry and half carry according to the table
    bool new_c, new_h;
    if (low <= 9) new_c = carry || high >= 10;
    else new_c = carry || high >= 9;

    if (sub) new_h = half_carry && low <= 5;
    else new_h = low >= 10;

    // update regular flags
    update_zero(cpu.A);
    update_sign(cpu.A);
    update_flag(FLAG_C, new_c);
    update_flag(FLAG_H, new_h);
    update_parity(cpu.A);
    update_pos_flags(cpu.A);
    return 4;
}
byte CPL()
{
    trace_instruction("CPL\n");
    cpu.A = ~cpu.A;
    set_flag(FLAG_N);
    set_flag(FLAG_H);
    update_pos_flags(cpu.A);
    return 4;
}
byte SCF()
{
    trace_instruction("SCF\n");
    set_flag(FLAG_C);
    clear_flag(FLAG_N);
    clear_flag(FLAG_H);
    update_pos_flags(cpu.A);
    return 4;
}
byte CCF()
{
    trace_instruction("CCF\n");
    update_flag(FLAG_H, check_flag(FLAG_C));
    update_flag(FLAG_C, !check_flag(FLAG_C));

    clear_flag(FLAG_N);
    update_pos_flags(cpu.A);
    return 4;
}

byte LD_R_R(byte* reg_1, byte* reg_2)
{
    trace_instruction("LD %s, %s\n", r_to_str(reg_1), r_to_str(reg_2));
    LD_B(reg_1, reg_2);
    return get_reg_cycles(4, 7, 19, 8, reg_1);
}
byte LD_RP_RP(word* reg_1, word* reg_2)
{
    trace_instruction("LD %s, %s\n", rp_to_str(reg_1), rp_to_str(reg_2));
    LD_W(reg_1, reg_2);
    return get_rp_cycles(6, 10, reg_2);
}
byte HALT()
{
    trace_instruction("HALT\n");
    cpu.PC--; // stay on HALT
    return 4;
}

byte RET_CC(byte index)
{
    trace_instruction("RET %s\n", str_cc(index));
    if (table_cc_get(index)) {cpu.PC = stack_pop_w(); return 11;}
    return 5;
}
byte POP_RP(word* rp)
{
    trace_instruction("POP %s\n", rp_to_str(rp));
    *rp = stack_pop_w();
    return get_rp_cycles(10, 14, rp);
}
byte RET()
{
    trace_instruction("RET\n");
    cpu.PC = stack_pop_w();
    return 10;
}
byte EXX()
{
    trace_instruction("EXX\n");
    EX_W(&cpu.BC, &cpu._BC);
    EX_W(&cpu.DE, &cpu._DE);
    EX_W(&cpu.HL, &cpu._HL);
    return 4;
}
byte JP_RP(word* rp)
{
    trace_instruction("JP %s\n", rp_to_str(rp));
    JP(rp);
    return get_rp_cycles(4, 8, rp);
}

byte JP_CC(byte index, word nn)
{
    trace_instruction("JP %s, 0x%04X\n", str_cc(index), nn);
    if (table_cc_get(index)) JP(&nn);
    return 10;
}

byte JP_NN(word nn)
{
    trace_instruction("JP 0x%04X\n", nn);
    JP(&nn);
    return 10;
}

byte OUT_N_R(const byte* port, const byte* value_reg)
{
    trace_instruction("OUT (0x%02X), %s\n", *port, r_to_str(value_reg));
    write_port(*port, *value_reg);
    return 11;
}

byte OUT_R_R(const byte* port_reg, const byte* value_reg)
{
    trace_instruction("OUT (%s), %s\n", r_to_str(port_reg), r_to_str(value_reg));
    write_port(*port_reg, *value_reg);
    return 12;
}

byte OUT_R_0(const byte* port_reg)
{
    trace_instruction("OUT (%s), 0\n", r_to_str(port_reg));
    write_port(*port_reg, 0);
    return 12;
}


byte IN_R_N(byte* reg, const byte* port)
{
    trace_instruction("IN %s, (0x%02X)\n", r_to_str(reg), *port);
    *reg = read_port(*port);
    return 11;
}

byte IN_R_R(byte* dst_reg, const byte* port_reg)
{
    trace_instruction("IN %s, (%s)\n", r_to_str(dst_reg), r_to_str(port_reg));
    *dst_reg = read_port(*port_reg);
    // update_flags(true, true, true, true, 0, *dst_reg, 0);
    update_zero(*dst_reg);
    update_sign(*dst_reg);
    update_pos_flags(*dst_reg);
    update_parity(*dst_reg);
    clear_flag(FLAG_N); // not subtract
    clear_flag(FLAG_H); // half carry
    return 12;
}


byte DI()
{
    trace_instruction("DI\n");
    cpu.IFF = 0;
    return 4;
}
byte EI()
{
    trace_instruction("EI\n");
    cpu.IFF |= 3; // set both IFF1 and IFF2
    cpu.MI_delayed = true;
    return 4;
}

byte CALL_CC(byte index, word nn)
{
    trace_instruction("CALL %s, 0x%04X\n", str_cc(index), nn);
    if (table_cc_get(index)){ CALL(&nn); return 17;}
    return 10;
}

byte PUSH_RP(word* rp)
{
    trace_instruction("PUSH %s\n", rp_to_str(rp));
    stack_push_w(*rp);
    return get_rp_cycles(11, 15, rp);
}
byte CALL_NN(word nn)
{
    trace_instruction("CALL 0x%04X\n", nn);
    CALL(&nn);
    return 17;
}

// RST
byte RST(byte value)
{
    trace_instruction("RST 0x%02X\n", value);
    stack_push_w(cpu.PC);
    cpu.PC = value;
    return 11;
}

// CB prefixed
byte BIT(byte bit, const byte* reg)
{
    trace_instruction("BIT %d, %s\n", bit, r_to_str(reg));
    byte bit_value = *reg & (1 << bit);
    clear_flag(FLAG_N);
    set_flag(FLAG_H);
    update_zero(bit_value);
    update_flag(FLAG_PV, bit_value == 0);
    update_sign(bit_value);
    if (reg != table_r_indirect_read())
        update_pos_flags(*reg);
    return get_reg_cycles(8,12, 20, 0, reg);
}
byte RES(byte bit, byte* reg)
{
    trace_instruction("RES %d, %s\n", bit, r_to_str(reg));
    *reg &= ~(1 << bit);
    return get_reg_cycles(8,15, 23, 0, reg);
}
byte SET(byte bit, byte* reg)
{
    trace_instruction("SET %d, %s\n", bit, r_to_str(reg));
    *reg |= (1 << bit);
    return get_reg_cycles(8,15, 23, 0, reg);
}

byte RES_LD(byte bit, byte* reg, byte* copy_reg)
{
    trace_instruction("LD %s, [RES %d, %s]\n", r_to_str(copy_reg), bit, r_to_str(reg));
    *reg &= ~(1 << bit);
    *copy_reg = *reg;
    return 23;
}

byte SET_LD(byte bit, byte* reg, byte* copy_reg)
{
    trace_instruction("LD %s, [SET %d, %s]\n", r_to_str(copy_reg), bit, r_to_str(reg));
    *reg |= (1 << bit);
    *copy_reg = *reg;
    return 23;
}

byte IN_FLAGS(const byte* port_reg)
{
    trace_instruction("IN_FLAGS (%s)\n", r_to_str(port_reg));
    byte data = read_port(*port_reg);
    clear_flag(FLAG_N);
    clear_flag(FLAG_H);
    update_sign(data);
    update_pos_flags(data);
    update_zero(data);
    update_parity(data);
    return 12;
}

// ED prefixed
byte SBC_RP(word* reg_1, word* reg_2)
{
    trace_instruction("SBC %s, %s\n", rp_to_str(reg_1), rp_to_str(reg_2));
    SBC_W(reg_1, reg_2);
    return 15;
}
byte ADC_RP(word* reg_1, word* reg_2)
{
    trace_instruction("ADC %s, %s\n", rp_to_str(reg_1), rp_to_str(reg_2));
    ADC_W(reg_1, reg_2);
    return 15;
}

byte NEG_R(byte* reg)
{
    trace_instruction("NEG %s\n", r_to_str(reg));
    update_flag(FLAG_C, *reg != 0);
    update_flag(FLAG_H, (*reg & 0x0F) != 0);
    *reg = 0 - *reg;
    set_flag(FLAG_N);
    update_flag(FLAG_PV, *reg == 0x80);
    update_zero(*reg);
    update_sign(*reg);
    update_pos_flags(*reg);
    return 8;
}

byte RETN()
{
    trace_instruction("RETN\n");
    cpu.PC = stack_pop_w();
    cpu.IFF = (cpu.IFF & 2) ? (cpu.IFF | 1) : (cpu.IFF & ~1); // IFF1 = IFF2
    return 14;
}
byte RETI()
{
    trace_instruction("RETI\n");
    cpu.PC = stack_pop_w();
    return 14;
}
byte IM(byte mode)
{
    if (mode != 2 && mode != 6) printf("Warning: Interrupt mode set to unsupported mode %d\n", mode);
    else
    {
        trace_instruction("IM 1\n");
        cpu.IM = mode;
    }
    return 8;
}
byte NONI()
{
    trace_instruction("NONI\n");
    return 8;
}

// BLI Table handlers
byte LDI()
{
    trace_instruction("LDI\n");
    byte data = *get_mem_read(cpu.HL);
    *get_mem_write(cpu.DE) = data;
    cpu.HL++;
    cpu.DE++;
    cpu.BC--;
    update_flag(FLAG_PV, cpu.BC != 0);
    clear_flag(FLAG_N);
    clear_flag(FLAG_H);
    update_flag(FLAG_F5, (data + cpu.A) & (1 << 1));
    update_flag(FLAG_F3, (data + cpu.A) & (1 << 3));
    return 16;
}
byte CPI()
{
    trace_instruction("CPI\n");
    byte data = *get_mem_read(cpu.HL);
    byte result = cpu.A - data; // compare result
    cpu.HL++;
    cpu.BC--;
    update_sign(result);
    update_zero(result);
    update_flag(FLAG_H, (cpu.A & 0x0F) < (data & 0x0F));
    update_flag(FLAG_PV, cpu.BC != 0);
    set_flag(FLAG_N);
    update_flag(FLAG_F5, (cpu.A - data - check_flag(FLAG_H)) & (1 << 1));   // that's how it works ;)
    update_flag(FLAG_F3, (cpu.A - data - check_flag(FLAG_H)) & (1 << 3));
    return 16;
}
byte INI()
{
    trace_instruction("INI\n");
    byte data = read_port(cpu.C); // BC register pair, C is port
    *get_mem_write(cpu.HL) = data;
    cpu.HL++;
    DEC_B(&cpu.B);
    return 16;
}
byte OUTI()
{
    trace_instruction("OUTI\n");
    byte data = *get_mem_read(cpu.HL);
    DEC_B(&cpu.B);
    write_port(cpu.C, data); // BC register pair, C is port
    cpu.HL++;
    return 16;
}
byte LDD()
{
    trace_instruction("LDD\n");
    byte data = *get_mem_read(cpu.HL);
    *get_mem_write(cpu.DE) = data;
    cpu.HL--;
    cpu.DE--;
    cpu.BC--;
    update_flag(FLAG_PV, cpu.BC != 0);
    clear_flag(FLAG_N);
    clear_flag(FLAG_H);
    update_flag(FLAG_F5, (data + cpu.A) & (1 << 1));
    update_flag(FLAG_F3, (data + cpu.A) & (1 << 3));
    return 16;
}
byte CPD()
{
    trace_instruction("CPD\n");
    byte data = *get_mem_read(cpu.HL);
    byte result = cpu.A - data;
    cpu.HL--;
    cpu.BC--;
    update_sign(result);
    update_zero(result);
    set_flag(FLAG_N);
    update_flag(FLAG_PV, cpu.BC != 0);
    update_flag(FLAG_H, (cpu.A & 0x0F) < (data & 0x0F));
    update_flag(FLAG_F5, (cpu.A - data - check_flag(FLAG_H)) & (1 << 1));
    update_flag(FLAG_F3, (cpu.A - data - check_flag(FLAG_H)) & (1 << 3));
    return 16;
}
byte IND()
{
    trace_instruction("IND\n");
    byte data = read_port(cpu.C); // BC register pair, C is port
    *get_mem_write(cpu.HL) = data;
    cpu.HL--;
    DEC_B(&cpu.B);
    return 16;
}
byte OUTD()
{
    trace_instruction("OUTD\n");
    DEC_B(&cpu.B);
    byte data = *get_mem_read(cpu.HL);
    write_port(cpu.C, data); // BC register pair, C is port
    cpu.HL--;
    return 16;
}
byte LDIR()
{
    trace_instruction("LDIR\n");
    byte data = *get_mem_read(cpu.HL);
    *get_mem_write(cpu.DE) = data;
    cpu.HL++;
    cpu.DE++;
    cpu.BC--;
    clear_flag(FLAG_N);
    update_flag(FLAG_PV, cpu.BC != 0);
    clear_flag(FLAG_H);
    update_flag(FLAG_F5, (data + cpu.A) & (1 << 1));
    update_flag(FLAG_F3, (data + cpu.A) & (1 << 3));
    if (cpu.BC != 0) {cpu.PC -= 2; return 21;} // repeat instruction
    return 16;
}
byte CPIR()
{
    trace_instruction("CPIR\n");
    byte data = *get_mem_read(cpu.HL);
    byte result = cpu.A - data;
    cpu.HL++;
    cpu.BC--;
    update_sign(result);
    update_zero(result);
    update_flag(FLAG_PV, cpu.BC != 0);
    set_flag(FLAG_N);
    update_flag(FLAG_H, (cpu.A & 0x0F) < (data & 0x0F));
    update_flag(FLAG_F5, (cpu.A - data - check_flag(FLAG_H)) & (1 << 1));
    update_flag(FLAG_F3, (cpu.A - data - check_flag(FLAG_H)) & (1 << 3));
    if (cpu.BC != 0 && !check_flag(FLAG_Z)) {cpu.PC -= 2; return 21;} // repeat instruction
    return 16;
}
byte INIR()
{
    trace_instruction("INIR\n");
    byte data = read_port(cpu.C); // BC register pair, C is port
    *get_mem_write(cpu.HL) = data;
    cpu.HL++;
    DEC_B(&cpu.B);

    if (cpu.B != 0) {cpu.PC -= 2; return 21;} // repeat instruction
    return 16;
}
byte OTIR()
{
    trace_instruction("OTIR\n");
    DEC_B(&cpu.B);
    byte data = *get_mem_read(cpu.HL);
    write_port(cpu.C, data); // BC register pair, C is port
    cpu.HL++;
    if (cpu.B != 0) {cpu.PC -= 2; return 21;} // repeat instruction
    return 16;
}
byte LDDR()
{
    trace_instruction("LDDR\n");
    byte data = *get_mem_read(cpu.HL);
    *get_mem_write(cpu.DE) = data;
    cpu.HL--;
    cpu.DE--;
    cpu.BC--;
    clear_flag(FLAG_N);
    update_flag(FLAG_PV, cpu.BC != 0);
    clear_flag(FLAG_H);
    update_flag(FLAG_F5, (data + cpu.A) & (1 << 1));
    update_flag(FLAG_F3, (data + cpu.A) & (1 << 3));
    if (cpu.BC != 0) {cpu.PC -= 2; return 21;} // repeat instruction
    return 16;
}
byte CPDR()
{
    trace_instruction("CPDR\n");
    byte data = *get_mem_read(cpu.HL);
    byte result = cpu.A - data;
    cpu.HL--;
    cpu.BC--;
    update_sign(result);
    update_zero(result);
    update_flag(FLAG_PV, cpu.BC != 0);
    set_flag(FLAG_N);
    update_flag(FLAG_H, (cpu.A & 0x0F) < (data & 0x0F));
    update_flag(FLAG_F5, (cpu.A - data - check_flag(FLAG_H)) & (1 << 1));
    update_flag(FLAG_F3, (cpu.A - data - check_flag(FLAG_H)) & (1 << 3));
    if (cpu.BC != 0 && !check_flag(FLAG_Z)) {cpu.PC -= 2; return 21;} // repeat instruction
    return 16;
}
byte INDR()
{
    trace_instruction("INDR\n");
    byte data = read_port(cpu.C); // BC register pair, C is port
    *get_mem_write(cpu.HL) = data;
    cpu.HL--;
    DEC_B(&cpu.B);
    if (cpu.B != 0) {cpu.PC -= 2; return 21;} // repeat instruction
    return 16;
}
byte OTDR()
{
    trace_instruction("OTDR\n");
    DEC_B(&cpu.B);
    byte data = *get_mem_read(cpu.HL);
    write_port(cpu.C, data); // BC register pair, C is port
    cpu.HL--;
    if (cpu.B != 0) {cpu.PC -= 2; return 21;} // repeat instruction
    return 16;
}


// LD ROT handlers
byte RLC_LD(byte* i__d, byte* copy_reg)
{
    trace_instruction("LD %s, [RLC %s]\n", r_to_str(copy_reg), r_to_str(i__d));
    byte rotated_out = (*i__d & 0x80) >> 7;
    *i__d = (*i__d << 1) | rotated_out;
    update_flags_rotate(*i__d, rotated_out, 0);
    *copy_reg = *i__d;
    return 23;
}
byte RRC_LD(byte* i__d, byte* copy_reg)
{
    trace_instruction("LD %s, [RRC %s]\n", r_to_str(copy_reg), r_to_str(i__d));
    byte rotated_out = *i__d & 0x01;
    *i__d = (*i__d >> 1) | (rotated_out << 7);
    update_flags_rotate(*i__d, rotated_out, 0);
    *copy_reg = *i__d;
    return 23;
}
byte RL_LD(byte* i__d, byte* copy_reg)
{
    trace_instruction("LD %s, [RL %s]\n", r_to_str(copy_reg), r_to_str(i__d));
    byte old_c = check_flag(FLAG_C);
    byte rotated_out = (*i__d & 0x80) >> 7;
    *i__d = (*i__d << 1) | old_c;
    update_flags_rotate(*i__d, rotated_out, 0);
    *copy_reg = *i__d;
    return 23;
}
byte RR_LD(byte* i__d, byte* copy_reg)
{
    trace_instruction("LD %s, [RR %s]\n", r_to_str(copy_reg), r_to_str(i__d));
    byte old_c = check_flag(FLAG_C);
    byte rotated_out = *i__d & 0x01;
    *i__d = (*i__d >> 1) | (old_c << 7);
    update_flags_rotate(*i__d, rotated_out, 0);
    *copy_reg = *i__d;
    return 23;
}
byte SLA_LD(byte* i__d, byte* copy_reg)
{
    trace_instruction("LD %s, [SLA %s]\n", r_to_str(copy_reg), r_to_str(i__d));
    byte rotated_out = (*i__d & 0x80) >> 7;
    *i__d = *i__d << 1;
    update_flags_rotate(*i__d, rotated_out, 0);
    *copy_reg = *i__d;
    return 23;
}
byte SRA_LD(byte* i__d, byte* copy_reg)
{
    trace_instruction("LD %s, [SRA %s]\n", r_to_str(copy_reg), r_to_str(i__d));
    byte rotated_out = *i__d & 0x01;
    *i__d = (*i__d >> 1) | (*i__d & 0x80);
    update_flags_rotate(*i__d, rotated_out, 0);
    *copy_reg = *i__d;
    return 23;
}
byte SLL_LD(byte* i__d, byte* copy_reg)
{
    trace_instruction("LD %s, [SLL %s]\n", r_to_str(copy_reg), r_to_str(i__d));
    byte rotated_out = (*i__d & 0x80) >> 7;
    *i__d = (*i__d << 1) | 1;
    update_flags_rotate(*i__d, rotated_out, 0);
    *copy_reg = *i__d;
    return 23;
}
byte SRL_LD(byte* i__d, byte* copy_reg)
{
    trace_instruction("LD %s, [SRL %s]\n", r_to_str(copy_reg), r_to_str(i__d));
    byte rotated_out = *i__d & 0x01;
    *i__d = *i__d >> 1;
    update_flags_rotate(*i__d, rotated_out, 0);
    *copy_reg = *i__d;
    return 23;
}

byte RRD()
{
    trace_instruction("RRD\n");

    byte mem = *get_mem_read(cpu.HL);

    byte oldA = cpu.A;
    // A and (HL) low nibbles
    byte a_low = oldA & 0x0F;
    byte m_low = mem & 0x0F;
    byte m_high = (mem >> 4) & 0x0F;

    cpu.A = (oldA & 0xF0) | m_low;
    mem = (a_low << 4) | m_high;
    *get_mem_write(cpu.HL) = mem;
    clear_flag(FLAG_N);
    clear_flag(FLAG_H);
    update_sign(cpu.A);
    update_pos_flags(cpu.A);
    update_zero(cpu.A);
    update_parity(cpu.A);
    return 18;
}


byte RLD()
{
    trace_instruction("RLD\n");
    byte mem = *get_mem_read(cpu.HL);
    byte oldA = cpu.A;

    // A and (HL) high and low nibbles
    byte a_low  = oldA & 0x0F;
    byte m_high = (mem & 0xF0) >> 4;
    byte m_low  =  mem & 0x0F;
    cpu.A = (oldA & 0xF0) | m_high;
    mem = (m_low << 4) | a_low;
    *get_mem_write(cpu.HL) = mem;

    clear_flag(FLAG_N);
    clear_flag(FLAG_H);
    update_sign(cpu.A);
    update_pos_flags(cpu.A);
    update_zero(cpu.A);
    update_parity(cpu.A);
    return 18;
}


trace_buffer_t trace_buffer = {0};
pc_lookup_t *pc_map = NULL;
void trace_instruction(const char* format, ...)
{
    va_list args;
    va_start(args, format);
    pc_lookup_t* entry = NULL;
    HASH_FIND(hh, pc_map, &prevPC, sizeof(word), entry);
    // existing entry
    if (entry != NULL)
    {
        vsnprintf(trace_buffer.lines[entry->buffer_index].instruction,MAX_LINE_LENGTH, format, args);
    }
    else
    {
        // override existing entry (circular buffer)
        if (trace_buffer.total_instructions >= MAX_INSTRUCTIONS)
        {
            word old_pc = trace_buffer.lines[trace_buffer.index].PC;
            pc_lookup_t* old_entry = NULL;
            HASH_FIND(hh, pc_map, &old_pc, sizeof(word), old_entry); // find the old entry
            // remove it from the hashmap
            if (old_entry != NULL)
            {
                HASH_DEL(pc_map, old_entry);
                free(old_entry);
            }
        }

        trace_buffer.lines[trace_buffer.index].PC = prevPC;
        vsnprintf(trace_buffer.lines[trace_buffer.index].instruction, MAX_LINE_LENGTH, format, args);

        // add the new entry to the hashmap
        pc_lookup_t* new_entry = malloc(sizeof(pc_lookup_t));
        new_entry->PC = prevPC;
        new_entry->buffer_index = trace_buffer.index;
        HASH_ADD(hh, pc_map, PC, sizeof(word), new_entry);

        // update the circular buffer
        trace_buffer.index = (trace_buffer.index + 1) % MAX_INSTRUCTIONS;
        if (trace_buffer.total_instructions < MAX_INSTRUCTIONS)
            trace_buffer.total_instructions++;
    }

    va_end(args);
    while (is_stopped && !step_over && sdl_running)
    {
        yield_gui();
        refresh_screen();
    }
}