//
// Created by Cyber_User on 11/24/2025.
//

#ifndef MASTERSYSTEMEMULATOR_GUI_H
#define MASTERSYSTEMEMULATOR_GUI_H

#include "SDL.h"
#include "vdp/vdp.h"

void init_win();

void yield_sdl();

void refresh_screen();
void refresh_line();

void sdl_cleanup();

extern int sdl_running;

#endif //MASTERSYSTEMEMULATOR_GUI_H
