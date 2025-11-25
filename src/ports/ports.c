#include "../../include/ports/ports.h"
#include "../../include/vdp/vdp_commands.h"
#include "../../include/cpu/cpu.h"
#include "../../include/memory/memory.h"
#include <stdio.h>


struct ports ports;

byte get_io_a()
{
    return 0x00; // TODO: get and parse input from keyboard
}
byte get_io_b()
{
    return 0x00; // TODO: get and parse input from keyboard
}

byte read_port(byte port)
{
    byte res = *get_mem_read(cpu.PC - 1);

    if (ports.memory_enables & (1 << 7))    // io disabled
        return res;

    if (port <= 0x3F) {
        // memory enables and io control are write only
        printf("Warning: read to write only port 0x%02X\n", port);
        if (port % 2 == 0) {
            res = ports.memory_enables;
        } else {
            res = ports.io_control;
        }
    } else if (port <= 0x7F) {
        if (port % 2 == 0) {
            res = ports.v_counter;
        } else {
            res = ports.h_counter;
        }
    } else if (port <= 0xBF) {
        if (port % 2 == 0) {
            res = ports.vdp_data;
        } else {
            res = ports.vdp_status;
            ports.vdp_status = 0; // vdp status is cleared after read
        }
    } else {
        // input ports
        if (port % 2 == 0) {
            res = get_io_a();
        } else {
            res = get_io_b();
        }
    }

    return res;
}

void write_port(byte port, byte value)
{
    if (ports.memory_enables & (1 << 7))    // io disabled
        return;

    if (port <= 0x3F) {
        if (port % 2 == 0) {
            ports.memory_enables = value;
        } else {
            ports.io_control = value;
        }
    } else if (port <= 0x7F) {
        ports.psg = value;
    } else if (port <= 0xBF) {
        if (port % 2 == 0) {
            ports.vdp_data = value;
        } else {
            ports.vdp_command = value;
            send_vdp_command(value);    // notify vdp of command
        }
    } else {
        // io is read only
        printf("Warning: write to read only port 0x%02X\n", port);
    }
}

// ports that only the vdp can write to, and are read only to the cpu

// set bit at pos to 1, the port is cleared automatically after read
void set_vdp_status_bit(byte pos){ ports.vdp_status = ports.vdp_status | 1 << pos; }
void write_v_counter(byte value){ ports.v_counter = value; }
void write_h_counter(byte value){ ports.h_counter = value; }

// Function for debugging/internal purposes only!
struct ports* get_ports()
{
    return &ports;
}




