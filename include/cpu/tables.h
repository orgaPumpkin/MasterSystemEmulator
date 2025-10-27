#ifndef MASTERSYSTEMEMULATOR_TABLES_H
#define MASTERSYSTEMEMULATOR_TABLES_H

#include "../types.h"

typedef struct cpu_t cpu_t;

void init_tables(cpu_t* cpu);
byte* table_r_get(int index);
void table_r_set(int index, byte value);

word* table_rp_get(int index);
void table_rp_set(int index, word value);

word* table_rp2_get(int index);
void table_rp2_set(int index, word value);

bool table_cc_get(cpu_t* cpu, int index);

#endif //MASTERSYSTEMEMULATOR_TABLES_H
