#include "cpu/interrupts.h"
#include "cpu/cpu.h"
#include "cpu/helpers.h"

byte handle_nmi()
{
    stack_push_w(cpu.PC);
    cpu.PC = 0x0066;
    return 11;
}

byte handle_mi()
{
    stack_push_w(cpu.PC);
    cpu.PC = 0x0038;
    return 13;  // MI takes 2 additional cycles
}
