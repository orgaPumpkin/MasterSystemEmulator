#ifndef MASTERSYSTEMEMULATOR_MEMORY_H
#define MASTERSYSTEMEMULATOR_MEMORY_H

#include "../../include/types.h"

struct memory {
    byte rom[0x2000];       // 8K OS ROM
    byte ram[0x2000];       // 8K RAM
    byte card[0x8000];      // 32K card
    byte cartridge[0x8000]; // 32K cartridge
    byte banks[6][0x4000];  // 6 banks of 16K ROM from cartridge
    byte bank_select;
    bool changedDFFF;
}__attribute__((packed));

const byte* const get_mem_read(word addr);
const word* const get_mem_read_w(word addr);
byte* const get_mem_write(word addr);
word* const get_mem_write_w(word addr);

void init_mem(const char* rom_path, const char* card_path, const char* cart_path);

#endif //MASTERSYSTEMEMULATOR_MEMORY_H