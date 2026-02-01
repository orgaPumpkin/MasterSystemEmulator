#include "gui/debug/ram.h"
#include "gui/gui.h"
#include "memory/memory.h"

void render_ram_dump()
{
    igSetNextWindowSize((ImVec2){750, 230}, ImGuiCond_Once);
    igBegin("Memory Dump", NULL, 0);

    igText("Bank Select: %d", *get_mem_read(0xFFFF));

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

            // set column to the first one (address) and fill with the address
            igTableSetColumnIndex(0);
            igText("%04X", i);

            // loop on to the next 16 columns and fill with the ram values
            for (int j = 0; j < 16; j++)
            {
                igTableSetColumnIndex(j + 1);
                if (i + j <= 0xFFFF) igText("%02X", *get_mem_read(i + j));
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