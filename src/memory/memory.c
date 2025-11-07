#pragma clang diagnostic push
#pragma ide diagnostic ignored "readability-const-return-type"
#pragma ide diagnostic ignored "misc-no-recursion"
#include "../../include/memory/memory.h"
#include "../../include/ports/ports.h"

#include <stdio.h>

#define CART_MASK (1 << 6)
#define CARD_MASK (1 << 5)
#define BIOS_MASK (1 << 3)
#define RAM_MASK (1 << 4)

struct memory mem;

byte* const get_mem(word addr)
{
    byte* result = mem.rom;  // TODO: return last byte of opcode that read memory
    const byte mem_enables = get_ports()->memory_enables;

    if (addr < 0x2000) {
        if (!(mem_enables & CART_MASK)) {  // cartridge ROM (has precedence over internal)
            result = mem.cartridge + addr;
        } else if (!(mem_enables & CARD_MASK)) {    // card ROM
            result = mem.card + addr;
        } else if (!(mem_enables & BIOS_MASK)) {     // internal ROM
            result = mem.rom + addr;
        } else if (addr < 0x400){
            result = mem.ram + addr;    // make sure first 1k is always available
        }

    } else if (addr < 0x8000) {
        if (!(mem_enables & CART_MASK)) {  // cartridge ROM
            result = mem.cartridge + addr;
        } else if (!(mem_enables & CARD_MASK)) {    // card ROM
            result = mem.card + addr;
        }

    } else if (addr < 0xC000) {
        if (!(mem_enables & CART_MASK)) {  // cartridge ROM
            result = mem.banks[*get_mem(0xFFFF)-2] + (addr - 0x8000);
        }

    } else {
        if (!(mem_enables & RAM_MASK)) {  // RAM
            if (addr > 0xE000) addr -= 0x2000; // mirror last 8K
            result = mem.ram + (addr - 0xC000);
        }
    }

    return result;
}

word* const get_mem_w(word addr)
{
    if (addr == 0x7FFF || addr == 0xBFFF)
        printf("Warning: unaligned word read at address 0x%04X\n", addr);
    return (word*)get_mem(addr);
}

void init_mem(const char* rom_path, const char* card_path, const char* cart_path)
{
    if (rom_path != NULL) {
        FILE* rom_file = fopen(rom_path, "rb");
        if (rom_file == NULL ||
            fread(mem.rom, 1, 0x2000, rom_file) != 0x2000)
        {
            printf("Warning: could not read BIOS file\n");
        }
        fclose(rom_file);
    } else {
        printf("Warning: missing BIOS file\n");
    }

    if (card_path != NULL) {
        FILE* card_file = fopen(card_path, "rb");
        if (card_file != NULL) {
            fread(mem.card, 1, 0x8000, card_file);
            fclose(card_file);
        }
    }

    if (cart_path != NULL) {
        FILE* cart_file = fopen(cart_path, "rb");
        if (cart_file != NULL) {
            fread(mem.cartridge, 1, 0x8000, cart_file);

            // initialize banks
            fread(mem.banks, 1, 0x4000*6, cart_file);
            fclose(cart_file);
        }
    }

}


#pragma clang diagnostic pop