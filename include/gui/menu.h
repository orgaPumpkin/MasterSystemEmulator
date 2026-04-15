#ifndef MASTERSYSTEMEMULATOR_MENU_H
#define MASTERSYSTEMEMULATOR_MENU_H
#include <stdbool.h>

void render_main_menu();
void menu_cleanup();

extern char* bios_path;
extern char* rom_path;
extern bool use_bios;
extern bool use_sound;
extern const char* items[];
extern const char* ROM_type;

typedef struct
{
    char* path;
    char* name;
}library_item_t;

#endif //MASTERSYSTEMEMULATOR_MENU_H