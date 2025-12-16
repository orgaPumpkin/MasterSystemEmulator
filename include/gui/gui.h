//
// Created by Cyber_User on 11/24/2025.
//

#ifndef MASTERSYSTEMEMULATOR_GUI_H
#define MASTERSYSTEMEMULATOR_GUI_H

#include "SDL.h"
#include "vdp/vdp.h"

void init_win();

void sdl_event_poll(Uint8 r, Uint8 g, Uint8 b);
void refresh_screen();

void sdl_cleanup();

extern int sdl_running;

#endif //MASTERSYSTEMEMULATOR_GUI_H
