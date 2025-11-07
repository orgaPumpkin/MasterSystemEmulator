#include <stdio.h>
#include "../../include/cpu/decoders.h"
#include "../../include/cpu/tables.h"
#include "../../include/cpu/cpu.h"

decoded_opcode_t decode_opcode(byte opcode)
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
    decoded_opcode_t decoded = decode_opcode(opcode);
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
        printf("JR %d, d\n", table_cc_get(decoded.y - 4));
    }
    else
    {
        switch (decoded.y)
        {
            case 0:
                printf("NOP\n");
                break;
            case 1:

                printf("EX AF, AF'\n");
                break;

            case 2:
                printf("DJNZ d\n");
                break;

            case 3:
                printf("JR d\n");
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

        cpu.PC += 2;
        LD_W(dst, 0);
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
        // TODO: Replace NULL with get_mem_w(cpu.PC)
        word* src = decoded.q ? NULL : &cpu.HL;
        word* dst = decoded.q ? &cpu.HL : NULL;
        LD_W(dst, src);
        cpu.PC += 2;
    }
    else
    {
        byte *src, *dst;
        if (decoded.p < 3)
        {
            // TODO: get_mem_w(table_rp[decoded.p])
            src = decoded.q ? &cpu.A : table_r[decoded.p];
            dst = decoded.q ? table_r[decoded.p] : &cpu.A;
        }
        else
        {
            // TODO: Replace NULL with get_mem_w(cpu.PC)
            src = decoded.q ? &cpu.A : NULL;
            dst = decoded.q ? NULL : &cpu.A;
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
    byte* const n = NULL;
    LD_B(r, n);

    cpu.PC += 1;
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
