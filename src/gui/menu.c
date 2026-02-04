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

char* bios_path = NULL;
char* rom_path = NULL;
bool use_bios = false;
const char* items[] = { "Card", "Cartridge"};
const char* ROM_type = "Cartridge";

void render_main_menu()
{
    // window
    igSetNextWindowSize((ImVec2){400,300}, ImGuiCond_Once);
    igBegin("MasterSystemEmulator", NULL, 0);

    // BIOS selection
    igCheckbox("Use BIOS", &use_bios);

    char button_label[100] = "Select BIOS: ";
    if (bios_path) {
        strncat(button_label, strrchr(bios_path, '\\') ? strrchr(bios_path, '\\')+1 : bios_path, sizeof(button_label)-1);
    } else {
        button_label[11] = 0;
    }
    igSameLine(0, 5);
    igBeginDisabled(!use_bios);
    if (igButton(button_label, (ImVec2){0,0})) {
        char cwd[1024];
        getcwd(cwd, sizeof(cwd));

        sfd_Options opt = {
            .title        = "Open BIOS File",
            .filter_name  = "ROM Files",
            .filter       = "*.sms|*.rom|*.bin",
        };

        const char* tmp = sfd_open_dialog(&opt);
        if (tmp) {
            bios_path = malloc(strlen(tmp)+1);
            strcpy(bios_path, tmp);
        }
        chdir(cwd);
    }
    igEndDisabled();

    igSeparator();
    // ROM selection
    char button_label2[100] = "Select ROM: ";
    if (rom_path) {
        strncat(button_label2, strrchr(rom_path, '\\') ? strrchr(rom_path, '\\')+1 : rom_path, sizeof(button_label2)-1);
    } else {
        button_label2[10] = 0;
    }

    if (igButton(button_label2, (ImVec2){0,0})) {
        char cwd[1024];
        getcwd(cwd, sizeof(cwd));
        sfd_Options opt = {
            .title        = "Open ROM File",
            .filter_name  = "ROM Files",
            .filter       = "*.sms|*.rom|*.bin",
        };

        const char* tmp = sfd_open_dialog(&opt);
        if (tmp) {
            rom_path = malloc(strlen(tmp)+1);
            strcpy(rom_path, tmp);
        }
        chdir(cwd);
    }

    // ROM type selection
    igText("ROM Type: ");
    igSameLine(0, 5);
    igSetNextItemWidth(120);
    if (igBeginCombo("##combo", ROM_type, 0))
    {
        for (int n = 0; n < 2; n++)
        {
            bool is_selected = (ROM_type == items[n]);
            if (igSelectable_Bool(items[n], is_selected, 0, (ImVec2){0,0}))
                ROM_type = items[n];
        }
        igEndCombo();
    }

    igSeparator();
    if (igButton("Start Emulator", (ImVec2){150,0})) main_menu = false;
    igEnd();
}