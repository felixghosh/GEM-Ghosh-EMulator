#ifndef GEM_H
#define GEM_H

#include <stdint.h>

#define NUM_REGS 16
#define SP_INDEX 15
#define MEMORY_HEIGTH 65536
#define MEMORY_WIDTH 8
typedef struct gisa_machine {
    uint16_t registers[NUM_REGS];
    uint16_t program_counter;
    uint8_t  memory[MEMORY_HEIGTH];
} gisa_machine_t;

#endif