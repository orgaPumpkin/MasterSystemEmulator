#include "cpu/tables.h"
#include "cpu/cpu.h"


byte* table_r[8];
word* table_rp[4];
word* table_rp2[4];
byte table_cc_mask[8];
alu_handler table_alu_r[8];
alu_handler table_alu_n[8];
rot_handler table_rot[8];
ld_rot_handler ld_table_rot[8];
bli_handler table_bli[4][4];
table_state_t table_state = DEFAULT;
int8_t d = 0;

// output: initializes register pointers and opcode lookup tables
void init_tables()
{
    // 8-bit registers (entry 6 is for memory at address HL)
    table_r[0] = &cpu.B;
    table_r[1] = &cpu.C;
    table_r[2] = &cpu.D;
    table_r[3] = &cpu.E;
    table_r[4] = &cpu.H;
    table_r[5] = &cpu.L;
    table_r[6] = NULL;  // Entry 6 is reserved for (HL) memory access
    table_r[7] = &cpu.A;


    // Paired registers containing SP
    table_rp[0] = &cpu.BC;
    table_rp[1] = &cpu.DE;
    table_rp[2] = &cpu.HL;
    table_rp[3] = &cpu.SP;

    // Paired registers containing AF
    table_rp2[0] = &cpu.BC;
    table_rp2[1] = &cpu.DE;
    table_rp2[2] = &cpu.HL;
    table_rp2[3] = &cpu.AF;


    table_cc_mask[0] = 1 << 6;  // Not Zero flag
    table_cc_mask[1] = 1 << 6;  // Zero flag
    table_cc_mask[2] = 1 << 0;  // Not Carry flag
    table_cc_mask[3] = 1 << 0;  // Carry flag
    table_cc_mask[4] = 1 << 2;  // Not Parity/Overflow flag
    table_cc_mask[5] = 1 << 2;  // Parity/Overflow flag
    table_cc_mask[6] = 1 << 7;  // Not Sign flag (Positive)
    table_cc_mask[7] = 1 << 7;  // Sign flag (Negative)

    // ALU_r operation handlers
    table_alu_r[0] = ADD_A;
    table_alu_r[1] = ADC_A;
    table_alu_r[2] = SUB;
    table_alu_r[3] = SBC_A;
    table_alu_r[4] = AND;
    table_alu_r[5] = XOR;
    table_alu_r[6] = OR;
    table_alu_r[7] = CP;


    // ALU_n operation handlers
    table_alu_n[0] = ADD_A_N;
    table_alu_n[1] = ADC_A_N;
    table_alu_n[2] = SUB_N;
    table_alu_n[3] = SBC_A_N;
    table_alu_n[4] = AND_N;
    table_alu_n[5] = XOR_N;
    table_alu_n[6] = OR_N;
    table_alu_n[7] = CP_N;


    // ROT operation handlers
    table_rot[0] = RLC;
    table_rot[1] = RRC;
    table_rot[2] = RL;
    table_rot[3] = RR;
    table_rot[4] = SLA;
    table_rot[5] = SRA;
    table_rot[6] = SLL;
    table_rot[7] = SRL;


    // LD ROT operation handlers
    ld_table_rot[0] = RLC_LD;
    ld_table_rot[1] = RRC_LD;
    ld_table_rot[2] = RL_LD;
    ld_table_rot[3] = RR_LD;
    ld_table_rot[4] = SLA_LD;
    ld_table_rot[5] = SRA_LD;
    ld_table_rot[6] = SLL_LD;
    ld_table_rot[7] = SRL_LD;

    // BLI operation handlers
    table_bli[0][0] = LDI;
    table_bli[0][1] = CPI;
    table_bli[0][2] = INI;
    table_bli[0][3] = OUTI;
    table_bli[1][0] = LDD;
    table_bli[1][1] = CPD;
    table_bli[1][2] = IND;
    table_bli[1][3] = OUTD;
    table_bli[2][0] = LDIR;
    table_bli[2][1] = CPIR;
    table_bli[2][2] = INIR;
    table_bli[2][3] = OTIR;
    table_bli[3][0] = LDDR;
    table_bli[3][1] = CPDR;
    table_bli[3][2] = INDR;
    table_bli[3][3] = OTDR;
}


// input: condition index
// output: returns the current condition value
bool table_cc_get(int index)
{
    byte cc_mask = table_cc_mask[index];
    bool set = (cpu.F & cc_mask) != 0;
    return set == index % 2;    // Odd indexes check for set, even indexes for not set
}

// output: returns memory read pointer for (HL), (IX+d) or (IY+d) according to the current table state
byte* table_r_indirect_read()
{
    switch (table_state)
    {
        case DEFAULT:
            return (byte*) get_mem_read(cpu.HL);
        case IX_D:
            return (byte*) get_mem_read(cpu.IX + d);
        case IY_D:
            return (byte*) get_mem_read(cpu.IY + d);
        default:
            return (byte*) get_mem_read(cpu.HL);
    }
}

// output: returns memory write pointer for (HL), (IX+d) or (IY+d)
byte* table_r_indirect_write()
{
    switch (table_state)
    {
        case DEFAULT:
            return (byte*) get_mem_write(cpu.HL);
        case IX_D:
            return (byte*) get_mem_write(cpu.IX + d);
        case IY_D:
            return (byte*) get_mem_write(cpu.IY + d);
        default:
            return (byte*) get_mem_write(cpu.HL);
    }
}

// input: true to map HL tables to IX, false to map to IY
// output: remaps HL entries in register tables
void remap_tables_hl(bool is_ix)
{
    if (is_ix)
    {
        table_r[4] = &cpu.IXH;
        table_r[5] = &cpu.IXL;
        table_rp[2] = &cpu.IX;
        table_rp2[2] = &cpu.IX;
        return;
    }

    table_r[4] = &cpu.IYH;
    table_r[5] = &cpu.IYL;
    table_rp[2] = &cpu.IY;
    table_rp2[2] = &cpu.IY;
}

// output: restores remapped table entries back to HL
void restore_tables()
{
    table_r[4] = &cpu.H;
    table_r[5] = &cpu.L;
    table_rp[2] = &cpu.HL;
    table_rp2[2] = &cpu.HL;
}