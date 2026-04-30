#include "cpu/tracer.h"

#include <stdarg.h>

#include "cpu/cpu.h"
#include "gui/gui.h"
#include "gui/video.h"

trace_buffer_t trace_buffer = {0};
pc_lookup_t *pc_map = NULL;
// input: instruction format string and its arguments
// output: records/updates one trace line and handles stopping
void trace_instruction(const char* format, ...)
{
    va_list args;
    va_start(args, format);
    pc_lookup_t* entry = NULL;
    HASH_FIND(hh, pc_map, &prevPC, sizeof(word), entry);
    // existing entry
    if (entry != NULL)
    {
        vsnprintf(trace_buffer.lines[entry->buffer_index].instruction,MAX_LINE_LENGTH, format, args);
    }
    else
    {
        // override existing entry (circular buffer)
        if (trace_buffer.total_instructions >= MAX_INSTRUCTIONS)
        {
            word old_pc = trace_buffer.lines[trace_buffer.index].PC;
            pc_lookup_t* old_entry = NULL;
            HASH_FIND(hh, pc_map, &old_pc, sizeof(word), old_entry); // find the old entry
            // remove it from the hashmap
            if (old_entry != NULL)
            {
                HASH_DEL(pc_map, old_entry);
                free(old_entry);
            }
        }

        trace_buffer.lines[trace_buffer.index].PC = prevPC;
        vsnprintf(trace_buffer.lines[trace_buffer.index].instruction, MAX_LINE_LENGTH, format, args);

        // add the new entry to the hashmap
        pc_lookup_t* new_entry = malloc(sizeof(pc_lookup_t));
        new_entry->PC = prevPC;
        new_entry->buffer_index = trace_buffer.index;
        HASH_ADD(hh, pc_map, PC, sizeof(word), new_entry);

        // update the circular buffer
        trace_buffer.index = (trace_buffer.index + 1) % MAX_INSTRUCTIONS;
        if (trace_buffer.total_instructions < MAX_INSTRUCTIONS)
            trace_buffer.total_instructions++;
    }

    va_end(args);
    while (is_stopped && !step_over && sdl_running)
    {
        yield_gui();
        refresh_screen();
    }
    step_over = false;
}