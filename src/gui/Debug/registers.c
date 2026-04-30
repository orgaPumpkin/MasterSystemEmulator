#include "gui/debug/registers.h"
#include "gui/gui.h"
#include "vdp/vdp.h"
#include "cpu/flags.h"

#define BOX_WIDTH 95
#define BOX_HEIGHT 35

#define RENDER_BOX(label, value_format, value) \
    igBeginChild_Str(label "_box", (ImVec2){BOX_WIDTH, BOX_HEIGHT}, true, 0); \
    igTextColored(label_color, label); \
    igSameLine(0, -1); \
    igTextColored(value_color, value_format, value); \
    igEndChild();

// output: renders the CPU registers and flags debug window
void render_cpu_regs()
{
    igSetNextWindowSize((ImVec2){215, 325}, ImGuiCond_Once);
    igBegin("Z80 Registers", NULL, 0);


    // flags
    const char* flags = "S Z Y H X P N C";
    char values[64];
    snprintf(values, sizeof(values), "%d %d %d %d %d %d %d %d",
             check_flag(FLAG_S), check_flag(FLAG_Z), check_flag(FLAG_F5), check_flag(FLAG_H),
             check_flag(FLAG_F3), check_flag(FLAG_PV), check_flag(FLAG_N), check_flag(FLAG_C));
    float avail = igGetContentRegionAvail().x;

    // centered flags
    float flags_width = igCalcTextSize(flags, NULL, false, 0).x;
    igSetCursorPosX((avail - flags_width) * 0.5f + igGetCursorPosX());
    igTextColored(get_color_vector(200, 150, 255, 255), "%s", flags);

    // centered flag values
    float values_width = igCalcTextSize(values, NULL, false, 0).x;
    igSetCursorPosX((avail - values_width) * 0.5f + igGetCursorPosX());
    igTextColored(get_color_vector(150, 255, 150, 255), "%s", values);

    igSeparator();

    // label and value colors
    ImVec4 label_color =  get_color_vector(100, 200, 255, 255);
    ImVec4 value_color = get_color_vector(255, 200, 100, 255);

    // A and F
    RENDER_BOX("A", " $%02X", cpu.A);
    igSameLine(0, 5);
    RENDER_BOX("F", " $%02X", cpu.F);

    // B and C
    RENDER_BOX("B", " $%02X", cpu.B);
    igSameLine(0, 5);
    RENDER_BOX("C", " $%02X", cpu.C);

    // D and E
    RENDER_BOX("D", " $%02X", cpu.D);
    igSameLine(0, 5);
    RENDER_BOX("E", " $%02X", cpu.E);

    // H and L
    RENDER_BOX("H", " $%02X", cpu.H);
    igSameLine(0, 5);
    RENDER_BOX("L", " $%02X", cpu.L);

    // IX and IY
    RENDER_BOX("IX", " $%04X", cpu.IX);
    igSameLine(0, 5);
    RENDER_BOX("IY", " $%04X", cpu.IY);

    // PC and SP
    RENDER_BOX("PC", " $%04X", prevPC);
    igSameLine(0, 5);
    RENDER_BOX("SP", " $%04X", cpu.SP);

    igEnd();
}

// output: renders the VDP register debug window
void render_vdp_regs()
{
    igSetNextWindowSize((ImVec2){130, 470}, ImGuiCond_Once);
    igBegin("VDP Registers", NULL, 0);
    // label and value colors
    ImVec4 label_color =  get_color_vector(100, 200, 255, 255);
    ImVec4 value_color = get_color_vector(255, 200, 100, 255);
    for (int i = 0; i < 11; i++)
    {
        char id[16];
        sprintf(id, "R%d_box", i);
        igBeginChild_Str(id, (ImVec2){85, 35}, true, 0);
        igTextColored(label_color, "R%d", i);
        igSameLine(0, -1);
        igTextColored(value_color, " $%02X", vdp.registers[i]);
        igEndChild();
    }
    igEnd();
}