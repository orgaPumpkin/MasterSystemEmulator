#include "../../include/cpu/handlers.h"
#include "../../include/cpu/cpu.h"
#include <stdarg.h>
#include <stdio.h>

// UNIMPLEMENTED HANDLERS
byte ADD_A(byte* reg)
{
    trace_instruction("ADD A, %02Xh\n", *reg);
    return 0;
}
byte ADC_A(byte* reg)
{
    trace_instruction("ADC A, %02Xh\n", *reg);
    return 0;
}
byte SUB(byte* reg)
{
    trace_instruction("SUB %02Xh\n", *reg);
    return 0;
}
byte SBC_A(byte* reg)
{
    trace_instruction("SBC A, %02Xh\n", *reg);
    return 0;
}
byte AND(byte* reg)
{
    trace_instruction("AND %02Xh\n", *reg);
    return 0;
}
byte XOR(byte* reg)
{
    trace_instruction("XOR %02Xh\n", *reg);
    return 0;
}
byte OR(byte* reg)
{
    trace_instruction("OR %02Xh\n", *reg);
    return 0;
}
byte CP(byte* reg)
{
    trace_instruction("CP %02Xh\n", *reg);
    return 0;
}

// ROT handlers
byte RLC(byte* reg)
{
    trace_instruction("RLC %02Xh\n", *reg);
    return 0;
}
byte RRC(byte* reg)
{
    trace_instruction("RRC %02Xh\n", *reg);
    return 0;
}
byte RL(byte* reg)
{
    trace_instruction("RL %02Xh\n", *reg);
    return 0;
}
byte RR(byte* reg)
{
    trace_instruction("RR %02Xh\n", *reg);
    return 0;
}
byte SLA(byte* reg)
{
    trace_instruction("SLA %02Xh\n", *reg);
    return 0;
}
byte SRA(byte* reg)
{
    trace_instruction("SRA %02Xh\n", *reg);
    return 0;
}
byte SLL(byte* reg)
{
    trace_instruction("SLL %02Xh\n", *reg);
    return 0;
}
byte SRL(byte* reg)
{
    trace_instruction("SRL %02Xh\n", *reg);
    return 0;
}



byte RLC_LD(byte* reg, byte* copy_reg)
{
    trace_instruction("RLC_LD %02Xh\n", *reg);
    return 0;
}
byte RRC_LD(byte* reg, byte* copy_reg)
{
    trace_instruction("RRC_LD %02Xh\n", *reg);
    return 0;
}
byte RL_LD(byte* reg, byte* copy_reg)
{
    trace_instruction("RL_LD %02Xh\n", *reg);
    return 0;
}
byte RR_LD(byte* reg, byte* copy_reg)
{
    trace_instruction("RR_LD %02Xh\n", *reg);
    return 0;
}
byte SLA_LD(byte* reg, byte* copy_reg)
{
    trace_instruction("SLA_LD %02Xh\n", *reg);
    return 0;
}
byte SRA_LD(byte* reg, byte* copy_reg)
{
    trace_instruction("SRA_LD %02Xh\n", *reg);
    return 0;
}
byte SLL_LD(byte* reg, byte* copy_reg)
{
    trace_instruction("SLL_LD %02Xh\n", *reg);
    return 0;
}
byte SRL_LD(byte* reg, byte* copy_reg)
{
    trace_instruction("SRL_LD %02Xh\n", *reg);
    return 0;
}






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




byte NOP()
{
    trace_instruction("NOP\n");
    return 0;
}

byte EX_W(word* ex_1, word* ex_2)
{
    trace_instruction("EX %04Xh, %04Xh\n", *ex_1, *ex_2);
    return 0;
}

byte DJNZ(const byte* d)
{
    trace_instruction("DJNZ %02Xh\n", *d);
    return 0;
}

byte JR(const byte* d)
{
    trace_instruction("JR %02Xh\n", *d);
    return 0;
}

byte JR_CC(byte condition, const byte* d)
{
    trace_instruction("JR_%d %02Xh\n", condition, *d);
    return 0;
}



byte LD_W(word* dst, const word* src)
{
    trace_instruction("LD %04Xh, %04Xh\n", *dst, *src);
    return 0;
}

byte LD_B(byte* dst, const byte* src)
{
    trace_instruction("LD %02Xh, %02Xh\n", *dst, *src);
    return 0;
}

byte ADD_W(word* dst, const word* src)
{
    trace_instruction("ADD %04Xh, %04Xh\n", *dst, *src);
    return 0;
}

byte ADD_B(byte* dst, const byte* src)
{
    trace_instruction("ADD %02Xh, %02Xh\n", *dst, *src);
    return 0;
}

byte INC_W(word* dst)
{
    trace_instruction("INC %04Xh\n", *dst);
    return 0;
}

byte INC_B(byte* dst)
{
    trace_instruction("INC %02Xh\n", *dst);
    return 0;
}

byte DEC_W(word* dst)
{
    trace_instruction("DEC %04Xh\n", *dst);
    return 0;
}

byte DEC_B(byte* dst)
{
    trace_instruction("DEC %02Xh\n", *dst);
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


byte RET_CC(byte condition)
{
    trace_instruction("RET %d\n", condition);
    return 0;
}

byte RET()
{
    trace_instruction("RET\n");
    return 0;
}

byte POP(word* dst)
{
    trace_instruction("POP %04Xh\n", *dst);
    return 0;
}

byte EXX()
{
    trace_instruction("EXX\n");
    return 0;
}

byte JP(const word* addr)
{
    trace_instruction("JP %04Xh\n", *addr);
    return 0;
}

byte JP_CC(byte condition, const word* addr)
{
    trace_instruction("JP_%d %04Xh\n", condition, *addr);
    return 0;
}

byte CALL_CC(byte condition, const word* addr)
{
    trace_instruction("CALL_%d %04Xh\n", condition, *addr);
    return 0;
}

byte CALL(const word* addr)
{
    trace_instruction("CALL %04Xh\n", *addr);
    return 0;
}

byte PUSH(const word* value)
{
    trace_instruction("PUSH %04Xh\n", *value);
    return 0;
}

byte RST(const byte value)
{
    trace_instruction("RST %02Xh\n", value);
    return 0;
}

byte OUT(const byte* port, const byte* value)
{
    trace_instruction("OUT %02Xh, %02Xh\n", *port, *value);
    return 0;
}
byte IN(const byte* port, const byte* value)
{
    trace_instruction("IN %02Xh, %02Xh\n", *port, *value);
    return 0;
}

byte IN_FLAGS(const byte* port)
{
    trace_instruction("IN_FLAGS %02Xh\n", *port);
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
    trace_instruction("BIT %d, %02Xh\n", bit, *reg);
    return 0;
}
byte RES(const byte bit, const byte* reg)
{
    trace_instruction("RES %d, %02Xh\n", bit, *reg);
    return 0;
}
byte SET(const byte bit, const byte* reg)
{
    trace_instruction("SET %d, %02Xh\n", bit, *reg);
    return 0;
}

byte RES_LD(const byte bit, const byte* reg, byte* copy_reg)
{
    trace_instruction("RES_LD %d, %02Xh\n", bit, *reg);
    return 0;
}
byte SET_LD(const byte bit, const byte* reg, byte* copy_reg)
{
    trace_instruction("SET_LD %d, %02Xh\n", bit, *reg);
    return 0;
}


// ED prefixed
byte SBC(word* dst, const word* src)
{
    trace_instruction("SBC %04Xh, %04Xh\n", *dst, *src);
    return 0;
}
byte ADC(word* dst, const word* src)
{
    trace_instruction("ADC %04Xh, %04Xh\n", *dst, *src);
    return 0;
}

byte NEG(byte* reg)
{
    trace_instruction("NEG %02Xh\n", *reg);
    return 0;
}

byte NEG_W(word* rp)
{
    trace_instruction("NEG_W %04Xh\n", *rp);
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
    if (mode != 2 && mode != 6)
    {
        printf("Warning: Interrupt mode set to unsupported mode %d\n", mode);
    }
    else trace_instruction("IM 1\n");
    return 0;
}

byte NONI()
{
    trace_instruction("NONI\n");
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
