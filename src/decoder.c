#include <stdio.h>
#include <string.h>
#include "decoder.h"

/* Helper for sign extension */
static int32_t sign_extend(uint32_t val, uint32_t bits) {
    uint32_t mask = 1U << (bits - 1);
    return (int32_t)((val ^ mask) - mask);
}

void decode_instruction(uint32_t address, uint32_t inst) {
    DecodedInst d;
    d.address = address;
    d.raw_inst = inst;
    d.is_valid = 1;
    
    d.opcode = (Opcode)EXTRACT_BITS(inst, 0, 7);
    d.rd     = EXTRACT_BITS(inst, 7, 5);
    d.funct3 = EXTRACT_BITS(inst, 12, 3);
    d.rs1    = EXTRACT_BITS(inst, 15, 5);
    d.rs2    = EXTRACT_BITS(inst, 20, 5);
    d.funct7 = EXTRACT_BITS(inst, 25, 7);
    
    /* Decode based on Opcode */
    switch (d.opcode) {
        case OPC_LUI:
        case OPC_AUIPC:
            d.imm = (int32_t)(inst & 0xFFFFF000); /* U-type immediate */
            strcpy(d.mnemonic, (d.opcode == OPC_LUI) ? "lui" : "auipc");
            printf("0x%08x: %08X %s x%d, %d\n", d.address, d.raw_inst, d.mnemonic, d.rd, d.imm);
            break;

        case OPC_JAL:
            d.imm = sign_extend((EXTRACT_BITS(inst, 31, 1) << 20) | 
                                (EXTRACT_BITS(inst, 12, 8) << 12) | 
                                (EXTRACT_BITS(inst, 20, 1) << 11) | 
                                (EXTRACT_BITS(inst, 21, 10) << 1), 21);
            printf("0x%08x: %08X jal x%d, %d\n", d.address, d.raw_inst, d.rd, d.imm);
            break;

        case OPC_JALR:
            if (d.funct3 == 0x0) {
                d.imm = sign_extend(EXTRACT_BITS(inst, 20, 12), 12);
                printf("0x%08x: %08X jalr x%d, %d(x%d)\n", d.address, d.raw_inst, d.rd, d.imm, d.rs1);
            } else {
                d.is_valid = 0;
            }
            break;

        case OPC_BRANCH:
            d.imm = sign_extend((EXTRACT_BITS(inst, 31, 1) << 12) | 
                                (EXTRACT_BITS(inst, 7, 1) << 11) | 
                                (EXTRACT_BITS(inst, 25, 6) << 5) | 
                                (EXTRACT_BITS(inst, 8, 4) << 1), 13);
            switch (d.funct3) {
                case 0x0: strcpy(d.mnemonic, "beq"); break;
                case 0x1: strcpy(d.mnemonic, "bne"); break;
                case 0x4: strcpy(d.mnemonic, "blt"); break;
                case 0x5: strcpy(d.mnemonic, "bge"); break;
                case 0x6: strcpy(d.mnemonic, "bltu"); break;
                case 0x7: strcpy(d.mnemonic, "bgeu"); break;
                default: d.is_valid = 0; break;
            }
            if (d.is_valid) {
                printf("0x%08x: %08X %s x%d, x%d, %d\n", d.address, d.raw_inst, d.mnemonic, d.rs1, d.rs2, d.imm);
            }
            break;

        case OPC_LOAD:
            d.imm = sign_extend(EXTRACT_BITS(inst, 20, 12), 12);
            switch (d.funct3) {
                case 0x0: strcpy(d.mnemonic, "lb"); break;
                case 0x1: strcpy(d.mnemonic, "lh"); break;
                case 0x2: strcpy(d.mnemonic, "lw"); break;
                case 0x4: strcpy(d.mnemonic, "lbu"); break;
                case 0x5: strcpy(d.mnemonic, "lhu"); break;
                default: d.is_valid = 0; break;
            }
            if (d.is_valid) {
                printf("0x%08x: %08X %s x%d, %d(x%d)\n", d.address, d.raw_inst, d.mnemonic, d.rd, d.imm, d.rs1);
            }
            break;

        case OPC_STORE:
            d.imm = sign_extend((EXTRACT_BITS(inst, 25, 7) << 5) | EXTRACT_BITS(inst, 7, 5), 12);
            switch (d.funct3) {
                case 0x0: strcpy(d.mnemonic, "sb"); break;
                case 0x1: strcpy(d.mnemonic, "sh"); break;
                case 0x2: strcpy(d.mnemonic, "sw"); break;
                default: d.is_valid = 0; break;
            }
            if (d.is_valid) {
                printf("0x%08x: %08X %s x%d, %d(x%d)\n", d.address, d.raw_inst, d.mnemonic, d.rs2, d.imm, d.rs1);
            }
            break;

        case OPC_IMM:
            d.imm = sign_extend(EXTRACT_BITS(inst, 20, 12), 12);
            switch (d.funct3) {
                case 0x0: strcpy(d.mnemonic, "addi"); break;
                case 0x2: strcpy(d.mnemonic, "slti"); break;
                case 0x3: strcpy(d.mnemonic, "sltiu"); break;
                case 0x4: strcpy(d.mnemonic, "xori"); break;
                case 0x6: strcpy(d.mnemonic, "ori"); break;
                case 0x7: strcpy(d.mnemonic, "andi"); break;
                case 0x1: 
                    strcpy(d.mnemonic, "slli"); 
                    d.imm = EXTRACT_BITS(inst, 20, 5); /* Shift amount */
                    break;
                case 0x5:
                    d.imm = EXTRACT_BITS(inst, 20, 5); /* Shift amount */
                    if (d.funct7 == 0x00) strcpy(d.mnemonic, "srli");
                    else if (d.funct7 == 0x20) strcpy(d.mnemonic, "srai");
                    else d.is_valid = 0;
                    break;
                default: d.is_valid = 0; break;
            }
            if (d.is_valid) {
                printf("0x%08x: %08X %s x%d, x%d, %d\n", d.address, d.raw_inst, d.mnemonic, d.rd, d.rs1, d.imm);
            }
            break;

        case OPC_OP:
            switch (d.funct3) {
                case 0x0: strcpy(d.mnemonic, (d.funct7 == 0x20) ? "sub" : "add"); break;
                case 0x1: strcpy(d.mnemonic, "sll"); break;
                case 0x2: strcpy(d.mnemonic, "slt"); break;
                case 0x3: strcpy(d.mnemonic, "sltu"); break;
                case 0x4: strcpy(d.mnemonic, "xor"); break;
                case 0x5: strcpy(d.mnemonic, (d.funct7 == 0x20) ? "sra" : "srl"); break;
                case 0x6: strcpy(d.mnemonic, "or"); break;
                case 0x7: strcpy(d.mnemonic, "and"); break;
                default: d.is_valid = 0; break;
            }
            if (d.is_valid) {
                printf("0x%08x: %08X %s x%d, x%d, x%d\n", d.address, d.raw_inst, d.mnemonic, d.rd, d.rs1, d.rs2);
            }
            break;

        default:
            d.is_valid = 0;
            break;
    }

    if (!d.is_valid) {
        printf("0x%08x: %08X UNKNOWN\n", d.address, d.raw_inst);
    }
}