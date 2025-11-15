#include <stdio.h>

#include "../include/cpu/cpu.h"
#include "../include/ports/ports.h"
#include "../include/cpu/decoders.h"

int main()
{
    // Initialize tables and memory
    init_tables();
    init_mem("roms/bios.sms", "roms/card.sms", "roms/cartridge.sms");
    get_ports()->memory_enables = 0b11100011; // Enable I/O, BIOS and RAM

    // pass on the bios
    while (cpu.PC <= 0x175)
    {
        printf("%04X: ", cpu.PC);
        const byte* opcode = get_mem_read(cpu.PC);
        cpu.PC += 1;
        decode(*opcode);
    }
    return 0;
}