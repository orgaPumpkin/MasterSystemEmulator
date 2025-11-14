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

// x = 0, z = 0
byte x0_z0_decode(decoded_opcode_t decoded)
{
    // for y = 4 to 7, Jump relative instructions if condition met
    if (decoded.y >= 4 && decoded.y <= 7) return x0_z0_y4to7_decode(decoded);
    switch (decoded.y)
    {
        case 0:
            return NOP();
        case 1:
            return EX_W(&cpu.AF, &cpu._AF);
        case 2:
            return x0_z0_y2_decode(); // Decrement B and Jump if not zero (DJNZ d)
        case 3:
            return x0_z0_y3_decode(); // Jump relative (JR d)
        default:
            return 0;
    }
}

byte x0_z0_y4to7_decode(decoded_opcode_t decoded)
{
    // Jump relative if condition met (JR CC[y - 4], d)
    const byte* d = get_mem_read(cpu.PC);
    bool cc = table_cc_get(decoded.y - 4);
    cpu.PC += 1;
    return JR_CC(cc, d);
}

byte x0_z0_y2_decode()
{
    // Decrement B and Jump if not zero (DJNZ d)
    const byte* d = get_mem_read(cpu.PC);
    cpu.PC += 1;
    return DJNZ(d);
}

byte x0_z0_y3_decode()
{
    // Jump relative (JR d)
    const byte* d = get_mem_read(cpu.PC);
    cpu.PC += 1;
    return JR(d);
}


// x = 0, z = 1
byte x0_z1_decode(decoded_opcode_t decoded)
{
    if (decoded.q == 0) return x0_z1_q0_decode(decoded); // LD rp[p], nn
    return x0_z1_q1_decode(decoded); // q = 1, ADD HL, rp[p]

}

byte x0_z1_q0_decode(decoded_opcode_t decoded)
{
    // Load immediate 16-bit value into register pair rp[p]
    word* dst = table_rp[decoded.p];
    const word* src = get_mem_read_w(cpu.PC);
    cpu.PC += 2;
    return LD_W(dst, src);
}

byte x0_z1_q1_decode(decoded_opcode_t decoded)
{
    // Add register pair rp[p] to HL
    word* dst  = &cpu.HL;
    const word* src = table_rp[decoded.p];
    return ADD_W(dst, src);
}


// x = 0, z = 2
byte x0_z2_decode(decoded_opcode_t decoded)
{
    if (decoded.p % 2 == 0) return x0_z2_p_even_decode(decoded); // p even, reading/writing word
    return x0_z2_p_odd_decode(decoded); // p odd, reading/writing byte
}

byte x0_z2_p_even_decode(decoded_opcode_t decoded)
{
    // Load/store word between HL and memory address at nn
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
    if (decoded.p < 3) // for p = 0 or 1, reading/writing between A and memory at rp[p] (BC or DE)
    {
        src = decoded.q ? &cpu.A : get_mem_read(*table_rp[decoded.p]);
        dst = decoded.q ? get_mem_write(*table_rp[decoded.p]) : &cpu.A;
    }
    else // for p = 3, reading/writing between A and memory at nn
    {
        const word nn = *get_mem_read_w(cpu.PC);
        src = decoded.q ? &cpu.A : get_mem_read(nn);
        dst = decoded.q ? get_mem_write(nn) : &cpu.A;
        cpu.PC += 2;
    }
    return LD_B(dst, src);
}


// x = 0, z = 3
byte x0_z3_decode(decoded_opcode_t decoded)
{
    // Increment/decrement register pair rp2[p] (according to q)
    word* rp = table_rp2[decoded.p];
    return decoded.q ? INC_W(rp) : DEC_W(rp);
}

// x = 0, z = 4
byte x0_z4_decode(decoded_opcode_t decoded)
{
    // Increment register r[y]
    byte* r = TABLE_R(decoded.y);
    return INC_B(r);
}

// x = 0, z = 5
byte x0_z5_decode(decoded_opcode_t decoded)
{
    // Decrement register r[y]
    byte* r = TABLE_R(decoded.y);
    return DEC_B(r);
}

// x = 0, z = 6
byte x0_z6_decode(decoded_opcode_t decoded)
{
    // Load immediate 8-bit value into register r[y]
    byte* r = TABLE_R(decoded.y);
    const byte* n = get_mem_read(cpu.PC);
    cpu.PC += 1;
    return LD_B(r, n);
}

// x = 0, z = 7
byte x0_z7_decode(decoded_opcode_t decoded)
{
    // Assorted operations on Accumulator/Flags
    switch (decoded.y)
    {
        case 0: return RLCA();
        case 1: return RRCA();
        case 2: return RLA();
        case 3: return RRA();
        case 4: return DAA();
        case 5: return CPL();
        case 6: return SCF();
        case 7: return CCF();
        default:
            break;
    }
    return 0;
}

// x = 1
byte x1_decode(decoded_opcode_t decoded)
{
    if (decoded.z == 6 && decoded.y == 6) return HALT();
    return LD_B(TABLE_R(decoded.y), TABLE_R(decoded.z)); // lD r[y], r[z]
}


// x = 2
byte x2_decode(decoded_opcode_t decoded)
{
    // ALU operations between A and r[z]
    return table_alu[decoded.y](TABLE_R(decoded.z));
}

// x = 3
byte x3_decode(decoded_opcode_t decoded)
{
    switch (decoded.z)
    {
        case 0: RET_CC(table_cc_get(decoded.y));
        case 1: return x3_z1_decode(decoded);
        case 2: return x3_z2_decode(decoded);
        case 3: return x3_z3_decode(decoded);
        case 4: return x3_z4_decode(decoded);
        case 5: return x3_z5_decode(decoded);
        case 6: return x3_z6_decode(decoded);
        case 7: return RST((const byte) (decoded.y * 8));
        default:
            break;
    }
    return 0;
}

// x = 3, z = 1
byte x3_z1_decode(decoded_opcode_t decoded)
{
    if (decoded.q == 0) return POP(table_rp2[decoded.p]); // q = 0, POP rp2[p]
    return x3_z1_q1_decode(decoded);
}

byte x3_z1_q1_decode(decoded_opcode_t decoded)
{
    switch (decoded.p)
    {
        // q = 1, p = 0 to 3
        case 0: return RET();
        case 1: return EXX();
        case 2: return JP(&cpu.HL);
        case 3: return LD_W(&cpu.SP, &cpu.HL);
        default:
            break;
    }
    return 0;
}

// x = 3, z = 2
byte x3_z2_decode(decoded_opcode_t decoded)
{
    // Jump to address nn if condition met (JP CC[y], nn)
    bool cc = table_cc_get(decoded.y);
    const word* addr = get_mem_read_w(cpu.PC);
    cpu.PC += 2;
    return JP_CC(cc, addr);
}

// x = 3, z = 3
byte x3_z3_decode(decoded_opcode_t decoded)
{
    switch (decoded.y)
    {
        case 0: return x3_z3_y0_decode(decoded); // Jump to address at nn
        case 1: return CB_prefix(); // CB Prefixed
        case 2: return x3_z3_y2_decode(decoded); // out (n), A
        case 3: return x3_z3_y3_decode(decoded); // in A, (n)
        case 4: return EX_W(get_mem_write_w(cpu.SP), &cpu.HL); // exchange contents of (SP) and HL
        case 5: return EX_W(&cpu.DE, &cpu.HL); // exchange contents of DE and HL
        case 6: DI(); // disable interrupts
        case 7: EI(); // enable interrupts
        default:
            break;
    }
    return 0;
}
byte x3_z3_y0_decode(decoded_opcode_t decoded)
{
    // Jump to address nn (JP nn)
    const word* nn = get_mem_read_w(cpu.PC);
    cpu.PC += 2;
    return JP(nn);
}

byte x3_z3_y2_decode(decoded_opcode_t decoded)
{
    // Output contents of A to port n (OUT (n), A)
    const byte* n = get_mem_read(cpu.PC);
    cpu.PC += 1;

    return OUT(get_mem_read(*n), &cpu.A);
}

byte x3_z3_y3_decode(decoded_opcode_t decoded)
{
    // Input contents from port n to A (IN A, (n))
    const byte* n = get_mem_read(cpu.PC);
    cpu.PC += 1;
    return IN(&cpu.A, get_mem_read(*n));
}


// x = 3, z = 4
byte x3_z4_decode(decoded_opcode_t decoded)
{
    // Call function at address nn if condition met (CALL CC[y], nn)
    bool cc = table_cc_get(decoded.y);
    const word* nn = get_mem_read_w(cpu.PC);
    cpu.PC += 2;
    return CALL_CC(cc, nn);
}

// x = 3, z = 5
byte x3_z5_decode(decoded_opcode_t decoded)
{
    if (decoded.q == 0) return PUSH(table_rp2[decoded.p]); // q = 0, PUSH rp2[p] to the stack
    return x3_z5_q1_decode(decoded);
}
byte x3_z5_q1_decode(decoded_opcode_t decoded)
{
    switch (decoded.p)
    {
        // p = 0, call nn
        case 0:
        {
            const word* nn = get_mem_read_w(cpu.PC);
            cpu.PC += 2;
            return CALL(nn);
        }
        // TODO: implement prefixed opcodes
        case 1: return DD_prefix();
        case 2: return ED_prefix();
        case 3: return FD_prefix();
        default:
            break;
    }
    return 0;
}

// x = 3, z = 6
byte x3_z6_decode(decoded_opcode_t decoded)
{
    // ALU operations between A and immediate 8-bit value n
    byte* n = (byte*) get_mem_read(cpu.PC);
    cpu.PC += 1;
    return table_alu[decoded.y](n);
}


// prefixed opcodes
byte CB_prefix()
{
    // Handle CB prefixed opcodes
    cpu.PC++;
    decoded_opcode_t CB_decoded = split_opcode(*get_mem_read(cpu.PC));
    cpu.PC++;
    switch (CB_decoded.x)
    {
        // ROT operations or BIT/RES/SET operations
        case 0: return table_rot[CB_decoded.y](TABLE_R(CB_decoded.z));
        case 1: return BIT(CB_decoded.y, TABLE_R(CB_decoded.z));
        case 2: return RES(CB_decoded.y, TABLE_R(CB_decoded.z));
        case 3: return SET(CB_decoded.y, TABLE_R(CB_decoded.z));
        default:
            break;
    }
    return 0;
}


byte ED_prefix()
{
    cpu.PC++;
    decoded_opcode_t  ED_decoded = split_opcode(*get_mem_read(cpu.PC));
    if (ED_decoded.x  == 0 || ED_decoded.x == 3) return 1; // undefined opcodes
    // x = 1
    if (ED_decoded.x == 1)
    {

    }

    // x = 2
    return 0;
}

byte DD_prefix()
{
    cpu.PC++;
    return 0;
}

byte FD_prefix()
{
    cpu.PC++;
    return 0;
}
