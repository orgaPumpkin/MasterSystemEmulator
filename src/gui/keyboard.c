#include "gui/keyboard.h"

#include <stdio.h>

#include "SDL.h"

byte get_io_a()
{
    const byte* keyboard = SDL_GetKeyboardState(NULL);
    byte res = 0;

    if (keyboard[SDL_SCANCODE_UP])      res |= 1 << 0;  // up       P1
    if (keyboard[SDL_SCANCODE_DOWN])    res |= 1 << 1;  // down     P1
    if (keyboard[SDL_SCANCODE_LEFT])    res |= 1 << 2;  // left     P1
    if (keyboard[SDL_SCANCODE_RIGHT])   res |= 1 << 3;  // right    P1
    if (keyboard[SDL_SCANCODE_K])       res |= 1 << 4;  // button 1 P1
    if (keyboard[SDL_SCANCODE_L])       res |= 1 << 5;  // button 2 P1
    if (keyboard[SDL_SCANCODE_W])       res |= 1 << 6;  // up       P2
    if (keyboard[SDL_SCANCODE_S])       res |= 1 << 7;  // down     P2

    return ~res;    // inputs are active low
}
byte get_io_b()
{
    const byte* keyboard = SDL_GetKeyboardState(NULL);
    byte res = 0;

    if (keyboard[SDL_SCANCODE_A])       res |= 1 << 0;  // left     P2
    if (keyboard[SDL_SCANCODE_D])       res |= 1 << 1;  // right    P2
    if (keyboard[SDL_SCANCODE_V])       res |= 1 << 2;  // button 1 P2
    if (keyboard[SDL_SCANCODE_B])       res |= 1 << 3;  // button 2 P2
    if (keyboard[SDL_SCANCODE_R])       res |= 1 << 4;  // reset
    // bit 5 is unused
    // bits 6 and 7 are for the light gun, not implemented

    return ~res;    // inputs are active low
}


bool reset_interrupt()
{
    static bool lastState = false;
    const byte* keyboard = SDL_GetKeyboardState(NULL);

    bool res = lastState == false && keyboard[SDL_SCANCODE_R];
    lastState = keyboard[SDL_SCANCODE_R];

    return res;
}

