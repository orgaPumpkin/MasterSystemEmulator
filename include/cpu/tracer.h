#ifndef MASTERSYSTEMEMULATOR_TRACER_H
#define MASTERSYSTEMEMULATOR_TRACER_H

#include <uthash/uthash.h>
#include "types.h"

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

void trace_instruction(const char* format, ...);

#endif //MASTERSYSTEMEMULATOR_TRACER_H