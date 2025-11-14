#include "../include/cpu/cpu.h"
#include "../include/memory/memory.h"
#include "../include/ports/ports.h"

int main()
{
    // Initialize tables and memory
    init_tables();
    init_mem("roms/bios.sms", "roms/card.sms", "roms/cartridge.sms");
    get_ports()->memory_enables = 0b11100011; // Enable I/O, BIOS and RAM
    return 0;
}