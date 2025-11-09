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


byte x_0_decode(byte opcode)
{
    decoded_opcode_t decoded = split_opcode(opcode);
    cpu.PC += 1;
    switch (decoded.z)
    {
        case 0:
            return z_0_decode(decoded);
        case 1:
            return z_1_decode(decoded);
        case 2:
            return z_2_decode(decoded);
        case 3:
            return z_3_decode(decoded);
        case 4:
            return z_4_decode(decoded);
        case 5:
            return z_5_decode(decoded);
        case 6:
            return z_6_decode(decoded);
        case 7:
            return z_7_decode(decoded);
        default:
            break;
    }
    return 0;
}

byte z_0_decode(decoded_opcode_t decoded)
{
    if (decoded.y >= 4 && decoded.y <= 7)
    {
        byte* d = get_mem(cpu.PC);
        bool cc = table_cc_get(decoded.y - 4);
        cpu.PC += 1;
        JR_CC(cc, d);
    }
    else
    {
        switch (decoded.y)
        {
            case 0:
                NOP();
                break;
            case 1:
            {
                word *ex_1 = &cpu.AF;
                word *ex_2 = &cpu._AF;
                EX_W(ex_1, ex_2);
            }
                break;

            case 2:
            {
                byte *d = get_mem(cpu.PC);
                cpu.PC += 1;
                DJNZ(d);
            }
                break;

            case 3:
            {
                byte *d = get_mem(cpu.PC);
                cpu.PC += 1;
                JR(d);
            }
                break;

            default:
                break;
        }
    }
    return 0;
}

byte z_1_decode(decoded_opcode_t decoded)
{
    word *src, *dst;
    if (decoded.q == 0)
    {
        dst = table_rp[decoded.p];
        src = get_mem_w(cpu.PC);
        cpu.PC += 2;
        LD_W(dst, src);
    }
    else
    {
        dst = &cpu.HL;
        src = table_rp[decoded.p];
        ADD_W(dst, src);
    }
    return 0;
}

byte z_2_decode(decoded_opcode_t decoded)
{
    if (decoded.p % 2 == 0)
    {
        word* src = decoded.q ? get_mem_w(cpu.PC) : &cpu.HL;
        word* dst = decoded.q ? &cpu.HL : get_mem_w(cpu.PC);
        cpu.PC += 2;
        LD_W(dst, src);
    }
    else
    {
        byte *src, *dst;
        if (decoded.p < 3)
        {
            src = decoded.q ? &cpu.A : get_mem(*table_rp[decoded.p]);
            dst = decoded.q ? get_mem(*table_rp[decoded.p]) : &cpu.A;
        }
        else
        {
            src = decoded.q ? &cpu.A : get_mem(cpu.PC);
            dst = decoded.q ? get_mem(cpu.PC) : &cpu.A;
            cpu.PC += 2;
        }
        LD_B(dst, src);
    }
    return 0;
}

byte z_3_decode(decoded_opcode_t decoded)
{
    word* rp = table_rp2[decoded.p];
    return decoded.q ? INC_W(rp) : DEC_W(rp);
}

byte z_4_decode(decoded_opcode_t decoded)
{
    byte* r = table_r[decoded.y];
    INC_B(r);
    return 0;
}

byte z_5_decode(decoded_opcode_t decoded)
{
    byte* r = table_r[decoded.y];
    DEC_B(r);
    return 0;
}

byte z_6_decode(decoded_opcode_t decoded)
{
    byte* r = table_r[decoded.y];
    byte* const n = get_mem(cpu.PC);
    cpu.PC += 1;
    LD_B(r, n);
    return 0;
}

byte z_7_decode(decoded_opcode_t decoded)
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
