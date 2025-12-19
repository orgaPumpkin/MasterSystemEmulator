#include <stdio.h>
#include "vdp/vdp_commands.h"
#include "vdp/vdp.h"
#include "vdp/vram.h"
#include "cpu/cpu.h"
void send_vdp_command(byte command)
{
    if (vdp.received_first_byte)
    {
        vdp.mode = command >> 6;
        vdp.addr = ((command & 0x3F) << 8) | vdp.first_command;



        if (vdp.mode == 2 && (command & 0x0F) < 11) {
            // write to register only for mode 2 and register < 11
            vdp.registers[command & 0x0F] = vdp.first_command;
            // fprintf(stdout,"PC: 0x%04X, wrote 0x%02X to VDP register %X\n", cpu.PC,
            //         vdp.first_command, command & 0x0F);
        // } else {
        //     fprintf(stdout,"PC: 0x%04X, mode: %s, addr: 0x%04X\n", cpu.PC,
        //         vdp.mode == 0 ? "VRAM read" :
        //         vdp.mode == 1 ? "VRAM write" :
        //         vdp.mode == 2 ? "Register write" : "CRAM write",
        //         vdp.addr);
        }

        vdp.received_first_byte = false;
        return;
    }
    vdp.first_command = command;
    vdp.received_first_byte = true;
}

void send_vdp_data(byte data)
{
    // write data to VRAM for modes 0,1,2 and to CRAM for mode 3
    if (vdp.mode != 3) vram.data[vdp.addr] = data;
    else vram.cram[vdp.addr & 0x1F] = data;

    // if (data != 0)  // avoid flooding the log with zero writes
    //     fprintf(stdout,"PC: 0x%04X, wrote data: 0x%02X to %s at addr: 0x%04X\n", cpu.PC, data,
    //             vdp.mode != 3 ? "VRAM" : "CRAM", vdp.mode != 3 ? vdp.addr : vdp.addr & 0x1F);

    vdp.addr = (vdp.addr + 1) % 0x4000; // wrap around address if exceeding VRAM size
}

void get_vdp_data(byte* port)
{
    if (vdp.mode == 0) *port = vram.data[vdp.addr];
    // fprintf(stdout,"PC: 0x%04X, read data: 0x%02X from VRAM at addr: 0x%04X\n", cpu.PC, *port, vdp.addr);
    vdp.addr = (vdp.addr + 1) % 0x4000; // wrap around address if exceeding VRAM size
}
