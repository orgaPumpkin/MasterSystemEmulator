#include "../../include/cpu/handlers.h"
#include <stdarg.h>
#include <stdio.h>

// UNIMPLEMENTED HANDLERS
byte ADD_A(byte* reg) {return 0;}
byte ADC_A(byte* reg) {return 0;}
byte SUB(byte* reg) {return 0;}
byte SBC_A(byte* reg) {return 0;}
byte AND(byte* reg) {return 0;}
byte XOR(byte* reg) {return 0;}
byte OR(byte* reg) {return 0;}
byte CP(byte* reg) {return 0;}

//
byte RLC(byte* reg) {return 0;}
byte RRC(byte* reg) {return 0;}
byte RL(byte* reg) {return 0;}
byte RR(byte* reg) {return 0;}
byte SLA(byte* reg) {return 0;}
byte SRA(byte* reg) {return 0;}
byte SLL(byte* reg) {return 0;}
byte SRL(byte* reg) {return 0;}

byte LDI() {return 0;}
byte CPI() {return 0;}
byte INI() {return 0;}
byte OUTI() {return 0;}
byte LDD() {return 0;}
byte CPD() {return 0;}
byte IND() {return 0;}
byte OUTD() {return 0;}
byte LDIR() {return 0;}
byte CPIR() {return 0;}
byte INIR() {return 0;}
byte OTIR() {return 0;}
byte LDDR() {return 0;}
byte CPDR() {return 0;}
byte INDR() {return 0;}
byte OTDR() {return 0;}



byte NOP()
{
    trace_instruction("NOP\n");
    return 0;
}

byte EX_W(word* ex_1, word* ex_2)
{
    trace_instruction("EX %04X, %04X\n", *ex_1, *ex_2);
    return 0;
}

byte DJNZ(const byte* d)
{
    trace_instruction("DJNZ %02X\n", *d);
    return 0;
}

byte JR(const byte* d)
{
    trace_instruction("JR %02X\n", *d);
    return 0;
}

byte JR_CC(bool cc, const byte* d)
{
    trace_instruction("JR_%d %02X\n", cc, *d);
    return 0;
}



byte LD_W(word* dst, const word* src)
{
    trace_instruction("LD %04X, %04X\n", *dst, *src);
    return 0;
}

byte LD_B(byte* dst, const byte* src)
{
    trace_instruction("LD %02X, %02X\n", *dst, *src);
    return 0;
}

byte ADD_W(word* dst, const word* src)
{
    trace_instruction("ADD %04X, %04X\n", *dst, *src);
    return 0;
}

byte ADD_B(byte* dst, const byte* src)
{
    trace_instruction("ADD %02X, %02X\n", *dst, *src);
    return 0;
}

byte INC_W(word* dst)
{
    trace_instruction("INC %04X\n", *dst);
    return 0;
}

byte INC_B(byte* dst)
{
    trace_instruction("INC %02X\n", *dst);
    return 0;
}

byte DEC_W(word* dst)
{
    trace_instruction("DEC %04X\n", *dst);
    return 0;
}

byte DEC_B(byte* dst)
{
    trace_instruction("DEC %02X\n", *dst);
    return 0;
}



byte RLCA()
{
    trace_instruction("RLCA\n");
    return 0;
}
byte RRCA()
{
    trace_instruction("RRCA\n");
    return 0;
}
byte RLA()
{
    trace_instruction("RLA\n");
    return 0;
}

byte RRA()
{
    trace_instruction("RRA\n");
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
    return 0;
}

byte SCF()
{
    trace_instruction("SCF\n");
    return 0;
}

byte CCF()
{
    trace_instruction("CCF\n");
    return 0;
}

byte HALT()
{
    trace_instruction("HALT\n");
    return 0;
}


byte RET_CC(byte cc)
{
    trace_instruction("RET %d\n", cc);
    return 0;
}

byte RET()
{
    trace_instruction("RET\n");
    return 0;
}

byte POP(word* dst)
{
    trace_instruction("POP %04X\n", *dst);
    return 0;
}

byte EXX()
{
    trace_instruction("EXX\n");
    return 0;
}

byte JP(const word* addr)
{
    trace_instruction("JP %04X\n", *addr);
    return 0;
}

byte JP_CC(bool cc, const word* addr)
{
    trace_instruction("JP_%d %04X\n", cc, *addr);
    return 0;
}

byte CALL_CC(bool cc, const word* addr)
{
    trace_instruction("CALL_%d %04X\n", cc, *addr);
    return 0;
}

byte CALL(const word* addr)
{
    trace_instruction("CALL %04X\n", *addr);
    return 0;
}

byte PUSH(const word* value)
{
    trace_instruction("PUSH %04X\n", *value);
    return 0;
}

byte RST(const byte value)
{
    trace_instruction("RST %02X\n", value);
    return 0;
}

byte OUT(const byte* port, const byte* value)
{
    trace_instruction("OUT %02X, %02X\n", *port, *value);
    return 0;
}
byte IN(const byte* port, const byte* value)
{
    trace_instruction("IN %02X, %02X\n", *port, *value);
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


// CB prefixed
byte BIT(const byte bit, const byte* reg)
{
    trace_instruction("BIT %d, %02X\n", bit, *reg);
    return 0;
}
byte RES(const byte bit, const byte* reg)
{
    trace_instruction("RES %d, %02X\n", bit, *reg);
    return 0;
}
byte SET(const byte bit, const byte* reg)
{
    trace_instruction("SET %d, %02X\n", bit, *reg);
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
