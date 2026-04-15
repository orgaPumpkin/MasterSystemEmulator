#include "config_handler.h"
#include "gui/keyboard.h"

// output: returns the config path for the current system
static char* get_config_path()
{
    static char path[512];

#ifdef _WIN32
    char* appdata = getenv("APPDATA");
        if (appdata) {
            snprintf(path, sizeof(path), "%s\\MasterSystemEmulator", appdata);
            mkdir_cross(path);
            snprintf(path, sizeof(path), "%s\\MasterSystemEmulator\\config.json", appdata);
        } else {
            strcpy(path, "config.json");
        }
#else
    char* home = getenv("HOME");
    if (home) {
        snprintf(path, sizeof(path), "%s/.config/MasterSystemEmulator", home);
        mkdir_cross(path);
        snprintf(path, sizeof(path), "%s/.config/MasterSystemEmulator/config.json", home);
    } else {
        strcpy(path, "config.json");
    }
#endif

    return path;
}


// input: keybinds, library items, and their counts to save to the config
// output: writes the config JSON
void save_config_json(SDL_Scancode* keybinds, int keybinds_count, library_item_t* roms_library, int library_count)
{
    cJSON* root = cJSON_CreateObject(); // root json object

    // save keybinds to json
    cJSON* keybinds_obj = cJSON_CreateObject();
    for (int i = 0; i < keybinds_count; i++)
        cJSON_AddNumberToObject(keybinds_obj, key_names[i], keybinds[i]);
    cJSON_AddItemToObject(root, "keybinds", keybinds_obj);

    // save games to json library
    cJSON* libraries = cJSON_CreateArray();
    for (int i = 0; i < library_count; i++)
    {
        // save path and name
        cJSON* lib = cJSON_CreateObject();
        cJSON_AddStringToObject(lib, "name", roms_library[i].name);
        cJSON_AddStringToObject(lib, "path", roms_library[i].path);
        cJSON_AddItemToArray(libraries, lib);
    }
    cJSON_AddItemToObject(root, "game_libraries", libraries);


    // write to json file
    char* json_string = cJSON_Print(root);
    FILE* file = fopen(get_config_path(), "w");
    if (file)
    {
        fprintf(file, "%s", json_string);
        fclose(file);
    }

    // cjson cleanup
    cJSON_Delete(root);
    free(json_string);
}

// input: buffers for the keybinds and library and pointers to their counts
// output: loads the config JSON to the provided structures
void load_config_json(SDL_Scancode* keybinds, int keybinds_count, library_item_t* roms_library, int* library_count)
{
    // open config.json from appdata
    FILE* file = fopen(get_config_path(), "r");
    if (!file) return;

    // read file size and allocate buffer
    fseek(file, 0, SEEK_END);
    long length = ftell(file);
    fseek(file, 0, SEEK_SET);
    char* content = malloc(length + 1);
    fread(content, 1, length, file);
    content[length] = '\0';
    fclose(file);

    // parse content into root json
    cJSON* root = cJSON_Parse(content);
    free(content);
    if (!root) return;

    // load keybinds from json
    cJSON* keybinds_obj = cJSON_GetObjectItem(root, "keybinds");
    if (keybinds_obj)
    {
        for (int i = 0; i < keybinds_count; i++)
        {
            cJSON* item = cJSON_GetObjectItem(keybinds_obj, key_names[i]);
            if (item) keybinds[i] = (SDL_Scancode)item->valueint;
        }
    }

    // load games from json
    cJSON* libraries = cJSON_GetObjectItem(root, "game_libraries");
    if (libraries)
    {
        *library_count = cJSON_GetArraySize(libraries);
        for (int i = 0; i < *library_count; i++)
        {
            // load name and path
            cJSON* lib = cJSON_GetArrayItem(libraries, i);
            cJSON* path = cJSON_GetObjectItem(lib, "path");
            cJSON* name = cJSON_GetObjectItem(lib, "name");
            if (path && name)
            {
                // allocate and copy path and name to library
                roms_library[i].path = malloc(strlen(path->valuestring) + 1);
                strcpy(roms_library[i].path, path->valuestring);
                roms_library[i].name = malloc(strlen(name->valuestring) + 1);
                strcpy(roms_library[i].name, name->valuestring);
            }
        }
    }

    cJSON_Delete(root);
}