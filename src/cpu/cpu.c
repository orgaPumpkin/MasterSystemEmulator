#include "../../include/cpu/cpu.h"
cpu_t cpu;

void set_flag(byte mask){cpu.F |= mask;}
void clear_flag(byte mask) {cpu.F &= ~mask;}
byte check_flag(byte mask) {return (cpu.F & mask) != 0;}
void update_flag(byte flag_mask, bool condition)
{
    if (condition) cpu.F |= flag_mask;
    else cpu.F &= ~flag_mask;
}