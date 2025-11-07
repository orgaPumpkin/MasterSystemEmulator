#include "../../include/cpu/handlers.h"

int ADD_A(byte* reg) {return 0;}
int ADC_A(byte* reg) {return 0;}
int SUB(byte* reg) {return 0;}
int SBC_A(byte* reg) {return 0;}
int AND(byte* reg) {return 0;}
int XOR(byte* reg) {return 0;}
int OR(byte* reg) {return 0;}
int CP(byte* reg) {return 0;}


byte LD_W(word* dst, word* src) {}
byte LD_B(byte* dst, byte* src) {}
byte ADD_W(word* dst, word* src) {}
byte ADD_B(byte* dst, byte* src) {}
byte INC_W(word* dst) {}
byte INC_B(byte* dst) {}
byte DEC_W(word* dst) {}
byte DEC_B(byte* dst) {}

byte RLCA() {}
byte RRCA() {}
byte RLA() {}
byte RRA() {}
byte DAA() {}
byte CPL() {}
byte SCF() {}
byte CCF() {}