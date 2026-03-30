#ifndef MASTERSYSTEMEMULATOR_GUI_H
#define MASTERSYSTEMEMULATOR_GUI_H

#define CIMGUI_DEFINE_ENUMS_AND_STRUCTS
#include "cimgui.h"
#include "cimgui_impl.h"
#include <stdio.h>
#define SDL_MAIN_HANDLED
#include <SDL.h>

#include "types.h"
#ifdef _MSC_VER
#include <windows.h>
#endif
#include <GL/gl.h>

#ifdef _WIN32
#include <GL/glu.h>
#include <windows.h>        // SetProcessDPIAware()
#endif

#ifdef IMGUI_HAS_IMSTR
#define igBegin igBegin_Str
#define igSliderFloat igSliderFloat_Str
#define igCheckbox igCheckbox_Str
#define igColorEdit3 igColorEdit3_Str
#define igButton igButton_Str
#endif

#define igGetIO igGetIO_Nil

#include "gui/menu.h"

void init_gui();
void yield_gui();

void cleanup_gui();

extern int sdl_running;
extern bool is_stopped;
extern bool step_over;
extern bool main_menu;
extern int breakpoint_addr;
ImVec4 get_color_vector(byte R, byte G, byte B, byte A);

#endif //MASTERSYSTEMEMULATOR_GUI_H
