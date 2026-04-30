#include <stdio.h>
#include <sys/time.h>
#include "cpu/cpu.h"
#include "cpu/decoders.h"
#include "ports/ports.h"
#include "gui/gui.h"
#include "vdp/vdp.h"
#include "cpu/interrupts.h"
#include "gui/video.h"
#include "psg/psg.h"

// 313 scan lines per frame, 50 frames per second
#define FRAME_RATE 50
#define SCAN_LINES_PER_FRAME 313
#define SCAN_LINES_PER_SECOND (SCAN_LINES_PER_FRAME * FRAME_RATE)
#define CYCLES_PER_SCAN_LINE (int)((CYCLES_PER_SECOND / (float)SCAN_LINES_PER_SECOND)+0.5) // round to nearest integer
#define MS_PER_FRAME (1000.0 / FRAME_RATE)

#undef main

// output: returns the current time in milliseconds
long double currentMillis()
{
    struct timeval tp;

    gettimeofday(&tp, NULL);
    return tp.tv_sec * 1000 + tp.tv_usec / 1000.0;
}

// input: pointer to the frame start time
// output: waits until one frame duration has elapsed
void delay_frame(long double* st)
{
    long double elapsed = currentMillis() - *st;
    if (elapsed > MS_PER_FRAME) {
        // program is running behind
        if (elapsed - MS_PER_FRAME > 100)
            // if it's more than 100ms behind, reset the timer to avoid long delays
            *st = currentMillis() - MS_PER_FRAME;
    }
    else
    {
        // accurate delay loop
        while (elapsed < MS_PER_FRAME)
        {
            elapsed = currentMillis() - *st;
        }
    }
}

// output: initializes the emulator's CPU, memory, video and GUI resources, and handles the main menu loop
// returns whether initialization was successful
int setup()
{
    // Initialize tables and memory
    init_cpu();
    init_tables();
    init_vdp();
    init_gui();
    init_ports();

    // main menu loop
    while (main_menu && sdl_running) {
        yield_gui();
    }

    // if the user closed the window while in the main menu
    if (!sdl_running) {
        cleanup_gui();
        return 0;
    }

    init_video();
    init_psg(true);

    // if the ROM is a card
    if (ROM_type == items[0]) {
        init_mem(bios_path, rom_path, NULL);
        get_ports()->memory_enables = 0b11001011; // Enable I/O, RAM and card
    } else {
        init_mem(bios_path, NULL, rom_path);
        get_ports()->memory_enables = 0b10101011; // Enable I/O, RAM and cartridge
    }
    if (use_bios) get_ports()->memory_enables = 0b11100011; // Enable I/O, RAM and BIOS

    return 1;
}

// output: main program loop, runs the GUI and emulation
int main()
{
    // initialize emulator and show main menu
    if (!setup()) return 0;
    printf("Started!\n");


    long double st = currentMillis();   // frame's start time
    int cycles = 0; // number of cycles executed in the current scanline
    // main emulation loop
    while (sdl_running) {
        // Run VDP (draw a scanline) and handle interrupts
        bool MI_interrupt = run_vdp();
        cycles += handle_interrupts(MI_interrupt);

        // delay for a set time per frame
        if (vdp.v_counter == SCAN_LINES_PER_FRAME-1) {
            yield_gui();    // render GUI
            delay_frame(&st);
            st += MS_PER_FRAME;
        }

        // Emulate one scanline worth of CPU cycles
        while (cycles < CYCLES_PER_SCAN_LINE) {
            int this_cycles = run_cpu();
            // fetch/execute overlapping
            this_cycles -= opcode_bytes*4;
            if (this_cycles < opcode_bytes*4) this_cycles = opcode_bytes*4;
            cycles += this_cycles;
            // generate sound each cycle
            for (int i = 0; i < this_cycles; i++) {
                generate_sound();
            }
        }
        // reset cycle counter (allow spillover to the next frame of extra cycles)
        cycles -= CYCLES_PER_SCAN_LINE;
    }

    cleanup_gui();
    return 0;
}
