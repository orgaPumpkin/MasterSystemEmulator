#include <stdarg.h>
#include <stdio.h>
#include "../../include/cpu/handlers.h"
#include "../../include/cpu/cpu.h"
#include "../../include/cpu/helpers.h"
#include "../../include/ports/ports.h"

#define RP_LO(reg) ((byte*)(reg))
#define RP_HI(reg) ((byte*)(reg) + 1)


void trace_instruction(const char* format, ...);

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

    if (reg == &cpu._A) return "A'";
    if (reg == &cpu._B) return "B'";
    if (reg == &cpu._C) return "C'";
    if (reg == &cpu._D) return "D'";
    if (reg == &cpu._E) return "E'";
    if (reg == &cpu._F) return "F'";
    if (reg == &cpu._H) return "H'";
    if (reg == &cpu._L) return "L'";
    static char buf[10];
    if (table_state == IX_D) {snprintf(buf, sizeof(buf), "(IX + %d)", d); return 0;}
    if (table_state == IY_D) {snprintf(buf, sizeof(buf), "(IY + %d)", d); return 0;}
    return "(HL)";
}

// ALU_r handlers
byte ADD_A(byte* reg)
{
    trace_instruction("ADD A, %s\n", r_to_str(reg));
    ADD_B(&cpu.A, reg);
    return 0;
}
byte ADC_A(byte* reg)
{
    trace_instruction("ADC A, %s\n", r_to_str(reg));
    ADC_B(&cpu.A, reg);
    return 0;
}
byte SUB(byte* reg)
{
    trace_instruction("SUB %s\n", r_to_str(reg));
    SUB_B(&cpu.A, reg);
    return 0;
}
byte SBC_A(byte* reg)
{
    trace_instruction("SBC A, %s\n", r_to_str(reg));
    SBC_B(&cpu.A, reg);
    return 0;
}
byte AND(byte* reg)
{
    trace_instruction("AND %s\n", r_to_str(reg));
    AND_B(reg);
    return 0;
}
byte XOR(byte* reg)
{
    trace_instruction("XOR %s\n", r_to_str(reg));
    XOR_B(reg);
    return 0;
}
byte OR(byte* reg)
{
    trace_instruction("OR %s\n", r_to_str(reg));
    OR_B(reg);
    return 0;
}
byte CP(byte* reg)
{
    trace_instruction("CP %s\n", r_to_str(reg));
    CP_B(reg);
    return 0;
}

// ALU_n handlers
byte ADD_A_N(byte* n)
{
    trace_instruction("ADD A, 0x%02X\n", *n);
    ADD_B(&cpu.A, n);
    return 0;
}
byte ADC_A_N(byte* n)
{
    trace_instruction("ADC A, 0x%02X\n", *n);
    ADC_B(&cpu.A, n);
    return 0;
}
byte SUB_N(byte* n)
{
    trace_instruction("SUB 0x%02X\n", *n);
    SUB_B(&cpu.A, n);
    return 0;
}
byte SBC_A_N(byte* n)
{
    trace_instruction("SBC A, 0x%02X\n", *n);
    SBC_B(&cpu.A, n);
    return 0;
}
byte AND_N(byte* n)
{
    trace_instruction("AND 0x%02X\n", *n);
    AND_B(n);
    return 0;
}
byte XOR_N(byte* n)
{
    trace_instruction("XOR 0x%02X\n", *n);
    XOR_B(n);
    return 0;
}
byte OR_N(byte* n)
{
    trace_instruction("OR 0x%02X\n", *n);
    OR_B(n);
    return 0;
}
byte CP_N(byte* n)
{
    trace_instruction("CP 0x%02X\n", *n);
    CP_B(n);
    return 0;
}



// ROT handlers
byte RLC(byte* reg)
{
    trace_instruction("RLC %s\n", r_to_str(reg));
    byte rotated_out = (*reg & 0x80) >> 7;
    *reg = (*reg << 1) | rotated_out;
    update_flags_rotate(*reg, rotated_out, 0);
    return 0;
}
byte RRC(byte* reg)
{
    trace_instruction("RRC %s\n", r_to_str(reg));
    byte rotated_out = *reg & 0x01;
    *reg = (*reg >> 1) | (rotated_out << 7);
    update_flags_rotate(*reg, rotated_out, 0);
    return 0;
}
byte RL(byte* reg)
{
    trace_instruction("RL %s\n", r_to_str(reg));
    byte old_c = check_flag(FLAG_C);
    byte rotated_out = (*reg & 0x80) >> 7;
    *reg = (*reg << 1) | old_c;
    update_flags_rotate(*reg, rotated_out, 0);
    return 0;
}
byte RR(byte* reg)
{
    trace_instruction("RR %s\n", r_to_str(reg));
    byte old_c = check_flag(FLAG_C);
    byte rotated_out = *reg & 0x01;
    *reg = (*reg >> 1) | (old_c << 7);
    update_flags_rotate(*reg, rotated_out, 0);
    return 0;
}
byte SLA(byte* reg)
{
    trace_instruction("SLA %s\n", r_to_str(reg));
    byte rotated_out = (*reg & 0x80) >> 7;
    *reg = *reg << 1;
    update_flags_rotate(*reg, rotated_out, 0);
    return 0;
}
byte SRA(byte* reg)
{
    trace_instruction("SRA %s\n", r_to_str(reg));
    byte rotated_out = *reg & 0x01;
    *reg = (*reg >> 1) | (*reg & 0x80);
    update_flags_rotate(*reg, rotated_out, 0);
    return 0;
}
byte SLL(byte* reg)
{
    trace_instruction("SLL %s\n", r_to_str(reg));
    byte rotated_out = (*reg & 0x80) >> 7;
    *reg = (*reg << 1) | 1;
    update_flags_rotate(*reg, rotated_out, 0);
    return 0;
}
byte SRL(byte* reg)
{
    trace_instruction("SRL %s\n", r_to_str(reg));
    byte rotated_out = *reg & 0x01;
    *reg = *reg >> 1;
    update_flags_rotate(*reg, rotated_out, 0);
    return 0;
}


byte NOP()
{
    trace_instruction("NOP\n");
    return 0;
}
byte EX_RP_RP(word* reg_1, word* reg_2)
{
    trace_instruction("EX %s, %s\n", rp_to_str(reg_1), rp_to_str(reg_2));
    EX_W(reg_1, reg_2);
    return 0;
}
byte EX_MEM_RP_RP(word* reg_1, word* reg_2)
{
    trace_instruction("EX (%s), %s\n", rp_to_str(reg_1), rp_to_str(reg_2));
    EX_B(get_mem_write(*reg_1), RP_LO(reg_2));
    EX_B(get_mem_write((*reg_1 + 1)), RP_HI(reg_2));
    return 0;
}
byte DJNZ(byte _d)
{
    trace_instruction("DJNZ %d\n", (cpu.PC + (int8_t) _d));
    cpu.B--;
    if (cpu.B != 0)
        cpu.PC += (int8_t) _d;
    return 0;
}
byte JR(byte _d)
{
    trace_instruction("JR %d\n", (cpu.PC + (int8_t) _d));
    cpu.PC += (int8_t) _d;
    return 0;
}
byte JR_CC(byte index, byte _d)
{
    trace_instruction("JR_CC_%d %d\n", table_cc_get(index), (cpu.PC + (int8_t) _d));
    if (table_cc_get(index))
        cpu.PC += (int8_t) _d;
    return 0;
}

byte LD_RP_NN(word* rp, word nn)
{
    trace_instruction("LD %s, 0x%04X\n", rp_to_str(rp), nn);
    LD_W(rp, &nn);
    return 0;
}
byte ADD_RP_RP(word* reg_1, word* reg_2)
{
    trace_instruction("ADD %s, %s\n", rp_to_str(reg_1), rp_to_str(reg_2));
    ADD_W(reg_1, reg_2);
    return 0;
}

byte LD_MEM_RP_R(word* rp, byte* reg)
{
    trace_instruction("LD (%s), %s\n", rp_to_str(rp), r_to_str(reg));
    LD_B(get_mem_write(*rp), reg);
    return 0;
}

byte LD_R_MEM_RP(byte* reg, word* rp)
{
    trace_instruction("LD %s, (%s)\n", r_to_str(reg), rp_to_str(rp));
    LD_B(reg, get_mem_read(*rp));
    return 0;
}
byte LD_MEM_NN_RP(word nn, word* rp)
{
    trace_instruction("LD (0x%04X), %s\n", nn, rp_to_str(rp));
    LD_W(get_mem_write_w(nn), rp);
    return 0;
}
byte LD_MEM_NN_R(word nn, byte* reg)
{
    trace_instruction("LD (0x%04X), %s\n", nn, r_to_str(reg));
    LD_B(get_mem_write(nn), reg);
    return 0;
}
byte LD_RP_MEM_NN(word* rp, word nn)
{
    trace_instruction("LD %s, (0x%04X)\n", rp_to_str(rp), nn);
    LD_W(rp, get_mem_read_w(nn));
    return 0;
}
byte LD_R_MEM_NN(byte* r, word nn)
{
    trace_instruction("LD %s, (0x%04X)\n", r_to_str(r), nn);
    LD_B(r, get_mem_read(nn));
    return 0;
}
byte LD_R_N(byte* r, byte n)
{
    trace_instruction("LD %s, 0x%02X\n", r_to_str(r), n);
    LD_B(r, &n);
    return 0;
}

byte INC_RP(word* rp)
{
    trace_instruction("INC %s\n", rp_to_str(rp));
    INC_W(rp);
    return 0;
}
byte DEC_RP(word* rp)
{
    trace_instruction("DEC %s\n", rp_to_str(rp));
    DEC_W(rp);
    return 0;
}
byte INC_R(byte* reg)
{
    trace_instruction("INC %s\n", r_to_str(reg));
    INC_B(reg);
    return 0;
}
byte DEC_R(byte* reg)
{
    trace_instruction("DEC %s\n", r_to_str(reg));
    DEC_B(reg);
    return 0;
}



byte RLCA()
{
    trace_instruction("RLCA\n");
    byte rotated_out = (cpu.A & 0x80) >> 7;
    cpu.A = (cpu.A << 1) | rotated_out;
    update_flags_rotate(cpu.A, rotated_out, 1);   // accumulator mode
    return 0;
}
byte RRCA()
{
    trace_instruction("RRCA\n");
    byte rotated_out = cpu.A & 0x01;
    cpu.A = (cpu.A >> 1) | (rotated_out << 7);
    update_flags_rotate(cpu.A, rotated_out, 1);    // accumulator mode
    return 0;
}
byte RLA()
{
    trace_instruction("RLA\n");
    byte old_c = check_flag(FLAG_C);
    byte rotated_out = (cpu.A & 0x80) >> 7;
    cpu.A = (cpu.A << 1) | old_c;
    update_flags_rotate(cpu.A, rotated_out, 1);
    return 0;
}
byte RRA()
{
    trace_instruction("RRA\n");
    byte old_c = check_flag(FLAG_C);
    byte rotated_out = cpu.A & 0x01;
    cpu.A = (cpu.A >> 1) | (old_c << 7);
    update_flags_rotate(cpu.A, rotated_out, 1);
    return 0;
}
byte DAA()
{
    trace_instruction("DAA\n");
    return 0;
}
byte CPL()
{
    trace_instruction("CPL\n");
    cpu.A = ~cpu.A;
    set_flag(FLAG_N);
    set_flag(FLAG_H);
    return 0;
}
byte SCF()
{
    trace_instruction("SCF\n");
    set_flag(FLAG_C);
    clear_flag(FLAG_N);
    clear_flag(FLAG_H);
    return 0;
}
byte CCF()
{
    trace_instruction("CCF\n");
    if (check_flag(FLAG_C)) clear_flag(FLAG_C);
    else set_flag(FLAG_C);

    clear_flag(FLAG_N);
    clear_flag(FLAG_H);
    return 0;
}

byte LD_R_R(byte* reg_1, byte* reg_2)
{
    trace_instruction("LD %s, %s\n", r_to_str(reg_1), r_to_str(reg_2));
    LD_B(reg_1, reg_2);
    return 0;
}
byte LD_RP_RP(word* reg_1, word* reg_2)
{
    trace_instruction("LD %s, %s\n", rp_to_str(reg_1), rp_to_str(reg_2));
    LD_W(reg_1, reg_2);
    return 0;
}
byte HALT()
{
    trace_instruction("HALT\n");
    //for (;;);
    return 0;
}

byte RET_CC(byte index)
{
    trace_instruction("RET_CC_%d\n", table_cc_get(index));
    if (table_cc_get(index)) {cpu.PC = stack_pop_w(); return 0;}
    return 0;
}
byte POP_RP(word* rp)
{
    trace_instruction("POP %s\n", rp_to_str(rp));
    *rp = stack_pop_w();
    return 0;
}
byte RET()
{
    trace_instruction("RET\n");
    cpu.PC = stack_pop_w();
    return 0;
}
byte EXX()
{
    trace_instruction("EXX\n");
    EX_W(&cpu.BC, &cpu._BC);
    EX_W(&cpu.DE, &cpu._DE);
    EX_W(&cpu.HL, &cpu._HL);
    return 0;
}
byte JP_RP(word* rp)
{
    trace_instruction("JP %s\n", rp_to_str(rp));
    JP(rp);
    return 0;
}

byte JP_CC(byte index, word nn)
{
    trace_instruction("JP_CC_%d 0x%04X\n", table_cc_get(index), nn);
    if (table_cc_get(index)) JP(&nn);
    return 0;
}

byte JP_NN(word nn)
{
    trace_instruction("JP 0x%04X\n", nn);
    JP(&nn);
    return 0;
}

byte OUT(const byte* port, const byte* value)
{
    trace_instruction("OUT (0x%02X), %s\n", *port, r_to_str(value));
    write_port(*port, *value);
    return 0;
}
byte IN(byte* reg, const byte* port)
{
    trace_instruction("IN %s, (0x%02X)\n", r_to_str(reg), *port);
    *reg = read_port(*port);
    return 0;
}

byte DI()
{
    trace_instruction("DI\n");
    return 0;
}
byte EI()
{
    trace_instruction("EI\n");
    return 0;
}

byte CALL_CC(byte index, word nn)
{
    trace_instruction("CALL_CC_%d 0x%04X\n", table_cc_get(index), nn);
    if (table_cc_get(index)) CALL(&nn);
    return 0;
}

byte PUSH_RP(word* rp)
{
    trace_instruction("PUSH %s\n", rp_to_str(rp));
    stack_push_w(*rp);
    return 0;
}
byte CALL_NN(word nn)
{
    trace_instruction("CALL 0x%04X\n", nn);
    CALL(&nn);
    return 0;
}

// RST
byte RST(byte value)
{
    trace_instruction("RST 0x%02X\n", value);
    stack_push_w(cpu.PC + 1);
    cpu.PC = value;
    return 0;
}

// CB prefixed
byte BIT(byte bit, const byte* reg)
{
    trace_instruction("BIT %d %s\n", bit, r_to_str(reg));
    byte bit_value = (*reg >> bit) & 0x01;
    clear_flag(FLAG_N);
    set_flag(FLAG_H);
    bit_value == 0 ? set_flag(FLAG_Z) : clear_flag(FLAG_Z);
    bit_value == 0 ? set_flag(FLAG_PV) : clear_flag(FLAG_PV);
    bit == 7 && bit_value ? set_flag(FLAG_S) : clear_flag(FLAG_S);
    return 0;
}
byte RES(byte bit, byte* reg)
{
    trace_instruction("RES %d %s\n", bit, r_to_str(reg));
    *reg &= ~(1 << bit);
    return 0;
}
byte SET(byte bit, byte* reg)
{
    trace_instruction("SET %d %s\n", bit, r_to_str(reg));
    *reg |= (1 << bit);
    return 0;
}

byte RES_LD(byte bit, byte* reg, byte* copy_reg)
{
    trace_instruction("LD %s, [RES %d, %s]\n", r_to_str(copy_reg), bit, r_to_str(reg));
    *reg &= ~(1 << bit);
    *copy_reg = *reg;
    return 0;
}

byte SET_LD(byte bit, byte* reg, byte* copy_reg)
{
    trace_instruction("LD %s, [SET %d, %s]\n", r_to_str(copy_reg), bit, r_to_str(reg));
    *reg |= (1 << bit);
    *copy_reg = *reg;
    return 0;
}

byte IN_FLAGS(const byte* port)
{
    trace_instruction("IN_FLAGS (0x%02X)\n", *port);
    return 0;
}

// ED prefixed
byte SBC_RP(word* reg_1, word* reg_2)
{
    trace_instruction("SBC %s, %s\n", rp_to_str(reg_1), rp_to_str(reg_2));
    return 0;
}
byte ADC_RP(word* reg_1, word* reg_2)
{
    trace_instruction("ADC %s, %s\n", rp_to_str(reg_1), rp_to_str(reg_2));
    return 0;
}

byte NEG_R(byte* reg)
{
    trace_instruction("NEG %s\n", r_to_str(reg));
    byte original = *reg;
    byte res = (byte) (0 - original);
    *reg = 0 - *reg; // TODO: use two's complement subtraction
    update_flag(FLAG_C, original != 0);
    set_flag(FLAG_N);
    update_flag(FLAG_PV, original == 0x80);
    update_flag(FLAG_H, (original & 0x0F) != 0);
    update_flag(FLAG_Z, res == 0);
    update_flag(FLAG_S, res & 0x80);
    return 0;
}

byte RETN()
{
    trace_instruction("RETN\n");
    return 0;
}
byte RETI()
{
    trace_instruction("RETI\n");
    return 0;
}
byte IM(byte mode)
{
    if (mode != 2 && mode != 6) printf("Warning: Interrupt mode set to unsupported mode %d\n", mode);
    else trace_instruction("IM 1\n");
    return 0;
}
byte NONI()
{
    trace_instruction("NONI\n");
    return 0;
}

// BLI Table handlers
byte LDI()
{
    trace_instruction("LDI\n");
    return 0;
}
byte CPI()
{
    trace_instruction("CPI\n");
    return 0;
}
byte INI()
{
    trace_instruction("INI\n");
    return 0;
}
byte OUTI()
{
    trace_instruction("OUTI\n");
    return 0;
}
byte LDD()
{
    trace_instruction("LDD\n");
    return 0;
}
byte CPD()
{
    trace_instruction("CPD\n");
    return 0;
}
byte IND()
{
    trace_instruction("IND\n");
    return 0;
}
byte OUTD()
{
    trace_instruction("OUTD\n");
    return 0;
}
byte LDIR()
{
    trace_instruction("LDIR\n");
    return 0;
}
byte CPIR()
{
    trace_instruction("CPIR\n");
    return 0;
}
byte INIR()
{
    trace_instruction("INIR\n");
    return 0;
}
byte OTIR()
{
    trace_instruction("OTIR\n");
    return 0;
}
byte LDDR()
{
    trace_instruction("LDDR\n");
    return 0;
}
byte CPDR()
{
    trace_instruction("CPDR\n");
    return 0;
}
byte INDR()
{
    trace_instruction("INDR\n");
    return 0;
}
byte OTDR()
{
    trace_instruction("OTDR\n");
    return 0;
}


// LD ROT handlers
byte RLC_LD(byte* i__d, byte* copy_reg)
{
    trace_instruction("LD %s, [RLC %s]\n", r_to_str(copy_reg), r_to_str(i__d));
    byte rotated_out = (*i__d & 0x80) >> 7;
    *i__d = (*i__d << 1) | rotated_out;
    update_flags_rotate(*i__d, rotated_out, 0);
    *copy_reg = *i__d;
    return 0;
}
byte RRC_LD(byte* i__d, byte* copy_reg)
{
    trace_instruction("LD %s, [RRC %s]\n", r_to_str(copy_reg), r_to_str(i__d));
    byte rotated_out = *i__d & 0x01;
    *i__d = (*i__d >> 1) | (rotated_out << 7);
    update_flags_rotate(*i__d, rotated_out, 0);
    *copy_reg = *i__d;
    return 0;
}
byte RL_LD(byte* i__d, byte* copy_reg)
{
    trace_instruction("LD %s, [RL %s]\n", r_to_str(copy_reg), r_to_str(i__d));
    byte old_c = check_flag(FLAG_C);
    byte rotated_out = (*i__d & 0x80) >> 7;
    *i__d = (*i__d << 1) | old_c;
    update_flags_rotate(*i__d, rotated_out, 0);
    *copy_reg = *i__d;
    return 0;
}
byte RR_LD(byte* i__d, byte* copy_reg)
{
    trace_instruction("LD %s, [RR %s]\n", r_to_str(copy_reg), r_to_str(i__d));
    byte old_c = check_flag(FLAG_C);
    byte rotated_out = *i__d & 0x01;
    *i__d = (*i__d >> 1) | (old_c << 7);
    update_flags_rotate(*i__d, rotated_out, 0);
    *copy_reg = *i__d;
    return 0;
}
byte SLA_LD(byte* i__d, byte* copy_reg)
{
    trace_instruction("LD %s, [SLA %s]\n", r_to_str(copy_reg), r_to_str(i__d));
    byte rotated_out = (*i__d & 0x80) >> 7;
    *i__d = *i__d << 1;
    update_flags_rotate(*i__d, rotated_out, 0);
    *copy_reg = *i__d;
    return 0;
}
byte SRA_LD(byte* i__d, byte* copy_reg)
{
    trace_instruction("LD %s, [SRA %s]\n", r_to_str(copy_reg), r_to_str(i__d));
    byte rotated_out = *i__d & 0x01;
    *i__d = (*i__d >> 1) | (*i__d & 0x80);
    update_flags_rotate(*i__d, rotated_out, 0);
    *copy_reg = *i__d;
    return 0;
}
byte SLL_LD(byte* i__d, byte* copy_reg)
{
    trace_instruction("LD %s, [SLL %s]\n", r_to_str(copy_reg), r_to_str(i__d));
    byte rotated_out = (*i__d & 0x80) >> 7;
    *i__d = (*i__d << 1) | 1;
    update_flags_rotate(*i__d, rotated_out, 0);
    *copy_reg = *i__d;
    return 0;
}
byte SRL_LD(byte* i__d, byte* copy_reg)
{
    trace_instruction("LD %s, [SRL %s]\n", r_to_str(copy_reg), r_to_str(i__d));
    byte rotated_out = *i__d & 0x01;
    *i__d = *i__d >> 1;
    update_flags_rotate(*i__d, rotated_out, 0);
    *copy_reg = *i__d;
    return 0;
}

byte RRD()
{
    trace_instruction("RRD\n");
    return 0;
}
byte RLD()
{
    trace_instruction("RLD\n");
    return 0;
}

void trace_instruction(const char* format, ...)
{
    va_list args;
    va_start(args, format);

    // stdout for now, later switched to custom debug console
    vfprintf(stdout, format, args);

    va_end(args);
}