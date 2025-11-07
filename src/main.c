#include "../include/cpu/cpu.h"

int main()
{
    init_tables(cpu);
    init_mem("../roms/bios.sms", "../roms/card.sms", "../roms/cartridge.sms");
    get_ports()->memory_enables = 0b11100011;
    return 0;
}