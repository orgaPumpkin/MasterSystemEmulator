#include "gui/debug/trace.h"
#include "gui/gui.h"
#include "cpu/handlers.h"
#include "cpu/cpu.h"

bool is_stopped = false;
bool step_over = false;
int breakpoint_addr = -1;
void render_trace()
{
    igSetNextWindowSize((ImVec2){300, 450}, ImGuiCond_Once);

    igBegin("Just In-Time Disassembler", NULL, 0);

    igBeginDisabled(is_stopped);
    if (igButton("Stop", (ImVec2){0,0})) is_stopped = true;
    igEndDisabled();

    igSameLine(0, -1);

    igBeginDisabled(!is_stopped);
    if (igButton("Continue", (ImVec2){0,0})) is_stopped = false;

    igSameLine(0, -1);

    if (igButton("Step Over", (ImVec2){0,0})) step_over = true;
    igEndDisabled();

    // Breakpoint input for the disassembly view
    igSeparator();
    static char addr_input[16] = "0000";
    igText("Breakpoint:");
    igSameLine(0, -1);
    igInputText("##addr", addr_input, sizeof(addr_input), 0, NULL, NULL);

    if (igButton("Set", (ImVec2){0,0}))
    {
        int addr = (int)strtol(addr_input, NULL, 16);
        breakpoint_addr = addr;
    }
    igSameLine(0, -1);
    if (igButton("Remove", (ImVec2){0,0}))
    {
        breakpoint_addr = -1;
    }

    // JIT Disassembly view
    igSeparator();
    igBeginChild_Str("JIT_Disassembly", (ImVec2){0,0}, false, 0);
    int start_index = trace_buffer.total_instructions < MAX_INSTRUCTIONS ? 0 : trace_buffer.index;
    bool pc_found = false;
    for (int i = 0; i < trace_buffer.total_instructions; i++)
    {
        int index = (start_index + i) % MAX_INSTRUCTIONS;
        trace_instruction_t* instruction = &trace_buffer.lines[index];
        if (instruction->PC == prevPC)
        {
            pc_found = true;
            igTextColored((ImVec4) {1.0f, 1.0f, 0.0f, 1.0f}, "-> 0x%04X: %s", instruction->PC, instruction->instruction);
            igSetScrollHereY(0.5f);
        }
        else igText("   0x%04X: %s", instruction->PC, instruction->instruction);
    }
    if (!pc_found)
    {
        igTextColored((ImVec4) {1.0f, 0.0f, 0.0f, 1.0f}, "-> 0x%04X: ???", cpu.PC);
        igSetScrollHereY(0.5f);
    }
    igEndChild();
    igEnd();
}

