#include"../../include/cpu/decoders.h"
#include "../../include/cpu/tables.h"
#include "../../include/cpu/cpu.h"
#pragma ide diagnostic ignored "misc-no-recursion"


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
            return x0_decode(&split);
        case 1:
            return x1_decode(&split);
        case 2:
            return x2_decode(&split);
        case 3:
            return x3_decode(&split);
        default:
            break;
    }
    return 0;
}

// x = 0
byte x0_decode(decoded_opcode_t* decoded)
{
    switch (decoded->z)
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
byte x0_z0_decode(decoded_opcode_t* decoded)
{
    // for y = 4 to 7, Jump relative instructions if condition met
    if (decoded->y >= 4 && decoded->y <= 7) return x0_z0_y4to7_decode(decoded);
    switch (decoded->y)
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

byte x0_z0_y4to7_decode(decoded_opcode_t* decoded)
{
    // Jump relative if condition met (JR CC[y - 4], d)
    const byte* _d = get_mem_read(cpu.PC);
    cpu.PC++;
    return JR_CC(decoded->y - 4, _d);
}

byte x0_z0_y2_decode()
{
    // Decrement B and Jump if not zero (DJNZ d)
    const byte* _d = get_mem_read(cpu.PC);
    cpu.PC++;
    return DJNZ(_d);
}

byte x0_z0_y3_decode()
{
    // Jump relative (JR d)
    const byte* _d = get_mem_read(cpu.PC);
    cpu.PC++;
    return JR(_d);
}


// x = 0, z = 1
byte x0_z1_decode(decoded_opcode_t* decoded)
{
    if (decoded->q == 0) return x0_z1_q0_decode(decoded); // LD rp[p], nn
    return x0_z1_q1_decode(decoded); // q = 1, ADD HL, rp[p]

}

byte x0_z1_q0_decode(decoded_opcode_t* decoded)
{
    // Load immediate 16-bit value into register pair rp[p]
    word* dst = table_rp[decoded->p];
    const word* src = get_mem_read_w(cpu.PC);
    cpu.PC += 2;
    return LD_W(dst, src);
}

byte x0_z1_q1_decode(decoded_opcode_t* decoded)
{
    // Add register pair rp[p] to HL
    word* dst  = table_rp[2]; // HL, also could be IX or IY if remapped
    const word* src = table_rp[decoded->p];
    return ADD_W(dst, src);
}


// x = 0, z = 2
byte x0_z2_decode(decoded_opcode_t* decoded)
{
    if (decoded->p % 2 == 0) return x0_z2_p_even_decode(decoded); // p even, reading/writing word
    return x0_z2_p_odd_decode(decoded); // p odd, reading/writing byte
}

byte x0_z2_p_even_decode(decoded_opcode_t* decoded)
{
    // Load/store word between HL and memory address at nn
    const word nn = *get_mem_read_w(cpu.PC);
    const word* src = decoded->q ? get_mem_read_w(nn) : table_rp[2]; // HL, also could be IX or IY if remapped
    word* dst = decoded->q ? table_rp[2] : get_mem_write_w(nn); // HL, also could be IX or IY if remapped
    cpu.PC += 2;
    return LD_W(dst, src);
}

byte x0_z2_p_odd_decode(decoded_opcode_t* decoded)
{
    const byte *src;
    byte *dst;
    if (decoded->p < 3) // for p = 0 or 1, reading/writing between A and memory at rp[p] (BC or DE)
    {
        src = decoded->q ? get_mem_read(*table_rp[decoded->p]) : &cpu.A;
        dst = decoded->q ? &cpu.A : get_mem_write(*table_rp[decoded->p]);
    }
    else // for p = 3, reading/writing between A and memory at nn
    {
        const word nn = *get_mem_read_w(cpu.PC);
        src = decoded->q ? get_mem_read(nn) : &cpu.A;
        dst = decoded->q ? &cpu.A : get_mem_write(nn);
        cpu.PC += 2;
    }
    return LD_B(dst, src);
}


// x = 0, z = 3
byte x0_z3_decode(decoded_opcode_t* decoded)
{
    // Increment/decrement register pair rp2[p] (according to q)
    word* rp = table_rp2[decoded->p];
    return decoded->q ? DEC_W(rp) : INC_W(rp);
}

// x = 0, z = 4
byte x0_z4_decode(decoded_opcode_t* decoded)
{
    // Increment register r[y]
    byte* r = (byte*) TABLE_R(decoded->y);
    return INC_B(r);
}

// x = 0, z = 5
byte x0_z5_decode(decoded_opcode_t* decoded)
{
    // Decrement register r[y]
    byte* r = (byte*) TABLE_R(decoded->y);
    return DEC_B(r);
}

// x = 0, z = 6
byte x0_z6_decode(decoded_opcode_t* decoded)
{
    // Load immediate 8-bit value into register r[y]
    byte* r = (byte*) TABLE_R(decoded->y);
    const byte* n = get_mem_read(cpu.PC);
    cpu.PC++;
    return LD_B(r, n);
}

// x = 0, z = 7
byte x0_z7_decode(decoded_opcode_t* decoded)
{
    // Assorted operations on Accumulator/Flags
    switch (decoded->y)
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
byte x1_decode(decoded_opcode_t* decoded)
{
    if (decoded->z == 6 && decoded->y == 6) return HALT();
    return LD_B((byte*) TABLE_R(decoded->y), TABLE_R(decoded->z)); // lD r[y], r[z]
}


// x = 2
byte x2_decode(decoded_opcode_t* decoded)
{
    // ALU operations between A and r[z]
    return table_alu[decoded->y]((byte*) TABLE_R(decoded->z));
}

// x = 3
byte x3_decode(decoded_opcode_t* decoded)
{
    switch (decoded->z)
    {
        case 0: RET_CC(decoded->y);
        case 1: return x3_z1_decode(decoded);
        case 2: return x3_z2_decode(decoded);
        case 3: return x3_z3_decode(decoded);
        case 4: return x3_z4_decode(decoded);
        case 5: return x3_z5_decode(decoded);
        case 6: return x3_z6_decode(decoded);
        case 7: return RST((const byte) (decoded->y * 8));
        default:
            break;
    }
    return 0;
}

// x = 3, z = 1
byte x3_z1_decode(decoded_opcode_t* decoded)
{
    if (decoded->q == 0) return POP(table_rp2[decoded->p]); // q = 0, POP rp2[p]
    return x3_z1_q1_decode(decoded);
}

byte x3_z1_q1_decode(decoded_opcode_t* decoded)
{
    switch (decoded->p)
    {
        // q = 1, p = 0 to 3
        case 0: return RET();
        case 1: return EXX();
        case 2: return JP(table_rp[2]); // HL, also could be IX or IY if remapped
        case 3: return LD_W(&cpu.SP, table_rp[2]); // HL, also could be IX or IY if remapped
        default:
            break;
    }
    return 0;
}

// x = 3, z = 2
byte x3_z2_decode(decoded_opcode_t* decoded)
{
    // Jump to address nn if condition met (JP CC[y], nn)
    const word* addr = get_mem_read_w(cpu.PC);
    cpu.PC += 2;
    return JP_CC(decoded->y, addr);
}

// x = 3, z = 3
byte x3_z3_decode(decoded_opcode_t* decoded)
{
    switch (decoded->y)
    {
        case 0: return x3_z3_y0_decode(); // Jump to address at nn
        case 1: return CB_prefix(); // CB Prefixed
        case 2: return x3_z3_y2_decode(); // out (n), A
        case 3: return x3_z3_y3_decode(); // in A, (n)
        case 4: return EX_W(get_mem_write_w(cpu.SP), table_rp[2]); // exchange contents of (SP) and HL (also could be IX or IY if remapped)
        case 5: return EX_W(&cpu.DE, table_rp[2]); // exchange contents of DE and HL (also could be IX or IY if remapped)
        case 6: return DI(); // disable interrupts
        case 7: return EI(); // enable interrupts
        default:
            break;
    }
    return 0;
}
byte x3_z3_y0_decode()
{
    // Jump to address nn (JP nn)
    const word* nn = get_mem_read_w(cpu.PC);
    cpu.PC += 2;
    return JP(nn);
}

byte x3_z3_y2_decode()
{
    // Output contents of A to port n (OUT (n), A)
    const byte* n = get_mem_read(cpu.PC);
    cpu.PC++;

    return OUT(get_mem_read(*n), &cpu.A);
}

byte x3_z3_y3_decode()
{
    // Input contents from port n to A (IN A, (n))
    const byte* n = get_mem_read(cpu.PC);
    cpu.PC++;
    return IN(&cpu.A, get_mem_read(*n));
}


// x = 3, z = 4
byte x3_z4_decode(decoded_opcode_t* decoded)
{
    // Call function at address nn if condition met (CALL CC[y], nn)
    const word* nn = get_mem_read_w(cpu.PC);
    cpu.PC += 2;
    return CALL_CC(decoded->y, nn);
}

// x = 3, z = 5
byte x3_z5_decode(decoded_opcode_t* decoded)
{
    if (decoded->q == 0) return PUSH(table_rp2[decoded->p]); // q = 0, PUSH rp2[p] to the stack
    return x3_z5_q1_decode(decoded);
}
byte x3_z5_q1_decode(decoded_opcode_t* decoded)
{
    switch (decoded->p)
    {
        // p = 0, call nn
        case 0:
        {
            const word* nn = get_mem_read_w(cpu.PC);
            cpu.PC += 2;
            return CALL(nn);
        }
        case 1: return _D_prefix(true);
        case 2: return ED_prefix();
        case 3: return _D_prefix(false);
        default:
            break;
    }
    return 0;
}

// x = 3, z = 6
byte x3_z6_decode(decoded_opcode_t* decoded)
{
    // ALU operations between A and immediate 8-bit value n
    byte* n = (byte*) get_mem_read(cpu.PC);
    cpu.PC++;
    return table_alu[decoded->y](n);
}


// prefixed opcodes
byte CB_prefix()
{
    // Handle CB prefixed opcodes
    decoded_opcode_t CB_decoded = split_opcode(*get_mem_read(cpu.PC));
    cpu.PC++;
    // Get the register or memory location to operate on (depending on table_state)
    byte* reg = table_state == DEFAULT ? (byte*) TABLE_R(CB_decoded.z) : table_r_indirect();
    byte* copy_reg_res = (byte*) TABLE_R(CB_decoded.z);
    switch (CB_decoded.x)
    {
        // ROT operations or BIT/RES/SET operations (if table_state set to either IX_D or IY_D, use LD versions)
        case 0: return CB_decoded.z == 6 ? table_rot[CB_decoded.y]((byte*) reg) : ld_table_rot[CB_decoded.y](reg, copy_reg_res);
        case 1: return BIT(CB_decoded.y, reg);
        case 2: return CB_decoded.z == 6 ? RES(CB_decoded.y, reg) : RES_LD(CB_decoded.y, reg, copy_reg_res);
        case 3: return CB_decoded.z == 6 ? SET(CB_decoded.y, reg) : SET_LD(CB_decoded.y, reg, copy_reg_res);
        default:
            break;
    }
    return 0;
}


byte ED_prefix()
{
    // decode next byte
    decoded_opcode_t ED_decoded = split_opcode(*get_mem_read(cpu.PC));
    cpu.PC++;
    if (ED_decoded.x  == 0 || ED_decoded.x == 3) return 1; // undefined opcodes

    // x = 1
    if (ED_decoded.x == 1)
    {
        switch (ED_decoded.z)
        {
            case 0: return ED_z0(&ED_decoded);
            case 1: return ED_z1(&ED_decoded);
            case 2: return ED_z2(&ED_decoded);
            case 3: return ED_z3(&ED_decoded);
            case 4: return NEG(&cpu.A);
            case 5: return ED_z5(&ED_decoded);
            case 6: return IM(ED_decoded.y); // WARNING: Interrupt modes only uses 1, y = 2 or 6
            case 7: return ED_z7(&ED_decoded);
            default:
                break;
        }
    }

    // x = 2
    return table_bli[ED_decoded.y - 4][ED_decoded.z]();
}

byte ED_z0(decoded_opcode_t* ED_decoded)
{
    if (ED_decoded->y != 6) return IN(get_mem_read(cpu.BC), TABLE_R(ED_decoded->y));
    return IN_FLAGS(get_mem_read(cpu.BC));
}


byte ED_z1(decoded_opcode_t* ED_decoded)
{
    if (ED_decoded->y != 6) return OUT(get_mem_read(cpu.BC), TABLE_R(ED_decoded->y));
    return OUT(get_mem_read(cpu.BC), 0);
}

byte ED_z2(decoded_opcode_t* ED_decoded)
{
    if (ED_decoded->q == 0) return SBC(table_rp[2], table_rp[ED_decoded->p]); // HL, also could be IX or IY if remapped
                 // HL, also could be IX or IY if remapped
    return ADC(table_rp[2], table_rp[ED_decoded->p]);
}

byte ED_z3(decoded_opcode_t* ED_decoded)
{
    word* dst = ED_decoded->q == 0 ? get_mem_write_w(cpu.PC) : table_rp[ED_decoded->p];
    const word* src = ED_decoded->q == 0 ? table_rp[ED_decoded->p] : get_mem_read_w(cpu.PC);
    cpu.PC += 2;
    return LD_W(dst, src);
}

byte ED_z5(decoded_opcode_t* ED_decoded)
{
    if (ED_decoded->y != 1) return RETN();
    else return RETI();
}


byte ED_z7(decoded_opcode_t* ED_decoded)
{
    switch (ED_decoded->y)
    {
        case 0: return LD_B(&cpu.I, &cpu.A);
        case 1: return LD_B(&cpu.R, &cpu.A);
        case 2: return LD_B(&cpu.A, &cpu.I);
        case 3: return LD_B(&cpu.A, &cpu.R);
        case 4: return RRD();
        case 5: return RLD();
        case 6: return NOP();
        case 7: return NOP();

    }
    return 0;
}


bool uses_mem_hl(byte opcode)
{
    // Return true if the opcode uses (HL) memory access
    decoded_opcode_t decoded = split_opcode(opcode);
    return opcode != 0x76 &&
            (((decoded.x == 1 || decoded.x == 2) && decoded.z == 6) ||
            (decoded.x == 1 && decoded.y == 6) ||
            (opcode >= 0x34 && opcode <= 0x36));
}

byte _D_prefix(bool is_ix)
{
    byte opcode = *get_mem_read(cpu.PC);
    cpu.PC++;
    byte cycles;
    // Handle DD, ED or FD prefixed opcodes (NONI)
    if (opcode == 0xDD || opcode == 0xED || opcode == 0xFD) return NONI();
    // if the opcode uses (HL), or is CB, read the displacement byte
    if (uses_mem_hl(opcode) || opcode == 0xCB)
    {
        d = *get_mem_read(cpu.PC);
        cpu.PC++;
        // change the table state to IX_D or IY_D
        table_state = is_ix ? IX_D : IY_D;
        // decode the opcode
        cycles = decode(opcode);
        table_state = DEFAULT;
    }
    else
    {
        // remap HL to IX or IY
        remap_tables_hl(is_ix);
        cycles = decode(opcode); // decode the opcode
        restore_tables(); // restore HL mapping
    }
    return cycles;
}
