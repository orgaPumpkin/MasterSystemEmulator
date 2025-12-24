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

#define BANK_SELECT_LOW 0xDFFF
#define BANK_SELECT_HIGH 0xFFFF


struct memory mem;

byte* const get_mem(word addr)
{
    // memory enables are inverted (0-enabled, 1-disabled)
    const byte mem_enables = get_ports()->memory_enables;

    if (addr < PAGE_0_END) {
        if (!(mem_enables & CART_MASK)) {  // cartridge ROM (has precedence over internal)
            return mem.cartridge + addr;
        } else if (!(mem_enables & CARD_MASK)) {    // card ROM
            return mem.card + addr;
        } else if (addr <= PAGE_SIZE/2 && (!(mem_enables & BIOS_MASK) || addr < 0x400)) {    // internal ROM (first 1k is always enabled)
            return mem.rom + addr;
        }

    } else if (addr < PAGE_1_END) {
        if (!(mem_enables & CART_MASK)) {  // cartridge ROM
            return mem.cartridge + addr;
        } else if (!(mem_enables & CARD_MASK)) {    // card ROM
            return mem.card + addr;
        }

    } else if (addr < PAGE_2_END) {
        if (!(mem_enables & CART_MASK)) {  // cartridge ROM
            return mem.banks[mem.bank_select-2] + (addr - PAGE_1_END);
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

const byte* const get_mem_read(word addr)
{
    // if the ram copy didn't change, return the register. else, return the copy.
    if ((addr == BANK_SELECT_HIGH || addr == BANK_SELECT_LOW) && !mem.ram_copy_changed) {
        return &mem.bank_select;
    }
    return get_mem(addr);
}

const word* const get_mem_read_w(word addr)
{
    if (addr == 0x7FFF || addr == 0xBFFF)
        printf("Warning: unaligned word read at address 0x%04X\n", addr);
    return (word* const)get_mem_read(addr);
}

byte* const get_mem_write(word addr)
{
    if (addr < PAGE_2_END) {
        // printf("Warning: write to ROM at address 0x%04X. PC: 0x%04X\n", addr, cpu.PC);
        // fflush(stdout);
        return (byte*)&mem.trash;   // writing to ROM does nothing
    }

    // high updates the register
    if (addr == BANK_SELECT_HIGH) {
        mem.ram_copy_changed = false;
        return &mem.bank_select;
    }
    // low doesn't update the register
    if (addr == BANK_SELECT_LOW) mem.ram_copy_changed = true;

    return get_mem(addr);
}


word* const get_mem_write_w(word addr)
{
    return (word* const)get_mem_write(addr);
}


void init_mem(const char* rom_path, const char* card_path, const char* cart_path)
{
    mem.bank_select = 2;
    if (rom_path != NULL) {
        FILE* rom_file = fopen(rom_path, "rb");
        if (rom_file == NULL ||
            fread(mem.rom, 1, PAGE_SIZE/2, rom_file) != PAGE_SIZE/2)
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
            fread(mem.card, 1, PAGE_SIZE*2, card_file);
            fclose(card_file);
        } else {
            printf("Warning: invalid card file\n");
        }
    }
    if (cart_path != NULL) {
        FILE* cart_file = fopen(cart_path, "rb");
        if (cart_file != NULL) {
            fread(mem.cartridge, 1, PAGE_SIZE*2, cart_file);

            // initialize banks
            fread(mem.banks, 1, BANK_COUNT*PAGE_SIZE, cart_file);
            fclose(cart_file);
        } else {
            printf("Warning: invalid cartridge file\n");
        }
    }
}


#pragma clang diagnostic pop