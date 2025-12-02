#include "../../include/vdp/vdp.h"
vdp_t vdp;

void init_vdp() {
    // Initialize VDP registers to power-on values
    vdp.registers[0] = 0x36;
    vdp.registers[1] = 0xA0;
    vdp.registers[2] = 0xFF;
    vdp.registers[3] = 0xFF;
    vdp.registers[4] = 0xFF;
    vdp.registers[5] = 0xFF;
    vdp.registers[6] = 0xFB;
    vdp.registers[7] = 0x00;
    vdp.registers[8] = 0x00;
    vdp.registers[9] = 0x00;
    vdp.registers[10] = 0xFF;
}