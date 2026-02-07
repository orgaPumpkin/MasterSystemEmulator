#ifndef MASTERSYSTEMEMULATOR_HANDLERS_H
#define MASTERSYSTEMEMULATOR_HANDLERS_H

#include "types.h"
#include "stdio.h"
#include "uthash/uthash.h"

// ALU handlers
byte ADD_A(byte* reg);
byte ADC_A(byte* reg);
byte SUB(byte* reg);
byte SBC_A(byte* reg);
byte AND(byte* reg);
byte XOR(byte* reg);
byte OR(byte* reg);
byte CP(byte* reg);

// ALU_n handlers
byte ADD_A_N(byte* reg);
byte ADC_A_N(byte* reg);
byte SUB_N(byte* reg);
byte SBC_A_N(byte* reg);
byte AND_N(byte* reg);
byte XOR_N(byte* reg);
byte OR_N(byte* reg);
byte CP_N(byte* reg);


// ROT handlers
byte RLC(byte* reg);
byte RRC(byte* reg);
byte RL(byte* reg);
byte RR(byte* reg);
byte SLA(byte* reg);
byte SRA(byte* reg);
byte SLL(byte* reg);
byte SRL(byte* reg);



byte NOP();
byte EX_RP_RP(word* reg_1, word* reg_2);
byte EX_MEM_RP_RP(word* reg_1, word* reg_2);
byte DJNZ(byte _d);
byte JR(byte _d);
byte JR_CC(byte index, byte _d);

byte LD_RP_NN(word* rp, word nn);
byte ADD_RP_RP(word* reg_1, word* reg_2);

byte LD_MEM_RP_R(word* rp, byte* reg);
byte LD_R_MEM_RP(byte* reg, word* rp);
byte LD_MEM_NN_RP(word nn, word* rp);
byte LD_MEM_NN_R(word nn, byte* reg);
byte LD_RP_MEM_NN(word* rp, word nn);
byte LD_R_MEM_NN(byte* r, word nn);
byte LD_R_N(byte* r, byte n);
byte LD_R_Special(byte* reg_1, byte* reg_2);

byte INC_RP(word* rp);
byte DEC_RP(word* rp);
byte INC_R(byte* reg);
byte DEC_R(byte* reg);

byte RLCA();
byte RRCA();
byte RLA();
byte RRA();
byte DAA();
byte CPL();
byte SCF();
byte CCF();

byte LD_R_R(byte* reg_1, byte* reg_2);
byte LD_RP_RP(word* reg_1, word* reg_2);
byte HALT();



byte RET_CC(byte index);
byte POP_RP(word* rp);
byte RET();
byte EXX();
byte JP_RP(word* rp);

byte JP_CC(byte index, word nn);

byte JP_NN(word nn);

byte OUT_N_R(const byte* port, const byte* value_reg);
byte OUT_R_R(const byte* port, const byte* value_reg);
byte OUT_R_0(const byte* port);

byte IN_R_N(byte* reg, const byte* port);
byte IN_R_R(byte* dst_reg, const byte* port_reg);

byte DI();
byte EI();

byte CALL_CC(byte index, word nn);

byte PUSH_RP(word* rp);
byte CALL_NN(word nn);

// ALU n

byte RST(byte value);


// CB prefixed
byte BIT(byte bit, const byte* reg);
byte RES(byte bit, byte* reg);
byte SET(byte bit, byte* reg);
byte RES_LD(byte bit, byte* reg, byte* copy_reg);
byte SET_LD(byte bit, byte* reg, byte* copy_reg);

byte IN_FLAGS(const byte* port_reg);

// ED prefixed
byte SBC_RP(word* reg_1, word* reg_2);
byte ADC_RP(word* reg_1, word* reg_2);
byte NEG_R(byte* reg);
byte RETN();
byte RETI();
byte IM(byte mode);
byte NONI();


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


// LD ROT handlers
byte RLC_LD(byte* i__d, byte* copy_reg);
byte RRC_LD(byte* i__d, byte* copy_reg);
byte RL_LD(byte* i__d, byte* copy_reg);
byte RR_LD(byte* i__d, byte* copy_reg);
byte SLA_LD(byte* i__d, byte* copy_reg);
byte SRA_LD(byte* i__d, byte* copy_reg);
byte SLL_LD(byte* i__d, byte* copy_reg);
byte SRL_LD(byte* i__d, byte* copy_reg);


byte RRD();
byte RLD();

#define MAX_LINE_LENGTH 20
#define MAX_INSTRUCTIONS 10000
typedef struct
{
    char instruction[MAX_LINE_LENGTH];
    word PC;
} trace_instruction_t;
typedef struct
{
    trace_instruction_t lines[MAX_INSTRUCTIONS];
    int total_instructions;
    int index;
} trace_buffer_t;
typedef struct {
    word PC;
    int buffer_index;
    UT_hash_handle hh;
} pc_lookup_t;

extern pc_lookup_t* pc_map;
extern trace_buffer_t trace_buffer;
extern int prevPC;
#endif //MASTERSYSTEMEMULATOR_HANDLERS_H
