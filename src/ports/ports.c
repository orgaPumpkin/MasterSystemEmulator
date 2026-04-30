#include "ports/ports.h"
#include <stdio.h>

#include "vdp/vdp_commands.h"
#include "cpu/cpu.h"
#include "gui/keyboard.h"
#include "psg/psg.h"
#include "vdp/vdp.h"


ports_t ports;

// output: initializes default values for the ports
void init_ports()
{
    ports.vdp_status = 0x1F;
}

// input: port address byte
// output: the byte value read from the selected port
byte read_port(byte port)
{
    // default return value
    byte res = *get_mem_read(cpu.PC - 1);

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
            // v_counter gets adjusted by 0x39 when it exceeds 0xF2
            ports.v_counter = (vdp.v_counter > 0xF2 ? vdp.v_counter - 0x39 : vdp.v_counter) & 0x00FF;
            res = ports.v_counter;
        } else {
            ports.h_counter = vdp.h_counter;
            res = ports.h_counter;
        }
    } else if (port <= 0xBF) {
        if (port % 2 == 0) {
            get_vdp_data(&ports.vdp_data);
            res = ports.vdp_data;
        } else {
            res = ports.vdp_status;
            ports.vdp_status = 0x1F; // vdp status is cleared after read
            vdp.received_first_byte = false;
        }
    } else if (!(ports.memory_enables & (1 << 2))) {   // if io is enabled
        // input ports
        if (port % 2 == 0) {
            res = get_io_a();
        } else {
            res = get_io_b();
        }
    }

    return res;
}

// input: port address byte and value byte to write
// output: writes the value to the selected port
void write_port(byte port, byte value)
{
    if (port <= 0x3F) {
        if (port % 2 == 0) {
            ports.memory_enables = value;
        } else {
            ports.io_control = value;
        }
    } else if (port <= 0x7F) {
        ports.psg = value;
        send_psg_command(value);    // notify psg of command
    } else if (port <= 0xBF) {
        if (port % 2 == 0) {
            ports.vdp_data = value;
            send_vdp_data(value);    // notify vdp of data
        } else {
            ports.vdp_command = value;
            send_vdp_command(value);    // notify vdp of command
        }
    } else {
        // io is read only
        // printf("Warning: write to read only port 0x%02X\n", port);
    }
}

// ports that only the vdp can write to, and are read only to the cpu

// input: status bit index to set
// output: sets the bit at the index, the port is cleared automatically after read
void set_vdp_status_bit(byte pos){ ports.vdp_status = ports.vdp_status | 1 << pos; }

// Function for debugging/internal purposes only!
// output: returns a pointer to the ports structure
ports_t* get_ports()
{
    return &ports;
}




