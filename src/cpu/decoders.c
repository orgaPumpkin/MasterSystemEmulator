#include"../../include/cpu/decoders.h"
#include "../../include/cpu/tables.h"
#include "../../include/cpu/cpu.h"
#include "../../include/memory/memory.h"

decoded_opcode_t split_opcode(byte opcode)
{
    decoded_opcode_t decoded;
    decoded.x = (opcode >> 6) & 0x03;
    decoded.y = (opcode >> 3) & 0x07;
    decoded.z = opcode & 0x07;
    decoded.p = (decoded.y >> 1) & 0x03;
    decoded.q = decoded.y & 0x01;
    return decoded;
}

byte decode(byte opcode)
{
    decoded_opcode_t split = split_opcode(opcode);
    switch (split.x)
    {
        case 0:
            return x0_decode(split);
        case 1:
            return x1_decode(split);
        case 2:
            return x2_decode(split);
        case 3:
            return x3_decode(split);
        default:
            break;
    }
    return 0;
}

// x = 0
byte x0_decode(decoded_opcode_t decoded)
{
    cpu.PC += 1;
    switch (decoded.z)
    {
        case 0:
            return x0_z0_decode(decoded);
        case 1:
            return x0_z1_decode(decoded);
        case 2:
            return x0_z2_decode(decoded);
        case 3:
            return x0_z3_decode(decoded);
        case 4:
            return x0_z4_decode(decoded);
        case 5:
            return x0_z5_decode(decoded);
        case 6:
            return x0_z6_decode(decoded);
        case 7:
            return x0_z7_decode(decoded);
        default:
            break;
    }
    return 0;
}

byte x0_z0_decode(decoded_opcode_t decoded)
{
    if (decoded.y >= 4 && decoded.y <= 7)
    {
        return x0_z0_y4to7_decode(decoded);
    }

    switch (decoded.y)
    {
        case 0:
            return NOP();
        case 1:
            return EX_W(&cpu.AF, &cpu._AF);
        case 2:
            return x0_z0_y2_decode(decoded);
        case 3:
            return x0_z0_y3_decode(decoded);
        default:
            return 0;
    }
}

byte x0_z0_y4to7_decode(decoded_opcode_t decoded)
{
    const byte* d = get_mem_read(cpu.PC);
    bool cc = table_cc_get(decoded.y - 4);
    cpu.PC += 1;
    return JR_CC(cc, d);
}

byte x0_z0_y2_decode(decoded_opcode_t decoded)
{
    const byte* d = get_mem_read(cpu.PC);
    cpu.PC += 1;
    return DJNZ(d);
}

byte x0_z0_y3_decode(decoded_opcode_t decoded)
{
    const byte* d = get_mem_read(cpu.PC);
    cpu.PC += 1;
    return JR(d);
}

byte x0_z1_decode(decoded_opcode_t decoded)
{
    if (decoded.q == 0)
    {
        return x0_z1_q0_decode(decoded);
    }

    // q = 1
    return x0_z1_q1_decode(decoded);

}

byte x0_z1_q0_decode(decoded_opcode_t decoded)
{
    word* dst = table_rp[decoded.p];
    const word* src = get_mem_read_w(cpu.PC);
    cpu.PC += 2;
    return LD_W(dst, src);
}

byte x0_z1_q1_decode(decoded_opcode_t decoded)
{
    word* dst  = &cpu.HL;
    const word* src = table_rp[decoded.p];
    return ADD_W(dst, src);
}

byte x0_z2_decode(decoded_opcode_t decoded)
{
    if (decoded.p % 2 == 0)
    {
        return x0_z2_p_even_decode(decoded);
    }

    return x0_z2_p_odd_decode(decoded);
}

byte x0_z2_p_even_decode(decoded_opcode_t decoded)
{
    const word nn = *get_mem_read_w(cpu.PC);
    const word* src = decoded.q ? get_mem_read_w(nn) : &cpu.HL;
    word* dst = decoded.q ? &cpu.HL : get_mem_write_w(nn);
    cpu.PC += 2;
    return LD_W(dst, src);
}

byte x0_z2_p_odd_decode(decoded_opcode_t decoded)
{
    const byte *src;
    byte *dst;
    if (decoded.p < 3)
    {
        src = decoded.q ? &cpu.A : get_mem_read(*table_rp[decoded.p]);
        dst = decoded.q ? get_mem_write(*table_rp[decoded.p]) : &cpu.A;
    }
    else
    {
        const word nn = *get_mem_read_w(cpu.PC);
        src = decoded.q ? &cpu.A : get_mem_read(nn);
        dst = decoded.q ? get_mem_write(nn) : &cpu.A;
        cpu.PC += 2;
    }
    return LD_B(dst, src);
}

byte x0_z3_decode(decoded_opcode_t decoded)
{
    word* rp = table_rp2[decoded.p];
    return decoded.q ? INC_W(rp) : DEC_W(rp);
}

byte x0_z4_decode(decoded_opcode_t decoded)
{
    byte* r = table_r[decoded.y];
    return INC_B(r);
}

byte x0_z5_decode(decoded_opcode_t decoded)
{
    byte* r = table_r[decoded.y];
    return DEC_B(r);
}

byte x0_z6_decode(decoded_opcode_t decoded)
{
    byte* r = table_r[decoded.y];
    const byte* n = get_mem_read(cpu.PC);
    cpu.PC += 1;
    return LD_B(r, n);
}

byte x0_z7_decode(decoded_opcode_t decoded)
{
    switch (decoded.y)
    {
        case 0:
            RLCA();
            break;
        case 1:
            RRCA();
            break;
        case 2:
            RLA();
            break;
        case 3:
            RRA();
            break;
        case 4:
            DAA();
            break;
        case 5:
            CPL();
            break;
        case 6:
            SCF();
            break;
        case 7:
            CCF();
            break;
        default:
            break;
    }
    return 0;
}

// x = 1
byte x1_decode(decoded_opcode_t decoded)
{
    if (decoded.z == 6 && decoded.y == 6)
    {
        return HALT();
    }

    return x1_ld_decode(decoded);
}

byte x1_ld_decode(decoded_opcode_t decoded)
{
    // lD r[y], r[z]
    return LD_B(table_r[decoded.y], table_r[decoded.z]);
}

// x = 2
byte x2_decode(decoded_opcode_t decoded)
{
    return table_alu[decoded.y](table_r[decoded.z]);
}

// x = 3
byte x3_decode(decoded_opcode_t decoded)
{
    // to be implemented
    return 0;
}
