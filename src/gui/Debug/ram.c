#include "gui/debug/ram.h"
#include "gui/gui.h"
#include "memory/memory.h"

static char search_input[9] = "";
static int search_value = 0;
static bool search_active = false;
static int last_addr = -1;

static char addr_search_input[9] = "";
static bool locate_addr = false;
static int addr_to_locate = 0;
// output: renders searchable memory dump and address navigation UI
void render_ram_dump()
{
    igSetNextWindowSize((ImVec2){750, 230}, ImGuiCond_Once);
    igBegin("Memory Dump", NULL, 0);

    igText("Selected Bank: %d", *get_mem_read(0xFFFF));
    ImVec4 value_color = get_color_vector(255, 200, 100, 255); // yellow/gold
    ImVec4 addr_color = get_color_vector(150, 255, 150, 255); // green
    ImVec4 highlight_color = get_color_vector(255, 100, 100, 255); // red

    igSeparator();

    // create search input
    igAlignTextToFramePadding();
    igText("Search (hex): ");
    igSameLine(0, 5);
    igSetNextItemWidth(100); // set width of input box
    if (igInputText("##search", search_input, sizeof(search_input),ImGuiInputTextFlags_CharsHexadecimal | ImGuiInputTextFlags_CharsUppercase, NULL, NULL))
    {
        // when receiving input, update the search value
        if(strlen(search_input) > 0)
        {
            search_value = (int) strtol(search_input, NULL, 16);
            search_active = true;
        }
        else search_active = false;
    }
    igSameLine(0, 5);
    if (igButton("Find Next", (ImVec2){0, 0}) && search_active)
    {
        // locate and update the next addr
        for (int addr = last_addr + 1; addr <= 0xFFFF; addr++)
        {
            if (*get_mem_read(addr) == search_value)
            {
                last_addr = addr;
                break;
            }
        }
    }
    igSameLine(0, 5);
    if (igButton("Clear", (ImVec2){0, 0}))
    {
        // clear search
        search_input[0] = '\0';
        search_active = false;
        last_addr = -1;
    }

    igSameLine(0, 5);
    igDummy((ImVec2){45, 0});
    igSameLine(0, 5);
    igAlignTextToFramePadding();
    igText("Address (hex): ");
    igSameLine(0, 5);
    igSetNextItemWidth(100); // set width of input box
    if(igInputText("##addr_search", addr_search_input, sizeof(addr_search_input),ImGuiInputTextFlags_CharsHexadecimal | ImGuiInputTextFlags_CharsUppercase, NULL, NULL))
    {
        if (strlen(addr_search_input) == 0)
            locate_addr = false;
    }
    igSameLine(0, 5);
    if (igButton("Go to Address", (ImVec2){0, 0}))
    {
        addr_to_locate = (int) strtol(addr_search_input, NULL, 16);
        locate_addr = true;
    }


    igSeparator();
    if (igBeginTable("MemoryView", 18,  ImGuiTableFlags_RowBg | ImGuiTableFlags_ScrollY  | ImGuiTableFlags_SizingFixedFit, (ImVec2){0, 0}, 0))
    {
        // create the headers of the table
        igTableSetupColumn("Address", ImGuiTableColumnFlags_WidthFixed, 60, 0);
        for (int i = 0; i < 16; i++)
        {
            char header[3];
            snprintf(header, sizeof(header), "%02X", i);
            igTableSetupColumn(header, ImGuiTableColumnFlags_WidthFixed, 25, 0);
        }
        igTableSetupColumn("ASCII", ImGuiTableColumnFlags_WidthFixed, 140, 0);
        igTableSetupScrollFreeze(0, 1);
        igTableHeadersRow();

        // fill the data row with the ram values
        for (int i = 0; i <= 0xFFFF; i += 16)
        {
            igTableNextRow(0, 0);

            // if last_addr is in this row scroll to it
            if (last_addr >= i && last_addr < i + 16)
                igSetScrollHereY(0.5f);

            if (locate_addr && addr_to_locate >= i && addr_to_locate < i + 16)
            {
                igSetScrollHereY(0.5f);
            }

            // set column to the first one (address) and fill with the address
            igTableSetColumnIndex(0);
            igTextColored(addr_color, "%04X", i);

            // loop on to the next 16 columns and fill with the ram values
            for (int j = 0; j < 16; j++)
            {
                igTableSetColumnIndex(j + 1);
                if (i + j <= 0xFFFF)
                {
                    byte value = *get_mem_read(i + j);
                    // highlight if matches search value
                    if (search_active && value == search_value || (locate_addr && (i + j) == addr_to_locate))
                        igTextColored(highlight_color, "%02X", value);
                    else
                        igTextColored(value_color, "%02X", value);
                }
                else igText("  ");
            }

            // set index to column 17 (ASCII values)
            igTableSetColumnIndex(17);
            char ascii[17] = {0};
            // write the 16 ASCII values to the table
            for (int j = 0; j < 16 && i + j <= 0xFFFF; j++)
            {
                char c = (char) *get_mem_read(i + j);
                if (c >= 32 && c <= 126) ascii[j] = c;
                else ascii[j] = '.';
            }
            igText("%s", ascii);
        }

        igEndTable();
    }

    igEnd();
}