#include <stdio.h>

#include <windows.h>
#include "cpu/cpu.h"
#include "ports/ports.h"
#include "cpu/decoders.h"
#include "gui/gui.h"
#include "vdp/vdp.h"

// 262 scan lines per frame, 60 frames per second
#define SCAN_LINES_PER_SECOND (262 * 60)
#define CYCLES_PER_SECOND 3579545

int main(int argc, char* argv[])
{
    printf("%ld", GetCurrentProcessorNumber());
    bool active = true;
    int prevPC = 0xFFFF;

    // Initialize tables and memory
    init_tables();
    init_vdp();
    init_mem("roms/bios.sms", "roms/card.sms", "roms/cartridge.sms");
    get_ports()->memory_enables = 0b11100011; // Enable I/O, BIOS and RAM
    init_win();

    while (active)
    {
        // Emulate one scanline
        for (int cycles = 0; cycles < CYCLES_PER_SECOND / SCAN_LINES_PER_SECOND;)
        {

            logging_enabled = cpu.PC != prevPC;
            prevPC = cpu.PC;

            if (logging_enabled) printf("%04X: ", cpu.PC);

            const byte* opcode = get_mem_read(cpu.PC);
            cpu.PC += 1;
            cycles += decode(*opcode);
        }

        sdl_event_poll(0, 0, 255); // set background to blue during cpu execution

        // Run VDP and check for interrupts
        if (run_vdp()) {
            // TODO: handle VDP interrupt
            printf("VDP Interrupt triggered!\n");
            clear_vdp_interrupt();
        }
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
