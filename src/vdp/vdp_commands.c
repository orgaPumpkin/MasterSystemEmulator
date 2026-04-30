#include "vdp/vdp_commands.h"
#include "vdp/vdp.h"
#include "vdp/vram.h"

// input: byte written to the VDP command port
// output: updates command latch, mode, address or VDP register
void send_vdp_command(byte command)
{
    if (vdp.received_first_byte)
    {
        // break command up into mode and address
        vdp.mode = command >> 6;
        vdp.addr = ((command & 0x3F) << 8) | vdp.first_command;

        // if mode 2 and register < 11
        if (vdp.mode == 2 && (command & 0x0F) < VDP_REGISTER_COUNT) {
            // write value to register
            vdp.registers[command & 0x0F] = vdp.first_command;
        }
        // other commands just set mode and address
        vdp.received_first_byte = false;
    } else {
        // save first byte
        vdp.first_command = command;
        vdp.received_first_byte = true;
    }
}

// input: byte written to the VDP data port
// output: writes data to VRAM/CRAM and increments VDP address
void send_vdp_data(byte data)
{
    // command is reset when data sent
    vdp.received_first_byte = false;

    // write data to VRAM for modes 0,1,2 and to CRAM for mode 3
    if (vdp.mode != 3) vram.data[vdp.addr] = data;
    else vram.cram[vdp.addr & 0x1F] = data;

    vdp.addr = (++vdp.addr) % VRAM_SIZE; // wrap around address if exceeding VRAM size
}

// input: the port to write the VDP data byte to
// output: reads data from if mode is 0 and increments VDP address
void get_vdp_data(byte* port)
{
    if (vdp.mode == 0) {
        *port = vram.data[vdp.addr];
    }
    vdp.addr = (++vdp.addr) % VRAM_SIZE; // wrap around address if exceeding VRAM size
}
