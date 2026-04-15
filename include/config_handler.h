#ifndef MASTERSYSTEMEMULATOR_CONFIG_HANDLER_H
#define MASTERSYSTEMEMULATOR_CONFIG_HANDLER_H
#include "cJSON/cJSON.h"
#include "SDL_scancode.h"
#include "gui/menu.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>

#ifdef _WIN32
#include <direct.h>
#include <stdbool.h>

#define mkdir_cross(path) _mkdir(path)
#define PATH_SEP "\\"
#else
#include <sys/types.h>
    #define mkdir_cross(path) mkdir(path, 0755)
    #define PATH_SEP "/"
#endif

void save_config_json(SDL_Scancode* keybinds, int keybinds_count,
                      library_item_t* roms_library, int library_count,
                      bool use_bios, char* bios_path);

void load_config_json(SDL_Scancode* keybinds, int keybinds_count,
                      library_item_t* roms_library, int* library_count,
                      bool* use_bios, char** bios_path);

#endif //MASTERSYSTEMEMULATOR_CONFIG_HANDLER_H
