#ifndef MASTERSYSTEMEMULATOR_MEMORY_H
#define MASTERSYSTEMEMULATOR_MEMORY_H

#include "types.h"

#define PAGE_SIZE 0x4000
#define BANK_COUNT 256

typedef struct {
    byte rom[PAGE_SIZE/2];      // 8K OS ROM
    byte card[PAGE_SIZE*2];     // 32K card
    byte banks[BANK_COUNT][PAGE_SIZE];   // 32 banks of 16K ROM from cartridge
    byte ram[PAGE_SIZE/2];      // 8K RAM
    word trash;                 // to return when reading from unmapped memory
} memory_t;

const byte* const get_mem_read(word addr);
const word* const get_mem_read_w(word addr);
byte* const get_mem_write(word addr);
word* const get_mem_write_w(word addr);

void init_mem(const char* rom_path, const char* card_path, const char* cart_path);

#endif //MASTERSYSTEMEMULATOR_MEMORY_H