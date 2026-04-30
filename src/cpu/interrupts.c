#include "cpu/interrupts.h"
#include "cpu/cpu.h"
#include "cpu/helpers.h"
#include "gui/keyboard.h"
#include "vdp/vdp.h"

// output: handles a non maskable interrupt and returns cycles taken
byte handle_nmi()
{
    cpu.IFF = cpu.IFF & 0xFE;   // reset interrupt flip-flop 1
    stack_push_w(cpu.PC);
    cpu.PC = 0x0066;
    return 11;
}

// output: handles a maskable interrupt and returns cycles taken
byte handle_mi()
{
    cpu.IFF = 0;  // clear both interrupt flip-flops
    stack_push_w(cpu.PC);
    cpu.PC = 0x0038;
    return 13;  // MI takes 2 additional cycles
}

// input: whether a maskable interrupt request is pending
// output: handles all interrupts and returns extra cycles taken
int handle_interrupts(bool MI_interrupt)
{
    int cycles = 0;
    // NMI has priority over MI
    if (reset_interrupt()) {
        printf("Non-Maskable Interrupt triggered! PC: %04X\n", cpu.PC);
        cycles += handle_nmi();

    } else if (MI_interrupt && !cpu.MI_delayed) {
        // if the maskable interrupt flip-flop is set, handle the interrupt
        if (cpu.IFF & 1) {
            // if the instruction is a block instruction (or HALT)
            if (prevPC == cpu.PC) {
                // make sure the interrupt return's to the next instruction
                cpu.PC++;
                // if the instruction is a prefixed block instruction, skip the prefix byte too
                if (*last_opcode == 0xED || *last_opcode == 0xDD || *last_opcode == 0xFD) cpu.PC++;
            }
            // handle interrupt
            cycles += handle_mi();
        }
        clear_vdp_interrupt();
    }
    return cycles;
}