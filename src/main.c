#include <stdio.h>

#include "cpu/cpu.h"
#include "ports/ports.h"
#include "cpu/decoders.h"
#include "gui/gui.h"


int main(int argc, char* argv[])
{
    // Initialize tables and memory
    init_tables();
    init_mem("roms/bios.sms", "roms/card.sms", "roms/cartridge.sms");
    //init_mem("C:\\Users\\Cyber_User\\Downloads\\Star-SMS-1.00\\star.sms", "roms/card.sms", "roms/cartridge.sms");
    get_ports()->memory_enables = 0b11100011; // Enable I/O, BIOS and RAM
    init_win();
    // pass on the bios
    while (1)
    {
        sdl_event_poll(0, 0, 255); // set background to blue during cpu execution

        printf("%04X: ", cpu.PC);
        const byte* opcode = get_mem_read(cpu.PC);
        cpu.PC += 1;
        byte cycles = decode(*opcode);
        //printf(" (%02X) Cycles: %d\n", *opcode, cycles);
        SDL_Delay(1);

    }
    sdl_cleanup();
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
    return 0;
}
