#include "gui/debug/trace.h"
#include "gui/gui.h"
#include "cpu/cpu.h"
#include "cpu/tracer.h"

bool is_stopped = false;
bool step_over = false;
int breakpoint_addr = -1;
bool follow_pc = true;

// input: operand text from the disassembly
// output: returns the color to be used to draw that operand
ImVec4 get_operand_color(const char* operand)
{
    if (isalpha(operand[0])) return get_color_vector(100, 200, 255, 255);
    if (operand[0] == '0' && operand[1] == 'x') return get_color_vector(255, 200, 100, 255);
    if (operand[0] == '(') return get_color_vector(150, 255, 150, 255);
    return get_color_vector(255, 200, 100, 255);
}

// input: instruction address and text and current/breakpoint flags
// output: draws one instruction row in the trace window
void draw_colored_instruction(uint16_t pc, const char* instruction, bool is_current, bool is_break)
{

    if (is_current)
    {
        igTextColored(get_color_vector(255, 255, 0, 255), "-> 0x%04X: %s", pc, instruction);
        return;
    }

    if (is_break)
    {
        igTextColored(get_color_vector(255, 0, 0, 255), "   0x%04X: %s", pc, instruction);
        return;
    }

    igTextColored(get_color_vector(148, 146, 141, 255), "   0x%04X: ", pc);
    igSameLine(0, 0);

    ImVec4 operator_color = get_color_vector(200, 150, 255, 255);
    ImVec4 operand_color1 = {0};
    ImVec4 operand_color2 = {0};


    char operator[16] = {0};
    char operands[2][32] = {0};
    bool found_space = false;
    int current_operand = 0;
    for (int i = 0, operator_index = 0, operand_index = 0; instruction[i]; i++)
    {
        if (!found_space && instruction[i] == ' ')
        {
            found_space = true;
            continue;
        }
        if (found_space)
        {
            if (instruction[i] == ',')
            {
                current_operand = 1;
                operand_index = 0;
                continue;
            }
            else if (instruction[i] == ' ' && current_operand == 1 && operand_index == 0) continue;
            else operands[current_operand][operand_index++] = instruction[i];
        }
        else operator[operator_index++] = instruction[i];

    }

    igTextColored(operator_color, "%s", operator);
    if (operands[0][0] != '\0')
    {
        operand_color1 = get_operand_color(operands[0]);

        igSameLine(0, 0);
        igText(" ");
        igSameLine(0, 0);
        igTextColored(operand_color1, "%s", operands[0]);

        if (operands[1][0] != '\0')
        {
            operand_color2 = get_operand_color(operands[1]);
            igSameLine(0, 0);
            igText(", ");
            igSameLine(0, 0);
            igTextColored(operand_color2, "%s", operands[1]);
        }
    }
}

// output: renders and updates the disassembly debug window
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
    igSetNextItemWidth(100);
    igInputText("##addr", addr_input, sizeof(addr_input), ImGuiInputTextFlags_CharsHexadecimal | ImGuiInputTextFlags_CharsUppercase, NULL, NULL);

    if (igButton("Set", (ImVec2){0,0}))
    {
        int addr = (int)strtol(addr_input, NULL, 16);
        breakpoint_addr = addr;
    }

    igSameLine(0, -1);
    igBeginDisabled(breakpoint_addr == -1);
    if (igButton("Remove", (ImVec2){0,0})) breakpoint_addr = -1;
    igEndDisabled();
    
    igCheckbox("Follow PC", &follow_pc);
    // JIT Disassembly view
    igSeparator();
    igBeginChild_Str("JIT_Disassembly", (ImVec2){0,0}, false, 0);
    int start_index = trace_buffer.total_instructions < MAX_INSTRUCTIONS ? 0 : trace_buffer.index;

    // look up current pc entry in the hashmap
    pc_lookup_t* current_entry = NULL;
    HASH_FIND(hh, pc_map, &prevPC, sizeof(word), current_entry);

    for (int i = 0; i < trace_buffer.total_instructions; i++)
    {
        int index = (start_index + i) % MAX_INSTRUCTIONS;
        trace_instruction_t* instruction = &trace_buffer.lines[index];

        // highlight current instruction and breakpoint instruction in different colors
        if (current_entry != NULL && index == current_entry->buffer_index)
        {
            draw_colored_instruction(instruction->PC, instruction->instruction, true, false);
            // if follow pc is enabled, scroll to the current instruction
            if (follow_pc) igSetScrollHereY(0.5f);
        } else if (breakpoint_addr != -1 && instruction->PC == breakpoint_addr) {
            draw_colored_instruction(instruction->PC, instruction->instruction, false, true);
        }
        else draw_colored_instruction(instruction->PC, instruction->instruction, false, false);
    }

    igEndChild();
    igEnd();
}

