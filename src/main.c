#include <stdio.h>
#include <sys/time.h>
#include "cpu/cpu.h"
#include "ports/ports.h"
#include "cpu/decoders.h"
#include "gui/gui.h"
#include "gui/keyboard.h"
#include "vdp/vdp.h"
#include "cpu/interrupts.h"
#include "gui/video.h"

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

void delay_frame(long st) {
    long elapsed = currentMillis() - st;
    if (elapsed > MS_PER_FRAME) {
        printf("Running %ld ms behind!\n", elapsed - (long)MS_PER_FRAME);
    } else {
        yield_gui();
        while (elapsed < MS_PER_FRAME)
        {
            elapsed = currentMillis() - st;
        }
    }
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
    init_mem("roms/bios.sms", NULL, "roms/sonic2.sms");
    // get_ports()->memory_enables = 0b11100011; // Enable I/O, RAM and BIOS
    // get_ports()->memory_enables = 0b11001011; // Enable I/O, RAM and card
    get_ports()->memory_enables = 0b10101011; // Enable I/O, RAM and cartridge
    init_gui();
    int cycles = 0;
    printf("Started!\n");
    while (active && sdl_running && cpu.PC < 0xFFFF)
    {
        long st = currentMillis(); // start time
        // Emulate one scanline
        while (cycles < CYCLES_PER_SECOND / SCAN_LINES_PER_SECOND)
        {
            if (is_stopped && !step_over)
            {
                yield_gui();
                continue;
            }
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
            if (step_over) step_over = false;
        }
        if (!active) break;

        // reset cycle count for next scanline
        cycles = 0;
        // Run VDP and check for interrupts
        bool MI_interrupt = run_vdp();

        handle_interrupts(MI_interrupt, opcode, prevPC);

        // loop for a set time per frame
        if (vdp.v_counter == 261)
            delay_frame(st);

    }
    cleanup_gui();
    return 0;
}
