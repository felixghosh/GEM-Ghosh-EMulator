#ifndef GEM_H
#define GEM_H

#include <stdint.h>

#define NUM_REGS       16
#define SP_INDEX       15
#define ADDR_REG_INDEX 14
#define MEMORY_HEIGTH  65536
#define MEMORY_WIDTH   8
typedef struct gisa_machine {
    uint16_t registers[NUM_REGS];
    uint16_t program_counter;
    uint8_t  memory[MEMORY_HEIGTH];
} gisa_machine_t;

enum OPCODES {
    OPCODE_ADD    = 0x0,
    OPCODE_ADDI   = 0x1,
    OPCODE_SUB    = 0x2,
    OPCODE_AND    = 0x3,
    OPCODE_OR     = 0x4,
    OPCODE_LSFT   = 0x5,
    OPCODE_READ   = 0x6,
    OPCODE_WRITE  = 0x7,
    OPCODE_MOVL   = 0x8,
    OPCODE_MOVU   = 0x9,
    OPCODE_JMPZ   = 0xA,
    OPCODE_JMPNZ  = 0xB,
    OPCODE_OUTPUT = 0xC,
    OPCODE_INPUT  = 0xD,
    OPCODE_HALT   = 0xE
};

#endif