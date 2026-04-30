#include "gui/keyboard.h"
#include "SDL.h"

const char* key_names[] = {
    "P1 Up",
    "P1 Down",
    "P1 Left",
    "P1 Right",
    "P1 Button 1",
    "P1 Button 2",
    "P2 Up",
    "P2 Down",
    "P2 Left",
    "P2 Right",
    "P2 Button 1",
    "P2 Button 2",
    "Reset",
    "Hard reset"
};

SDL_Scancode kb[] = {
    SDL_SCANCODE_UP,        // KEY_UP1
    SDL_SCANCODE_DOWN,      // KEY_DOWN1
    SDL_SCANCODE_LEFT,      // KEY_LEFT1
    SDL_SCANCODE_RIGHT,     // KEY_RIGHT1
    SDL_SCANCODE_K,         // KEY_BUTTON11
    SDL_SCANCODE_L,         // KEY_BUTTON21
    SDL_SCANCODE_W,         // KEY_UP2
    SDL_SCANCODE_S,         // KEY_DOWN2
    SDL_SCANCODE_A,         // KEY_LEFT2
    SDL_SCANCODE_D,         // KEY_RIGHT2
    SDL_SCANCODE_V,         // KEY_BUTTON12
    SDL_SCANCODE_B,         // KEY_BUTTON22
    SDL_SCANCODE_R,         // KEY_RESET
    SDL_SCANCODE_ESCAPE     // KEY_HARD_RESET
};

// output: the keybinds table
SDL_Scancode* get_keybinds()
{
    return kb;
}

// output: controller bits for IO port A
byte get_io_a()
{
    const byte* keyboard = SDL_GetKeyboardState(NULL);
    byte res = 0;

    if (keyboard[kb[KEY_UP1]])       res |= 1 << 0;  // up       P1
    if (keyboard[kb[KEY_DOWN1]])    res |= 1 << 1;  // down     P1
    if (keyboard[kb[KEY_LEFT1]])    res |= 1 << 2;  // left     P1
    if (keyboard[kb[KEY_RIGHT1]])   res |= 1 << 3;  // right    P1
    if (keyboard[kb[KEY_BUTTON11]]) res |= 1 << 4;  // button 1 P1
    if (keyboard[kb[KEY_BUTTON21]]) res |= 1 << 5;  // button 2 P1
    if (keyboard[kb[KEY_UP2]])      res |= 1 << 6;  // up       P2
    if (keyboard[kb[KEY_DOWN2]])    res |= 1 << 7;  // down     P2

    return ~res;    // inputs are active low
}
// output: returns active-low controller bits for IO port B
byte get_io_b()
{
    const byte* keyboard = SDL_GetKeyboardState(NULL);
    byte res = 0;

    if (keyboard[kb[KEY_LEFT2]])    res |= 1 << 0;  // left     P2
    if (keyboard[kb[KEY_RIGHT2]])   res |= 1 << 1;  // right    P2
    if (keyboard[kb[KEY_BUTTON12]]) res |= 1 << 2;  // button 1 P2
    if (keyboard[kb[KEY_BUTTON22]]) res |= 1 << 3;  // button 2 P2
    if (keyboard[kb[KEY_RESET]])    res |= 1 << 4;  // reset
    // bit 5 is unused
    // bits 6 and 7 are for the light gun, not implemented

    return ~res;    // inputs are active low
}


// output: returns true on reset key rising edge
bool reset_interrupt()
{
    static bool lastState = false;
    const byte* keyboard = SDL_GetKeyboardState(NULL);

    bool res = lastState == false && keyboard[kb[KEY_RESET]];
    lastState = keyboard[kb[KEY_RESET]];

    return res;
}

