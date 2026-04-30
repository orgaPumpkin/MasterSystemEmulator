#pragma clang diagnostic push
#pragma ide diagnostic ignored "readability-const-return-type"
#pragma ide diagnostic ignored "misc-no-recursion"
#include "memory/memory.h"
#include "ports/ports.h"
#include "cpu/cpu.h"
#include <stdio.h>

#define CART_MASK (1 << 6)
#define CARD_MASK (1 << 5)
#define BIOS_MASK (1 << 3)
#define RAM_MASK (1 << 4)

#define PAGE_0_END 0x4000
#define PAGE_1_END 0x8000
#define PAGE_2_END 0xC000
#define PAGE_3_END 0x10000

#define BANK_SELECT 0x1FFF

memory_t mem;

// input: memory address word
// output: the mapped byte pointer for that address
byte* const get_mem(word addr)
{
    // memory enables are active low (0-enabled, 1-disabled)
    const byte mem_enables = get_ports()->memory_enables;

    byte* bank = mem.ram + BANK_SELECT-2;

    if (addr < PAGE_0_END) {
        if (!(mem_enables & CART_MASK)) {  // cartridge ROM (has precedence over internal)
            return mem.banks[*bank > BANK_COUNT ? 0 : *bank] + (addr - 0);
        } else if (!(mem_enables & CARD_MASK)) {    // card ROM
            return mem.card + addr;
        } else if (addr <= PAGE_SIZE/2 && (!(mem_enables & BIOS_MASK) || addr < 0x400)) {    // internal ROM (first 1k is always enabled)
            return mem.rom + addr;
        }

    } else if (addr < PAGE_1_END) {
        bank++;
        if (!(mem_enables & CART_MASK)) {  // cartridge ROM
            return mem.banks[*bank > BANK_COUNT || *bank < 1 ? 1 : *bank] + (addr - PAGE_0_END);
        } else if (!(mem_enables & CARD_MASK)) {    // card ROM
            return mem.card + addr;
        }

    } else if (addr < PAGE_2_END) {
        bank+=2;
        if (!(mem_enables & CART_MASK)) {  // cartridge ROM
            return mem.banks[*bank > BANK_COUNT || *bank < 2 ? 2 : *bank] + (addr - PAGE_1_END);
        }

    } else {
        if (!(mem_enables & RAM_MASK)) {  // RAM
            if (addr >= PAGE_3_END - PAGE_SIZE/2) addr -= PAGE_SIZE/2; // mirror last 8K of RAM
            return mem.ram + (addr - PAGE_2_END);
        }
    }

    // if the memory location is not enabled, return last byte of opcode, unless that's the byte that's read
    if (addr == cpu.PC - 1) {
        return NULL;
    }
    return get_mem(cpu.PC - 1);
}

// input: memory address word
// output: a byte pointer for the mapped address
const byte* const get_mem_read(word addr)
{
    return get_mem(addr);
}

// input: memory address word
// output: a word pointer for the mapped address
const word* const get_mem_read_w(word addr)
{
    if (addr == 0x7FFF || addr == 0xBFFF)
        printf("Warning: unaligned word read at address 0x%04X\n", addr);
    return (word* const)get_mem_read(addr);
}

// input: memory address word
// output: a byte pointer for the mapped address only if it's writable
byte* const get_mem_write(word addr)
{
    if (addr < PAGE_2_END) {
        return (byte*)&mem.trash;   // writing to ROM does nothing
    }
    
    return get_mem(addr);
}


// input: 16-bit memory address
// output: a word pointer for the mapped address only if it's writable
word* const get_mem_write_w(word addr)
{
    return (word* const)get_mem_write(addr);
}


// input: optional BIOS, card, and cartridge file paths
// output: initializes memory banks and loads ROM data
void init_mem(const char* rom_path, const char* card_path, const char* cart_path)
{
    // initialize bank selects
    mem.ram[BANK_SELECT-2] = 0;
    mem.ram[BANK_SELECT-1] = 1;
    mem.ram[BANK_SELECT] = 2;

    // initialize internal rom
    if (rom_path != NULL) {
        FILE* rom_file = fopen(rom_path, "rb");
        if (rom_file == NULL ||
            fread(mem.rom, 1, PAGE_SIZE/2, rom_file) != PAGE_SIZE/2)
        {
            printf("Warning: could not read BIOS file\n");
        }
        fclose(rom_file);
    }

    if (card_path != NULL) {
        FILE* card_file = fopen(card_path, "rb");
        if (card_file != NULL) {
            fread(mem.card, 1, PAGE_SIZE*2, card_file);
            fclose(card_file);
        } else {
            printf("Warning: invalid card file\n");
        }
    }
    if (cart_path != NULL) {
        FILE* cart_file = fopen(cart_path, "rb");
        if (cart_file != NULL) {

            // initialize banks
            fread(mem.banks, 1, BANK_COUNT*PAGE_SIZE, cart_file);
            fclose(cart_file);
        } else {
            printf("Warning: invalid cartridge file\n");
        }
    }
}


#pragma clang diagnostic pop