#include <stdio.h>

#include "../include/cpu/cpu.h"
#include "../include/memory/memory.h"
#include "../include/ports/ports.h"

int main()
{
    init_mem("../roms/bios.sms", "../roms/card.sms", "../roms/cartridge.sms");
    get_ports()->memory_enables = 0b11100011;
    return 0;
}
