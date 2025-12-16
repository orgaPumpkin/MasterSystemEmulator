#include "cpu/cpu.h"
cpu_t cpu;

void init_cpu()
{
    cpu.IFF = 0;    // both IFF1 and IFF2 cleared
    cpu.IM = 1; // only support interrupt mode 1
    cpu.MI_delayed = false;
}

void set_flag(byte mask){cpu.F |= mask;}
void clear_flag(byte mask) {cpu.F &= ~mask;}
byte check_flag(byte mask) {return (cpu.F & mask) != 0;}
void update_flag(byte flag_mask, bool condition)
{
    if (condition) cpu.F |= flag_mask;
    else cpu.F &= ~flag_mask;
}