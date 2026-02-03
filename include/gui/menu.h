#ifndef MASTERSYSTEMEMULATOR_MENU_H
#define MASTERSYSTEMEMULATOR_MENU_H
#include <stdbool.h>

void render_main_menu();

extern const char* bios_path;
extern const char* rom_path;
extern bool use_bios;
extern const char* items[];
extern const char* ROM_type;

#endif //MASTERSYSTEMEMULATOR_MENU_H