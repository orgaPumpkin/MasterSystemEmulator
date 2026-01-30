#include <stdio.h>
#include <sys/time.h>
#include "cpu/cpu.h"
#include "ports/ports.h"
#include "cpu/decoders.h"
#include "gui/gui.h"
#include "vdp/vdp.h"
#include "cpu/interrupts.h"
#include "gui/video.h"

// 262 scan lines per frame, 60 frames per second
#define SCAN_LINES_PER_SECOND (262 * 60)
#define CYCLES_PER_SECOND 3579545
#define MS_PER_FRAME (1000.0 / 60.0)

#undef main

unsigned long currentMillis()
{
    struct timeval tp;

    gettimeofday(&tp, NULL);
    return tp.tv_sec * 1000 + tp.tv_usec / 1000;
}

void delay_frame(unsigned long* st)
{
    unsigned long elapsed = currentMillis() - *st;
    if (elapsed > MS_PER_FRAME) {
        if (elapsed - MS_PER_FRAME > 100)
            *st = currentMillis() - MS_PER_FRAME;
        else
            printf("Running %lu ms behind!\n", elapsed - (unsigned long)MS_PER_FRAME);
    }
    else
    {
        yield_gui();
        while (elapsed < MS_PER_FRAME)
        {
            elapsed = currentMillis() - *st;
        }
    }
}

int main()
{
    // Initialize tables and memory
    init_cpu();
    init_tables();
    init_vdp();
    init_gui();

    init_mem("roms/bios.sms", NULL, "roms/Sonic The Hedgehog 2 (Europe, Brazil) (En).sms");
    // get_ports()->memory_enables = 0b11100011; // Enable I/O, RAM and BIOS
    // get_ports()->memory_enables = 0b11001011; // Enable I/O, RAM and card
    get_ports()->memory_enables = 0b10101011; // Enable I/O, RAM and cartridge

    printf("Started!\n");
    unsigned long st = currentMillis();
    int cycles = 0;
    while (sdl_running) {
        // Emulate one scanline worth of CPU cycles
        while (cycles < CYCLES_PER_SECOND / SCAN_LINES_PER_SECOND && (!is_stopped || step_over)) {
            cycles += run_cpu();
            step_over = false;
        }

        if (is_stopped) {
            yield_gui();
            refresh_screen();
            continue;
        }

        // Run VDP and handle interrupts
        bool MI_interrupt = run_vdp();

        cycles = handle_interrupts(MI_interrupt, prevPC);

        // delay for a set time per frame
        if (vdp.v_counter == 261) {
            delay_frame(&st);
            st += MS_PER_FRAME;
        }

    }
    cleanup_gui();
    return 0;
}
