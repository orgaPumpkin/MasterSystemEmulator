#include "../../include/cpu/handlers.h"
#include <stdarg.h>
#include <stdio.h>

int ADD_A(byte* reg) {return 0;}
int ADC_A(byte* reg) {return 0;}
int SUB(byte* reg) {return 0;}
int SBC_A(byte* reg) {return 0;}
int AND(byte* reg) {return 0;}
int XOR(byte* reg) {return 0;}
int OR(byte* reg) {return 0;}
int CP(byte* reg) {return 0;}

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

byte DJNZ(byte* d)
{
    trace_instruction("DJNZ %02X\n", *d);
    return 0;
}

byte JR(byte* d)
{
    trace_instruction("JR %02X\n", *d);
    return 0;
}

byte JR_CC(bool cc, byte* d)
{
    trace_instruction("JR_%d %02X\n", cc, *d);
    return 0;
}



byte LD_W(word* dst, word* src)
{
    trace_instruction("LD %04X, %04X\n", *dst, *src);
    return 0;
}

byte LD_B(byte* dst, byte* src)
{
    trace_instruction("LD %02X, %02X\n", *dst, *src);
    return 0;
}

byte ADD_W(word* dst, word* src)
{
    trace_instruction("ADD %04X, %04X\n", *dst, *src);
    return 0;
}

byte ADD_B(byte* dst, byte* src)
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


void trace_instruction(const char* format, ...)
{
    va_list args;
    va_start(args, format);

    // stdout for now, later switched to custom debug console
    vfprintf(stdout, format, args);

    va_end(args);
}
