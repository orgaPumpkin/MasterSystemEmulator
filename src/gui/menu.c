#include "gui/menu.h"
#include "gui/gui.h"
#include "sfd.h"
#include "string.h"
#include "gui/keyboard.h"
#include "config_handler.h"

#ifdef _WIN32
#include <direct.h>
#define getcwd _getcwd
#define chdir _chdir
#else
#include <unistd.h>
#endif

#define MAX_LIB_CAPACITY 20

char* bios_path = NULL;
char* rom_path = NULL;
bool use_bios = false;
bool use_sound = true;
const char* items[] = { "Card", "Cartridge"};
const char* ROM_type = "Cartridge";
static bool show_keybinds_window = false;

// output: returns the next SDL scancode pressed by the user
SDL_Scancode record_key()
{
    SDL_Event event;
    while (1) {
        while (SDL_PollEvent(&event)) {
            if (event.type == SDL_KEYDOWN) {
                return event.key.keysym.scancode;
            }
        }
    }
}


library_item_t roms_library[MAX_LIB_CAPACITY];
int library_count = 0;

// output: renders and updates the main menu
void render_main_menu()
{
    load_config_json(get_keybinds(), KEY_RESET + 1, roms_library, &library_count);
    ImGuiViewport* viewport = igGetMainViewport();
    igSetNextWindowPos(viewport->Pos, ImGuiCond_Always, (ImVec2){0, 0});
    igSetNextWindowSize(viewport->Size, ImGuiCond_Always);
    // window
    igBegin("MasterSystemEmulator", NULL, ImGuiWindowFlags_NoTitleBar | ImGuiWindowFlags_NoResize | ImGuiWindowFlags_NoMove | ImGuiWindowFlags_NoCollapse);
    if (igButton("Import Game", (ImVec2){0,0})) {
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
            roms_library[library_count].path = rom_path;
            roms_library[library_count].name = strrchr(rom_path, '\\') ? strrchr(rom_path, '\\')+1 : rom_path;
            library_count = (library_count + 1) % MAX_LIB_CAPACITY;
            save_config_json(get_keybinds(), KEY_RESET + 1, roms_library, library_count);
        }
        chdir(cwd);
    }

    // BIOS selection
    igSameLine(0, 15);
    igCheckbox("Use BIOS", &use_bios);

    igSameLine(0, 15);
    char button_label[100] = "Select BIOS: ";
    if (bios_path) {
        strncat(button_label, strrchr(bios_path, '\\') ? strrchr(bios_path, '\\')+1 : bios_path, sizeof(button_label)-1);
    } else {
        button_label[11] = 0;
    }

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

    // ROM type selection
    igSameLine(0, 15);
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

    igSameLine(0, 15);
    if (igButton("Keybindings", (ImVec2){0, 0})) show_keybinds_window = !show_keybinds_window;
    if (show_keybinds_window)
    {
        if (igBegin("Keybindings Configuration", &show_keybinds_window, 0))
        {
            igText("Keybindings:");
            SDL_Scancode* kb = get_keybinds();
            if (igBeginTable("P1binds", 2,  ImGuiTableFlags_RowBg | ImGuiTableFlags_ScrollY  | ImGuiTableFlags_SizingFixedFit, (ImVec2){0, igGetWindowHeight()-igGetCursorPosY()-50}, 0)) {
                // create the headers of the table
                igTableSetupColumn("action", ImGuiTableColumnFlags_WidthFixed, 100, 0);
                igTableSetupColumn("key", ImGuiTableColumnFlags_WidthFixed, 100, 0);
                igTableSetupScrollFreeze(0, 1);
                igTableHeadersRow();

                for (int i = 0; i <= KEY_HARD_RESET; i++) {
                    igTableNextRow(0, 0);
                    igTableSetColumnIndex(0);
                    igText(key_names[i]);
                    igTableSetColumnIndex(1);
                    igPushID_Int(i);
                    if (igButton(SDL_GetScancodeName(kb[i]), (ImVec2){100,0})) {
                        kb[i] = record_key();
                        save_config_json(kb, KEY_RESET + 1, roms_library, library_count);
                    }
                    igPopID();
                }
                igEndTable();
            }
        }
        igEnd();
    }

    igCheckbox("Start Paused", &is_stopped);

    // enable sound
    igSameLine(0, 15);
    igCheckbox("Enable Sound", &use_sound);



    igSeparator();
    igDummy((ImVec2){0, 25.0f});

    for (int i = 0; i < library_count; i++)
    {
        igPushID_Int(i);
        if (igButton(roms_library[i].name, (ImVec2){100, 100}))
        {
            main_menu = false;
            rom_path = roms_library[i].path;
        }
        igPopID();

        // calculate overflow games
        if (i < library_count - 1)
        {
            ImVec2 rect_max, win_pos;
            rect_max = igGetItemRectMax();
            win_pos = igGetWindowPos();
            float next_x = rect_max.x + igGetStyle()->ItemSpacing.x + 100;
            if (next_x < win_pos.x + igGetWindowWidth())
                igSameLine(0, -1);
        }
    }
    igEnd();
}

// output: frees dynamically allocated menu strings
void menu_cleanup()
{
    for (int i = 0; i < library_count; i++)
    {
        if (roms_library[i].path) free(roms_library[i].path);
        if (roms_library[i].name) free(roms_library[i].name);
    }
    if (bios_path) free(bios_path);
}