#ifndef MASTERSYSTEMEMULATOR_INTERRUPTS_H
#define MASTERSYSTEMEMULATOR_INTERRUPTS_H

#include "types.h"

byte handle_nmi();
byte handle_mi();
int handle_interrupts(bool MI_interrupt, const byte* opcode, int prevPC);

#endif //MASTERSYSTEMEMULATOR_INTERRUPTS_H