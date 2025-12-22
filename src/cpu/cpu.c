#include "cpu/cpu.h"
cpu_t cpu;

void init_cpu()
{
    cpu.F = 0x40;
    cpu.SP = 0xDFF0;
    cpu.IX = 0xFFFF;
    cpu.IY = 0xFFFF;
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

void update_pos_flags(byte src)
{
    // set bits 5 and 3 according to src
    cpu.F = (cpu.F & ~0x28) | (src & 0x28);
}