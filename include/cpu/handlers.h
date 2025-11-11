//
// Created by Cyber_User on 11/5/2025.
//

#ifndef MASTERSYSTEMEMULATOR_HANDLERS_H
#define MASTERSYSTEMEMULATOR_HANDLERS_H
#include "../types.h"

int ADD_A(byte*);
int ADC_A(byte*);
int SUB(byte*);
int SBC_A(byte*);
int AND(byte*);
int XOR(byte*);
int OR(byte*);
int CP(byte*);

byte NOP();
byte EX_W(word* ex_1, word* ex_2);
byte DJNZ(byte* d);
byte JR(byte* d);
byte JR_CC(bool cc, byte* d);

byte LD_W(word* dst, word* src);
byte LD_B(byte* dst, byte* src);
byte ADD_W(word* dst, word* src);
byte ADD_B(byte* dst, byte* src);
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


// DEBUG
void trace_instruction(const char* format, ...);


#endif //MASTERSYSTEMEMULATOR_HANDLERS_H
