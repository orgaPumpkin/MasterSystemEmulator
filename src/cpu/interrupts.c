#include "cpu/interrupts.h"
#include "cpu/cpu.h"
#include "cpu/helpers.h"
#include "gui/keyboard.h"
#include "vdp/vdp.h"

byte handle_nmi()
{
    cpu.IFF = cpu.IFF & 0xFE;   // reset interrupt flip-flop 1
    stack_push_w(cpu.PC);
    cpu.PC = 0x0066;
    return 11;
}

byte handle_mi()
{
    cpu.IFF = 0;  // clear both interrupt flip-flops
    stack_push_w(cpu.PC);
    cpu.PC = 0x0038;
    return 13;  // MI takes 2 additional cycles
}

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
            // if the instruction is a block instruction (or HALT), the interrupt should return to the next instruction
            if (prevPC == cpu.PC) {
                // if the instruction is a prefixed block instruction
                if (*last_opcode == 0xED || *last_opcode == 0xDD || *last_opcode == 0xFD) cpu.PC++;
                cpu.PC++;
            }
            // handle interrupt
            cycles += handle_mi();
        }
        clear_vdp_interrupt();
    }
    return cycles;
}