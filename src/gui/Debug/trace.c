#include "gui/debug/trace.h"
#include "gui/gui.h"
#include "cpu/handlers.h"
bool is_stopped = false;
bool step_over = false;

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
    igEndDisabled();

    igSameLine(0, -1);

    igBeginDisabled(!is_stopped);
    if (igButton("Step Over", (ImVec2){0,0})) step_over = true;
    igEndDisabled();
    igEnd();
}

