#ifndef MASTERSYSTEMEMULATOR_MEMORY_H
#define MASTERSYSTEMEMULATOR_MEMORY_H

#include "types.h"

#define PAGE_SIZE 0x4000
#define BANK_COUNT 32

struct memory {
    byte rom[PAGE_SIZE/2];      // 8K OS ROM
    byte card[PAGE_SIZE*2];     // 32K card
    byte cartridge[PAGE_SIZE*2];// 32K cartridge
    byte banks[BANK_COUNT][PAGE_SIZE];   // 6 banks of 16K ROM from cartridge
    byte ram[PAGE_SIZE/2];      // 8K RAM
    byte bank_select;           // banks select register, starts from 2 up to 8 (when select = 2 - the bank is bank 0)
    bool ram_copy_changed;      // is the copy of the banks select that's in ram different from the banks select register
    word trash;                 // to return when reading from unmapped memory
}__attribute__((packed));

const byte* const get_mem_read(word addr);
const word* const get_mem_read_w(word addr);
byte* const get_mem_write(word addr);
word* const get_mem_write_w(word addr);
extern struct memory mem;

void init_mem(const char* rom_path, const char* card_path, const char* cart_path);

#endif //MASTERSYSTEMEMULATOR_MEMORY_H