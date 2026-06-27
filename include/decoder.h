#ifndef DECODER_H
#define DECODER_H

#include "common.h"

/* Enums for Opcodes */
typedef enum {
    OPC_LOAD   = 0x03,
    OPC_IMM    = 0x13,
    OPC_AUIPC  = 0x17,
    OPC_STORE  = 0x23,
    OPC_OP     = 0x33,
    OPC_LUI    = 0x37,
    OPC_BRANCH = 0x63,
    OPC_JALR   = 0x67,
    OPC_JAL    = 0x6F
} Opcode;

/* Enums for ALU Operations */
typedef enum {
    ALU_ADD, ALU_SUB, ALU_SLL, ALU_SLT, ALU_SLTU,
    ALU_XOR, ALU_SRL, ALU_SRA, ALU_OR, ALU_AND, ALU_UNKNOWN
} AluOp;

/* Struct for decoded instruction representation */
typedef struct {
    uint32_t address;
    uint32_t raw_inst;
    Opcode opcode;
    uint32_t rd;
    uint32_t rs1;
    uint32_t rs2;
    uint32_t funct3;
    uint32_t funct7;
    int32_t imm;
    char mnemonic[16];
    int is_valid;
} DecodedInst;

void decode_instruction(uint32_t address, uint32_t inst);

#endif /* DECODER_H */