#ifndef MASTERSYSTEMEMULATOR_KEYBOARD_H
#define MASTERSYSTEMEMULATOR_KEYBOARD_H

#include <SDL_scancode.h>
#include "types.h"

enum keys {
    KEY_UP1 = 0,
    KEY_DOWN1,
    KEY_LEFT1,
    KEY_RIGHT1,
    KEY_BUTTON11,
    KEY_BUTTON21,
    KEY_UP2,
    KEY_DOWN2,
    KEY_LEFT2,
    KEY_RIGHT2,
    KEY_BUTTON12,
    KEY_BUTTON22,
    KEY_RESET,
    KEY_HARD_RESET
};

extern const char* key_names[];

SDL_Scancode* get_keybinds();

byte get_io_a();
byte get_io_b();

bool reset_interrupt();

#endif //MASTERSYSTEMEMULATOR_KEYBOARD_H