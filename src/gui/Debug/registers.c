#include "gui/debug/registers.h"
#include "gui/gui.h"
#include "vdp/vdp.h"
#include "cpu/flags.h"

void render_cpu_regs()
{
    igSetNextWindowSize((ImVec2){215, 320}, ImGuiCond_Once);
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
    igBeginChild_Str("A_box", (ImVec2){85, 35}, true, 0);
    igTextColored(label_color, "A");
    igSameLine(0, -1);
    igTextColored(value_color, " $%02X", cpu.A);
    igEndChild();

    igSameLine(0, 5);

    igBeginChild_Str("F_box", (ImVec2){85, 35}, true, 0);
    igTextColored(label_color, "F");
    igSameLine(0, -1);
    igTextColored(value_color, " $%02X", cpu.F);
    igEndChild();

    // B and C
    igBeginChild_Str("B_box", (ImVec2){85, 35}, true, 0);
    igTextColored(label_color, "B");
    igSameLine(0, -1);
    igTextColored(value_color, " $%02X", cpu.B);
    igEndChild();

    igSameLine(0, 5);

    igBeginChild_Str("C_box", (ImVec2){85, 35}, true, 0);
    igTextColored(label_color, "C");
    igSameLine(0, -1);
    igTextColored(value_color, " $%02X", cpu.C);
    igEndChild();

    // D and E
    igBeginChild_Str("D_box", (ImVec2){85, 35}, true, 0);
    igTextColored(label_color, "D");
    igSameLine(0, -1);
    igTextColored(value_color, " $%02X", cpu.D);
    igEndChild();

    igSameLine(0, 5);

    igBeginChild_Str("E_box", (ImVec2){85, 35}, true, 0);
    igTextColored(label_color, "E");
    igSameLine(0, -1);
    igTextColored(value_color, " $%02X", cpu.E);
    igEndChild();



    // H and L
    igBeginChild_Str("H_box", (ImVec2){85, 35}, true, 0);
    igTextColored(label_color, "H");
    igSameLine(0, -1);
    igTextColored(value_color, " $%02X", cpu.H);
    igEndChild();

    igSameLine(0, 5);

    igBeginChild_Str("L_box", (ImVec2){85, 35}, true, 0);
    igTextColored(label_color, "L");
    igSameLine(0, -1);
    igTextColored(value_color, " $%02X", cpu.L);
    igEndChild();


    // IX and IY
    igBeginChild_Str("IX_box", (ImVec2){85, 35}, true, 0);
    igTextColored(label_color, "IX");
    igSameLine(0, -1);
    igTextColored(value_color, " $%04X", cpu.IX);
    igEndChild();

    igSameLine(0, 5);

    igBeginChild_Str("IY_box", (ImVec2){85, 35}, true, 0);
    igTextColored(label_color, "IY");
    igSameLine(0, -1);
    igTextColored(value_color, " $%04X", cpu.IY);
    igEndChild();

    // PC and SP
    igBeginChild_Str("PC_box", (ImVec2){85, 35}, true, 0);
    igTextColored(label_color, "PC");
    igSameLine(0, -1);
    igTextColored(value_color, " $%04X", cpu.PC);
    igEndChild();

    igSameLine(0, 5);

    igBeginChild_Str("SP_box", (ImVec2){85, 35}, true, 0);
    igTextColored(label_color, "SP");
    igSameLine(0, -1);
    igTextColored(value_color, " $%04X", cpu.SP);
    igEndChild();

    igEnd();
}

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