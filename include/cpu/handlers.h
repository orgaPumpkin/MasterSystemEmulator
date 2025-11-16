//
// Created by Cyber_User on 11/5/2025.
//

#ifndef MASTERSYSTEMEMULATOR_HANDLERS_H
#define MASTERSYSTEMEMULATOR_HANDLERS_H
#include "../types.h"
// ALU handlers
byte ADD_A(byte*);
byte ADC_A(byte*);
byte SUB(byte*);
byte SBC_A(byte*);
byte AND(byte*);
byte XOR(byte*);
byte OR(byte*);
byte CP(byte*);

// ROT handlers
byte RLC(byte* reg);
byte RRC(byte* reg);
byte RL(byte* reg);
byte RR(byte* reg);
byte SLA(byte* reg);
byte SRA(byte* reg);
byte SLL(byte* reg);
byte SRL(byte* reg);

// LD ROT handlers
byte RLC_LD(byte* reg, byte* copy_reg);
byte RRC_LD(byte* reg, byte* copy_reg);
byte RL_LD(byte* reg, byte* copy_reg);
byte RR_LD(byte* reg, byte* copy_reg);
byte SLA_LD(byte* reg, byte* copy_reg);
byte SRA_LD(byte* reg, byte* copy_reg);
byte SLL_LD(byte* reg, byte* copy_reg);
byte SRL_LD(byte* reg, byte* copy_reg);

// BLI Table handlers
byte LDI();
byte CPI();
byte INI();
byte OUTI();
byte LDD();
byte CPD();
byte IND();
byte OUTD();
byte LDIR();
byte CPIR();
byte INIR();
byte OTIR();
byte LDDR();
byte CPDR();
byte INDR();
byte OTDR();



byte NOP();
byte EX_W(word* ex_1, word* ex_2);
byte DJNZ(const byte* d);
byte JR(const byte* d);
byte JR_CC(byte condition, const byte* d);

byte LD_W(word* dst, const word* src);
byte LD_B(byte* dst, const byte* src);
byte ADD_W(word* dst, const word* src);
byte ADD_B(byte* dst, const byte* src);
byte INC_W(word* dst);
byte INC_B(byte* dst);
byte DEC_W(word* dst);
byte DEC_B(byte* dst);

byte RLCA();
byte RRCA();
byte RLA();
byte RRA();
byte DAA();
byte CPL();
byte SCF();
byte CCF();

byte HALT();

byte RET_CC(byte condition);
byte RET();
byte POP(word* dst);
byte EXX();
byte JP(const word* addr);
byte JP_CC(byte condition, const word* addr);

byte CALL_CC(byte condition, const word* addr);
byte CALL(const word* addr);
byte PUSH(const word* value);

byte RST(byte value);
byte OUT(const byte* port, const byte* value);
byte IN(const byte* port, const byte* value);
byte IN_FLAGS(const byte* port);

byte DI();
byte EI();



// CB prefixed
byte BIT(byte bit, const byte* reg);
byte RES(byte bit, const byte* reg);
byte SET(byte bit, const byte* reg);
byte RES_LD(byte bit, const byte* reg, byte* copy_reg);
byte SET_LD(byte bit, const byte* reg, byte* copy_reg);

// ED prefixed
byte SBC(word* dst, const word* src);
byte ADC(word* dst, const word* src);
byte NEG(byte* reg);
byte NEG_W(word* rp);
byte RETN();
byte RETI();
byte IM(byte mode);
byte NONI();


byte RRD();
byte RLD();

// DEBUG
void trace_instruction(const char* format, ...);


#endif //MASTERSYSTEMEMULATOR_HANDLERS_H
