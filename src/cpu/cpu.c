#include "cpu/cpu.h"

#include <stdlib.h>

#include "cpu/decoders.h"
#include "gui/gui.h"
cpu_t cpu;

// output: resets CPU registers, flags, and interrupt state
void init_cpu()
{
    cpu.AF = 0x40;
    cpu._AF = 0x00;
    cpu.BC = 0x00;
    cpu._BC = 0x00;
    cpu.DE = 0x00;
    cpu._DE = 0x00;
    cpu.HL = 0x00;
    cpu._HL = 0x00;
    cpu.I = 0x00;
    cpu.R = 0x00;
    cpu.SP = 0xDFF0;
    cpu.IX = 0xFFFF;
    cpu.IY = 0xFFFF;
    cpu.PC = 0;
    cpu.IFF = 0;    // both IFF1 and IFF2 cleared
    cpu.IM = 1; // only support interrupt mode 1
    cpu.MI_delayed = false;
}

const byte* last_opcode = NULL;
int prevPC = 0xFFFF;
// output: fetches, decodes, executes one opcode and returns cycle count
int run_cpu()
{
    // stop on breakpoint
    if (cpu.PC == breakpoint_addr)
        is_stopped = true;

    prevPC = cpu.PC;

    last_opcode = get_mem_read(cpu.PC);

    if (last_opcode == NULL)
    {
        printf("Attempted to run disabled memory at PC: %04X\n", cpu.PC);
        cpu.PC = 0;
        return 0;
    }

    cpu.PC++;
    cpu.R++;
    opcode_bytes=1;
    // decode and run instruction
    return decode(*last_opcode);
}
