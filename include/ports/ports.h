#ifndef MASTERSYSTEMEMULATOR_PORTS_H
#define MASTERSYSTEMEMULATOR_PORTS_H

#include "types.h"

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
    byte memory_enables;    // 7:expansion slot, 6:cartridge, 5:card, 4:ram, 3:internal rom, 2: joysticks
    byte io_control;
    byte psg;
    byte v_counter;
    byte h_counter;
    byte vdp_data;
    byte vdp_status;
    byte vdp_command;
};

void init_ports();

byte read_port(byte port);
void write_port(byte port, byte value);

void set_vdp_status_bit(byte pos);
void write_v_counter(byte value);
void write_h_counter(byte value);

struct ports* get_ports();

#endif //MASTERSYSTEMEMULATOR_PORTS_H
