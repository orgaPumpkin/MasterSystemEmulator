#include <stdio.h>

#include "../include/cpu/cpu.h"
#include "../include/ports/ports.h"
#include "../include/cpu/decoders.h"

int main()
{
    // Initialize tables and memory
    init_tables();
    init_mem("roms/bios.sms", "roms/card.sms", "roms/cartridge.sms");
    //init_mem("C:\\Users\\Cyber_User\\Downloads\\hello.bin", "roms/card.sms", "roms/cartridge.sms");
    get_ports()->memory_enables = 0b11100011; // Enable I/O, BIOS and RAM

    // pass on the bios
    while (*get_mem_read(cpu.PC) != 0/*cpu.PC <= 0x175*/)
    {
        printf("%04X: ", cpu.PC);
        const byte* opcode = get_mem_read(cpu.PC);
        cpu.PC += 1;
        decode(*opcode);

        printf(
                "AF=%04X BC=%04X DE=%04X HL=%04X  "
                "AF'=%04X BC'=%04X DE'=%04X HL'=%04X  "
                "IX=%04X IY=%04X  I=%02X R=%02X  "
                "SP=%04X PC=%04X\n",

                cpu.AF, cpu.BC, cpu.DE, cpu.HL,
                cpu._AF, cpu._BC, cpu._DE, cpu._HL,
                cpu.IX, cpu.IY,
                cpu.I, cpu.R,
                cpu.SP, cpu.PC
        );
    }


    return 0;
}