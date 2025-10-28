#include "../../include/ports/ports.h"

#include "../../include/vdp/vdp_commands.h"
#include <stdio.h>

// 3E: Memory Enables
// 3F: Joystick port control
// 7E: Gun Spot (vertical)
// 7F: Gun Spot (horizontal)
// BE: VDP Data port
// BF: VDP Command(write)/Status port(read)
// DC: Joystick port
// DD: Joystick port

struct ports
{
    byte memory_enables;
    byte io_control;
    byte psg;
    byte v_counter;
    byte h_counter;
    byte vdp_data;
    byte vdp_status;
    byte vdp_command;
};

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
    byte res = 0xFF;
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
    if (port <= 0x3F) {
        if (port % 2 == 0) {
            ports.memory_enables = value;
        } else {
            ports.io_control = value;
        }
    } else if (port <= 0x7F) {
        // counters are read only
        printf("Warning: write to read only port 0x%02X\n", port);
        if (port % 2 == 0) {
            ports.v_counter = value;
        } else {
            ports.h_counter = value; // Unused
        }
    } else if (port <= 0xBF) {
        if (port % 2 == 0) {
            ports.vdp_data = value;
        } else {
            ports.vdp_command = value;
            send_vdp_command(value);
        }
    } else {
        // io is read only
        printf("Warning: write to read only port 0x%02X\n", port);
    }
}

void write_vdp_status(byte value)
{
    ports.vdp_status = value;
}

// Function for debugging purposes only!
struct ports* get_ports()
{
    return &ports;
}




