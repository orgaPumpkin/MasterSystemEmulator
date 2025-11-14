#ifndef MASTERSYSTEMEMULATOR_TABLES_H
#define MASTERSYSTEMEMULATOR_TABLES_H


#include "handlers.h"

typedef struct cpu_t cpu_t;

// Function pointer types for ALU and ROT handlers
typedef byte (*alu_handler)(byte*);
typedef byte (*rot_handler)(byte*);
typedef byte (*bli_handler)(byte*);

// Macro to get the appropriate register or memory location based on index for "r_table"
#define TABLE_R(index) \
    ((index) == 6 ? get_mem_write(cpu.HL) : table_r[index])

// extern declarations for tables
extern byte* table_r[8];
extern word* table_rp[4];
extern word* table_rp2[4];
extern alu_handler table_alu[8];
extern rot_handler table_rot[8];
extern bli_handler table_bli[4][4];


void init_tables();
bool table_cc_get(int index);

#endif //MASTERSYSTEMEMULATOR_TABLES_H
