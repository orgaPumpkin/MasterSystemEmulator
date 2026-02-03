#include <unistd.h>
#include "gui/menu.h"
#include "gui/gui.h"
#include "sfd.h"
#include "string.h"


#ifdef _WIN32
#include <direct.h>
#define getcwd _getcwd
#define chdir _chdir
#else
#include <unistd.h>
#endif

const char* bios_path = "roms/bios.sms";
const char* rom_path = NULL;

void render_main_menu()
{
    igSetNextWindowSize((ImVec2){400,300}, ImGuiCond_Once);

    igBegin("MasterSystemEmulator", NULL, 0);

    char button_label[100] = "Select ROM: ";
    if (rom_path) {
        strncat(button_label, strrchr(rom_path, '\\') ? strrchr(rom_path, '\\')+1 : rom_path, sizeof(button_label)-1);
    } else {
        button_label[10] = 0;
    }

    if (igButton(button_label, (ImVec2){0,0})) {
        char cwd[1024];
        getcwd(cwd, sizeof(cwd));
        sfd_Options opt = {
            .title        = "Open ROM File",
            .filter_name  = "ROM Files",
            .filter       = "*.sms|*.rom|*.bin",
        };

        rom_path = sfd_open_dialog(&opt);
        chdir(cwd);
    }

    if (igButton("Start Emulator", (ImVec2){0,0})) main_menu = false;
    igEnd();
}