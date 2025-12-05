#include "vdp/vdp_commands.h"
#include "vdp/vdp.h"
#include "vdp/vram.h"
void send_vdp_command(byte command)
{
    if (vdp.received_first_byte)
    {
        vdp.mode = (((command >> 6) & 1) << 1) | ((command >> 7) & 1);
        vdp.addr = ((command & 0x3F) << 8) | vdp.first_command;

        if (vdp.mode == 2 && (command & 0x0F) < 11) // write to register only for mode 2 and register < 11
            vdp.registers[command & 0x0F] = vdp.first_command;

        vdp.received_first_byte = false;
        return;
    }
    vdp.first_command = command;
    vdp.received_first_byte = true;
}

void send_vdp_data(byte data)
{

    if (vdp.mode == 1 || vdp.mode == 2) vram.data[vdp.addr++] = data;
    if (vdp.mode == 3)
    {
        vram.cram[vdp.addr & 0x1F] = data;
        vdp.addr++;
    }
    if (vdp.addr > 0x3FFF) vdp.addr = 0; // wrap around address if exceeding VRAM size
}

void get_vdp_data(byte* port)
{
    if (vdp.mode == 0)
        *port = vram.data[vdp.addr++];

    if (vdp.addr > 0x3FFF) vdp.addr = 0; // wrap around address if exceeding VRAM size
}