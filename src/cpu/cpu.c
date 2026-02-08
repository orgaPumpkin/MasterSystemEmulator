#include "cpu/cpu.h"

#include <stdlib.h>

#include "cpu/decoders.h"
#include "gui/gui.h"
cpu_t cpu;

void init_cpu()
{
    cpu.F = 0x40;
    cpu.SP = 0xDFF0;
    cpu.I = 0x00;
    cpu.IX = 0xFFFF;
    cpu.IY = 0xFFFF;
    cpu.PC = 0;
    cpu.IFF = 0;    // both IFF1 and IFF2 cleared
    cpu.IM = 1; // only support interrupt mode 1
    cpu.MI_delayed = false;
}

const byte* last_opcode = NULL;
int run_cpu()
{
    if (cpu.PC == breakpoint_addr)
        is_stopped = true;

    prevPC = cpu.PC;

    last_opcode = get_mem_read(cpu.PC);

    if (last_opcode == NULL)
    {
        printf("Attempted to run disabled memory at PC: %04X\n", cpu.PC);
        cleanup_gui();
        exit(EXIT_FAILURE);
    }

    cpu.PC++;
    cpu.R++;
    return decode(*last_opcode);
}
