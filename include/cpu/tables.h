#ifndef MASTERSYSTEMEMULATOR_TABLES_H
#define MASTERSYSTEMEMULATOR_TABLES_H


#include "handlers.h"
typedef struct cpu_t cpu_t;
typedef int (*alu_handler)(byte*);

extern byte* table_r[8];
extern word* table_rp[4];
extern word* table_rp2[4];
extern alu_handler table_alu[8];


void init_tables();
bool table_cc_get(int index);

#endif //MASTERSYSTEMEMULATOR_TABLES_H
