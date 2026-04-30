#include"cpu/decoders.h"
#include "cpu/tables.h"
#include "cpu/cpu.h"
#pragma ide diagnostic ignored "misc-no-recursion"

byte x0_decode(decoded_opcode_t* decoded);

byte x0_z0_decode(decoded_opcode_t* decoded);
byte x0_z0_y4to7_decode(decoded_opcode_t* decoded);
byte x0_z0_y2_decode();
byte x0_z0_y3_decode();

byte x0_z1_decode(decoded_opcode_t* decoded);
byte x0_z1_q0_decode(decoded_opcode_t* decoded);
byte x0_z1_q1_decode(decoded_opcode_t* decoded);

byte x0_z2_decode(decoded_opcode_t* decoded);
byte x0_z2_p_even_decode(decoded_opcode_t* decoded);
byte x0_z2_p_odd_decode(decoded_opcode_t* decoded);

byte x0_z3_decode(decoded_opcode_t* decoded);
byte x0_z4_decode(decoded_opcode_t* decoded);
byte x0_z5_decode(decoded_opcode_t* decoded);
byte x0_z6_decode(decoded_opcode_t* decoded);
byte x0_z7_decode(decoded_opcode_t* decoded);

byte x1_decode(decoded_opcode_t* decoded);

byte x2_decode(decoded_opcode_t* decoded);

byte x3_decode(decoded_opcode_t* decoded);

byte x3_z1_decode(decoded_opcode_t* decoded);
byte x3_z1_q1_decode(decoded_opcode_t* decoded);

byte x3_z2_decode(decoded_opcode_t* decoded);

byte x3_z3_decode(decoded_opcode_t* decoded);
byte x3_z3_y0_decode();
byte x3_z3_y2_decode();
byte x3_z3_y3_decode();

byte x3_z4_decode(decoded_opcode_t* decoded);

byte x3_z5_decode(decoded_opcode_t* decoded);
byte x3_z5_q1_decode(decoded_opcode_t* decoded);

byte x3_z6_decode(decoded_opcode_t* decoded);


byte CB_prefix();
byte _D_prefix(bool is_ix); // NOLINT(*-reserved-identifier)
byte ED_prefix();
byte ED_z0(decoded_opcode_t* ED_decoded);
byte ED_z1(decoded_opcode_t* ED_decoded);
byte ED_z2(decoded_opcode_t* ED_decoded);
byte ED_z3(decoded_opcode_t* ED_decoded);
byte ED_z5(decoded_opcode_t* ED_decoded);
byte ED_z7(decoded_opcode_t* ED_decoded);

int opcode_bytes = 0;

// input: raw opcode byte
// output: returns opcode fields split into x/y/z/p/q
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

// input: opcode byte to execute
// output: dispatches decoded instruction and returns cycle count
byte decode(byte opcode)
{
    decoded_opcode_t split = split_opcode(opcode);
    // clear MI_delayed flag after the instruction following an EI
    cpu.MI_delayed = false;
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
        case 0: return NOP();
        case 1:
            return EX_RP_RP(&cpu.AF, &cpu._AF);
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
    const byte _d = *get_mem_read(cpu.PC);
    cpu.PC++;
    return JR_CC(decoded->y - 4, _d);
}

byte x0_z0_y2_decode()
{
    // Decrement B and Jump if not zero (DJNZ d)
    const byte _d = *get_mem_read(cpu.PC);
    cpu.PC++;
    return DJNZ(_d);
}

byte x0_z0_y3_decode()
{
    // Jump relative (JR d)
    const byte _d = *get_mem_read(cpu.PC);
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
    const word src = *get_mem_read_w(cpu.PC);
    cpu.PC += 2;
    return LD_RP_NN(dst, src);
}

byte x0_z1_q1_decode(decoded_opcode_t* decoded)
{
    // Add register pair rp[p] to HL
    word* dst  = table_rp[2]; // HL, also could be IX or IY if remapped
    word* src = table_rp[decoded->p];
    return ADD_RP_RP(dst, src);
}


// x = 0, z = 2
byte x0_z2_decode(decoded_opcode_t* decoded)
{
    if (decoded->p == 2) return x0_z2_p_even_decode(decoded); // p even, reading/writing word
    return x0_z2_p_odd_decode(decoded); // p odd, reading/writing byte
}

byte x0_z2_p_even_decode(decoded_opcode_t* decoded)
{
    // Load/store word between HL and memory address at nn
    word nn = *get_mem_read_w(cpu.PC);
    word* rp = table_rp[2]; // HL, also could be IX/IY if remmaped
    cpu.PC += 2;
    return decoded->q == 0 ? LD_MEM_NN_RP(nn, rp) : LD_RP_MEM_NN(rp, nn);
}

byte x0_z2_p_odd_decode(decoded_opcode_t* decoded)
{
    if (decoded->p < 3) // for p = 0 or 1, reading/writing between A and memory at rp[p] (BC or DE)
    {
        word* rp = table_rp[decoded->p];
        byte* A = &cpu.A;
        return decoded->q == 0 ? LD_MEM_RP_R(rp, A) : LD_R_MEM_RP(A, rp);
    }
    // for p = 3, reading/writing between A and memory at nn
    word nn = *get_mem_read_w(cpu.PC);
    cpu.PC += 2;
    byte* r = &cpu.A;
    return decoded->q == 0 ? LD_MEM_NN_R(nn, r) : LD_R_MEM_NN(r, nn);
}


// x = 0, z = 3
byte x0_z3_decode(decoded_opcode_t* decoded)
{
    // Increment/decrement register pair rp[p] (according to q)
    word* rp = table_rp[decoded->p];
    return decoded->q ? DEC_RP(rp) : INC_RP(rp);
}

// x = 0, z = 4
byte x0_z4_decode(decoded_opcode_t* decoded)
{
    // Increment register r[y]
    byte* r = (byte*) TABLE_R_WRITE(decoded->y);
    return INC_R(r);
}

// x = 0, z = 5
byte x0_z5_decode(decoded_opcode_t* decoded)
{
    // Decrement register r[y]
    byte* r = (byte*) TABLE_R_WRITE(decoded->y);
    return DEC_R(r);
}

// x = 0, z = 6
byte x0_z6_decode(decoded_opcode_t* decoded)
{
    // Load immediate 8-bit value into register r[y]
    byte* r = (byte*) TABLE_R_WRITE(decoded->y);
    byte n = *get_mem_read(cpu.PC);
    cpu.PC++;
    return LD_R_N(r, n);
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
    return LD_R_R((byte*) TABLE_R_WRITE(decoded->y), TABLE_R_READ(decoded->z)); // lD r[y], r[z]
}


// x = 2
byte x2_decode(decoded_opcode_t* decoded)
{
    // ALU operations between A and r[z]
    return table_alu_r[decoded->y]((byte*) TABLE_R_READ(decoded->z));
}

// x = 3
byte x3_decode(decoded_opcode_t* decoded)
{
    switch (decoded->z)
    {
        case 0: return RET_CC(decoded->y);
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
    if (decoded->q == 0) return POP_RP(table_rp2[decoded->p]); // q = 0, POP rp2[p]
    return x3_z1_q1_decode(decoded);
}

byte x3_z1_q1_decode(decoded_opcode_t* decoded)
{
    switch (decoded->p)
    {
        // q = 1, p = 0 to 3
        case 0: return RET();
        case 1: return EXX();
        case 2: return JP_RP(table_rp[2]); // HL, also could be IX or IY if remapped
        case 3: return LD_RP_RP(&cpu.SP, table_rp[2]); // HL, also could be IX or IY if remapped
        default:
            break;
    }
    return 0;
}

// x = 3, z = 2
byte x3_z2_decode(decoded_opcode_t* decoded)
{
    // Jump to address nn if condition met (JP CC[y], nn)
    word nn = *get_mem_read_w(cpu.PC);
    cpu.PC += 2;
    return JP_CC(decoded->y, nn);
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
        case 4: return EX_MEM_RP_RP(&cpu.SP, table_rp[2]); // exchange contents of (SP) and HL (also could be IX or IY if remapped)
        case 5: return EX_RP_RP(&cpu.DE, table_rp[2]); // exchange contents of DE and HL (also could be IX or IY if remapped)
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
    word nn = *get_mem_read_w(cpu.PC);
    cpu.PC += 2;
    return JP_NN(nn);
}

byte x3_z3_y2_decode()
{
    // Output contents of A to port n (OUT (n), A)
    const byte* n = get_mem_read(cpu.PC);
    cpu.PC++;

    return OUT_N_R(n, &cpu.A);
}

byte x3_z3_y3_decode()
{
    // Input contents from port n to A (IN A, (n))
    const byte* n = get_mem_read(cpu.PC);
    cpu.PC++;
    return IN_R_N(&cpu.A, n);
}


// x = 3, z = 4
byte x3_z4_decode(decoded_opcode_t* decoded)
{
    // Call function at address nn if condition met (CALL CC[y], nn)
    word nn = *get_mem_read_w(cpu.PC);
    cpu.PC += 2;
    return CALL_CC(decoded->y, nn);
}

// x = 3, z = 5
byte x3_z5_decode(decoded_opcode_t* decoded)
{
    if (decoded->q == 0) return PUSH_RP(table_rp2[decoded->p]); // q = 0, PUSH rp2[p] to the stack
    return x3_z5_q1_decode(decoded);
}
byte x3_z5_q1_decode(decoded_opcode_t* decoded)
{
    switch (decoded->p)
    {
        // p = 0, call nn
        case 0:
        {
            word nn = *get_mem_read_w(cpu.PC);
            cpu.PC += 2;
            return CALL_NN(nn);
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
    return table_alu_n[decoded->y](n);
}


// prefixed opcodes
byte CB_prefix()
{
    // Handle CB prefixed opcodes
    decoded_opcode_t CB_decoded = split_opcode(*get_mem_read(cpu.PC));
    cpu.PC++;
    opcode_bytes++;
    if (table_state == DEFAULT) cpu.R++;    // R is incremented up to 2 times each instruction
    // Get the register or memory location to operate on (depending on table_state)
    byte* reg = table_state == DEFAULT ? (byte*) TABLE_R_READ(CB_decoded.z) : table_r_indirect_read();
    byte* copy_reg_res = (byte*) TABLE_R_WRITE(CB_decoded.z);

    switch (CB_decoded.x)
    {
        // ROT operations or BIT/RES/SET operations (if table_state set to either IX_D or IY_D, use LD versions)
        case 0:
            return table_state == DEFAULT || CB_decoded.z == 6 ? table_rot[CB_decoded.y]((byte*) reg) : ld_table_rot[CB_decoded.y](reg, copy_reg_res);
        case 1:
            return BIT(CB_decoded.y, reg);
        case 2:
            return table_state == DEFAULT || CB_decoded.z == 6 ? RES(CB_decoded.y, reg) : RES_LD(CB_decoded.y, reg, copy_reg_res);
        case 3:
            return table_state == DEFAULT || CB_decoded.z == 6 ? SET(CB_decoded.y, reg) : SET_LD(CB_decoded.y, reg, copy_reg_res);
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
    cpu.R++;
    opcode_bytes++;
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
            case 4: return NEG_R(&cpu.A);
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
    if (ED_decoded->y != 6) return IN_R_R(TABLE_R_WRITE(ED_decoded->y), (const byte*) &cpu.BC);
    return IN_FLAGS((byte*)&cpu.BC);
}


byte ED_z1(decoded_opcode_t* ED_decoded)
{
    if (ED_decoded->y != 6) return OUT_R_R((byte*)&cpu.BC, TABLE_R_READ(ED_decoded->y));
    return OUT_R_0((byte*)&cpu.BC);
}

byte ED_z2(decoded_opcode_t* ED_decoded)
{
    if (ED_decoded->q == 0) return SBC_RP(table_rp[2], table_rp[ED_decoded->p]); // HL, also could be IX or IY if remapped
                 // HL, also could be IX or IY if remapped
    return ADC_RP(table_rp[2], table_rp[ED_decoded->p]);
}

byte ED_z3(decoded_opcode_t* ED_decoded)
{
    word nn = *get_mem_read_w(cpu.PC);
    word* rp = table_rp[ED_decoded->p];
    cpu.PC += 2;
    return ED_decoded->q == 0 ? LD_MEM_NN_RP(nn, rp) : LD_RP_MEM_NN(rp, nn);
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
        case 0: return LD_R_R(&cpu.I, &cpu.A);
        case 1: return LD_R_R(&cpu.R, &cpu.A);
        case 2: return LD_R_Special(&cpu.A, &cpu.I);
        case 3: return LD_R_Special(&cpu.A, &cpu.R);
        case 4: return RRD();
        case 5: return RLD();
        case 6: return NOP();
        case 7: return NOP();

    }
    return 0;
}


// input: opcode byte
// output: returns whether the opcode uses (HL) memory access
bool uses_mem_hl(byte opcode)
{
    // Return true if the opcode uses (HL) memory access
    decoded_opcode_t decoded = split_opcode(opcode);
    return opcode != 0x76 &&
            (((decoded.x == 1 || decoded.x == 2) && decoded.z == 6) ||
            (decoded.x == 1 && decoded.y == 6) ||
            (opcode >= 0x34 && opcode <= 0x36));
}

// input: true for DD (IX) prefix, false for FD (IY) prefix
// output: decodes and executes IX/IY prefixed opcode variant
byte _D_prefix(bool is_ix)
{
    byte opcode = *get_mem_read(cpu.PC);
    cpu.PC++;
    cpu.R++;
    opcode_bytes++;
    byte cycles;
    // Handle DD, ED or FD prefixed opcodes (NONI)
    if (opcode == 0xDD || opcode == 0xED || opcode == 0xFD) return NONI();
    // if the opcode uses (HL), or is CB, read the displacement byte
    if (uses_mem_hl(opcode) || opcode == 0xCB)
    {
        // read the displacement byte
        d = (int8_t)*get_mem_read(cpu.PC);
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
