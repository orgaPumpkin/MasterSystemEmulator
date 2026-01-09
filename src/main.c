#include <stdio.h>
#include <sys/time.h>
#include "cpu/cpu.h"
#include "ports/ports.h"
#include "cpu/decoders.h"
#include "gui/gui.h"
#include "gui/keyboard.h"
#include "vdp/vdp.h"
#include "cpu/interrupts.h"
#include "vdp/vram.h"

// 262 scan lines per frame, 60 frames per second
#define SCAN_LINES_PER_SECOND (262 * 60)
#define CYCLES_PER_SECOND 3579545
#define MS_PER_FRAME (1000.0 / 60.0)

#undef main


long currentMillis() {
    struct timeval tp;

    gettimeofday(&tp, NULL);
    return tp.tv_sec * 1000 + tp.tv_usec / 1000;
}

int main(int argc, char* argv[])
{
    log_file = stdout;
    log_file = fopen("trace.log", "w");

    bool active = true;
    int prevPC = 0xFFFF;
    const byte* opcode = NULL;

    // Initialize tables and memory
    init_cpu();
    init_tables();
    init_vdp();
    init_mem("roms/bios-no-delay.sms", NULL, "roms/tests/zexall.sms");
    // get_ports()->memory_enables = 0b11100011; // Enable I/O, RAM and BIOS
    // get_ports()->memory_enables = 0b11001011; // Enable I/O, RAM and card
    get_ports()->memory_enables = 0b10101011; // Enable I/O, RAM and cartridge

    init_win();

    int cycles = 0;
    printf("Started!\n");
    while (active && sdl_running && cpu.PC < 0xFFFF)
    {
        long st = currentMillis(); // start time
        // Emulate one scanline
        while (cycles < CYCLES_PER_SECOND / SCAN_LINES_PER_SECOND)
        {
            logging_enabled = cpu.PC != prevPC && false;
            prevPC = cpu.PC;

            if (logging_enabled) fprintf(log_file,"%04X: ", cpu.PC);

            opcode = get_mem_read(cpu.PC);

            if (opcode == NULL) {
                fprintf(log_file, "Attempted to run disabled memory at PC: %04X\n", cpu.PC);
                active = false;
                break;
            }

            cpu.PC++;
            cpu.R++;
            cycles += decode(*opcode);
            if (logging_enabled) {
                fprintf(log_file,
                "%d %d %d %d %d %d %d %d\n"
                "A=%02X F=%02X\n"
                "B=%02X C=%02X\n"
                "D=%02X E=%02X\n"
                "H=%02X L=%02X\n"
                "IX=%04X\n"
                "IY=%04X\n"
                "SP=%04X\n"
                "PC=%04X\n\n\n",
                check_flag(FLAG_S), check_flag(FLAG_Z), check_flag(1 << 5), check_flag(FLAG_H), check_flag(1 << 3), check_flag(FLAG_PV), check_flag(FLAG_N), check_flag(FLAG_C),
                cpu.A, cpu.F,
                cpu.B, cpu.C,
                cpu.D, cpu.E,
                cpu.H, cpu.L,
                cpu.IX, cpu.IY,
                cpu.SP, cpu.PC);
                fflush(log_file);
            }
            // zexall debugging
            // if (prevPC == 0xC0F1 && *get_mem_read(0xC0F1) != 0x20 && *get_mem_read(0xC1E3) == 0x09 && *get_mem_read(0xC1E1) == 0x20) {
            //     fprintf(stdout, "CRC: %02X %02X %02X %02X\n", *get_mem_read(0xC05C), *get_mem_read(0xC05D), *get_mem_read(0xC05E), *get_mem_read(0xC05F));
            //     fflush(stdout);
            //     int b = 0;
            // }
            int a = 0;
        }
        if (!active) break;

        // reset cycle count for next scanline
        cycles = 0;

        // Run VDP and check for interrupts
        bool MI_interrupt = run_vdp();
        // refresh_line();

        // NMI has priority over MI
        if (reset_interrupt()) {
            printf("Non-Maskable Interrupt triggered! PC: %04X\n", cpu.PC);
            cycles += handle_nmi();

        } else if (MI_interrupt && !cpu.MI_delayed) {
            // if the maskable interrupt flip-flop is set, handle the interrupt
            if (cpu.IFF & 1) {
                // if the instruction is a block instruction (or HALT), the interrupt should return to the next instruction
                if (prevPC == cpu.PC) {
                    // if the instruction is a prefixed block instruction
                    if (*opcode == 0xED || *opcode == 0xDD || *opcode == 0xFD) cpu.PC++;
                    cpu.PC++;
                }
                cycles += handle_mi();
            }
            clear_vdp_interrupt();
        }

        yield_sdl();
        // delay SDL for a set time per frame
        if (vdp.v_counter == 261)
        {
            long elapsed = currentMillis() - st;
            if (elapsed > MS_PER_FRAME) {
                printf("Running %ld ms behind!\n", elapsed - (long)MS_PER_FRAME);
            } else {
                // while (elapsed < MS_PER_FRAME)
                // {
                //     elapsed = currentMillis() - st;
                // }
            }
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
