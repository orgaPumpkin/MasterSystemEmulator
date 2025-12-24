#ifndef MASTERSYSTEMEMULATOR_TABLES_H
#define MASTERSYSTEMEMULATOR_TABLES_H


#include "handlers.h"
#include "memory/memory.h"

typedef struct cpu_t cpu_t;

// Function pointer types for ALU and ROT handlers
typedef byte (*alu_handler)(byte*);
typedef byte (*rot_handler)(byte*);
typedef byte (*ld_rot_handler)(byte*, byte*);
typedef byte (*bli_handler)();


// Macro to get the appropriate register or memory location based on index for "r_table"
typedef enum table_state
{
    DEFAULT, IX_D, IY_D
}table_state_t;


extern table_state_t table_state;
extern byte d;

byte* table_r_indirect_read();
byte* table_r_indirect_write();

void remap_tables_hl(bool is_ix);
void restore_tables();

#define TABLE_R_READ(index) \
    ((index) == 6 ? table_r_indirect_read() : table_r[index])

#define TABLE_R_WRITE(index) \
    ((index) == 6 ? table_r_indirect_write() : table_r[index])

// extern declarations for tables
extern byte* table_r[8];
extern word* table_rp[4];
extern word* table_rp2[4];
extern alu_handler table_alu_r[8];
extern alu_handler table_alu_n[8];
extern rot_handler table_rot[8];
extern ld_rot_handler ld_table_rot[8];
extern bli_handler table_bli[4][4];


void init_tables();
bool table_cc_get(int index);

#endif //MASTERSYSTEMEMULATOR_TABLES_H
