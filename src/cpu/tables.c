#include "../../include/cpu/tables.h"
#include "../../include/cpu/cpu.h"

byte* table_r[8];
word* table_rp[4];
word* table_rp2[4];
byte table_cc_mask[8];


void init_tables(cpu_t* cpu)
{
    // 8-bit registers (entry 6 is for memory at address HL)
    table_r[0] = &cpu->B;
    table_r[1] = &cpu->C;
    table_r[2] = &cpu->D;
    table_r[3] = &cpu->E;
    table_r[4] = &cpu->H;
    table_r[5] = &cpu->L;
    table_r[6] = NULL;
    table_r[7] = &cpu->A;

    // Paired registers containing SP
    table_rp[0] = &cpu->BC;
    table_rp[1] = &cpu->DE;
    table_rp[2] = &cpu->HL;
    table_rp[3] = &cpu->SP;

    // Paired registers containing AF
    table_rp2[0] = &cpu->BC;
    table_rp2[1] = &cpu->DE;
    table_rp2[2] = &cpu->HL;
    table_rp2[3] = &cpu->AF;


    table_cc_mask[0] = 1 << 6;  // Not Zero flag
    table_cc_mask[1] = 1 << 6;  // Zero flag
    table_cc_mask[2] = 1 << 0;  // Not Carry flag
    table_cc_mask[3] = 1 << 0;  // Carry flag
    table_cc_mask[4] = 1 << 2;  // Not Parity/Overflow flag
    table_cc_mask[5] = 1 << 2;  // Parity/Overflow flag
    table_cc_mask[6] = 1 << 7;  // Not Sign flag (Positive)
    table_cc_mask[7] = 1 << 7;  // Sign flag (Negative)
}

// Getters and Setters function for the tables
byte* table_r_get(int index) {return table_r[index];}
void table_r_set(int index, byte value) {*table_r[index] = value;}

word* table_rp_get(int index) {return table_rp[index];}
void table_rp_set(int index, word value) {*table_rp[index] = value;}

word* table_rp2_get(int index) {return table_rp2[index];}
void table_rp2_set(int index, word value) {*table_rp2[index] = value;}

bool table_cc_get(cpu_t* cpu, int index)
{
    byte cc_mask = table_cc_mask[index];
    bool set = (cpu->F & cc_mask) != 0;
    return ((index % 2)) == set;    // Odd indexes check for set, even indexes for not set
}
