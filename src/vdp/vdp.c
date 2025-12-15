#include "vdp/vdp.h"
#include "ports/ports.h"

#define VISIBLE_SCREEN_HEIGHT 192
#define TOTAL_SCREEN_HEIGHT 262
#define FRAME_INTERRUPT_ENABLED (vdp.registers[1] & (1 << 5))
#define LINE_INTERRUPT_ENABLED (vdp.registers[0] & (1 << 4))

vdp_t vdp;

void init_vdp() {
    // Initialize VDP registers to power-on values
    vdp.registers[0] = 0x36;
    vdp.registers[1] = 0xA0;
    vdp.registers[2] = 0xFF;
    vdp.registers[3] = 0xFF;
    vdp.registers[4] = 0xFF;
    vdp.registers[5] = 0xFF;
    vdp.registers[6] = 0xFB;
    vdp.registers[7] = 0x00;
    vdp.registers[8] = 0x00;
    vdp.registers[9] = 0x00;
    vdp.registers[0xA] = 0xFF;
    vdp.line_int_counter = vdp.registers[0xA];
    vdp.v_counter = 0;
    vdp.pending_interrupt = 0;
}

// return: is there an interrupt waiting
bool run_vdp()
{

    vdp.pending_interrupt |= gen_vdp_interrupt();

    vdp.v_counter = (vdp.v_counter + 1) % TOTAL_SCREEN_HEIGHT;  // increment vertical counter
    return vdp.pending_interrupt;
}

bool gen_vdp_interrupt()
{
    bool new_interrupt = 0;

    // reload line interrupt counter if out of visible screen
    if (vdp.v_counter > VISIBLE_SCREEN_HEIGHT) {
        vdp.line_int_counter = vdp.registers[0xA];
    }

    // if last line in frame and frame int enabled
    if (vdp.v_counter == VISIBLE_SCREEN_HEIGHT && FRAME_INTERRUPT_ENABLED) {
        set_vdp_status_bit(7);  // set frame interrupt flag
        new_interrupt = 1;  // assert interrupt
    }

    // if line interrupt counter reaches zero
    if (vdp.line_int_counter == 0) {
        vdp.line_int_counter = vdp.registers[0xA];  // reload line interrupt counter
        if (LINE_INTERRUPT_ENABLED) {
            new_interrupt = 1;  // assert interrupt
        }

    } else {
        vdp.line_int_counter--;  // decrement line interrupt counter
    }

    return new_interrupt;
}

void clear_vdp_interrupt()
{
    vdp.pending_interrupt = 0;
}
