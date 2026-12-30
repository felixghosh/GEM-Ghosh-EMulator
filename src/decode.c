#include <stdint.h>
#include "decode.h"

void decode_a_type_instruction(uint16_t instr, uint8_t *rx, uint8_t *ry, uint8_t *rz) {
    *rx = (uint8_t)((instr & 0x0F00) >> 8);
    *ry = (uint8_t)((instr & 0x00F0) >> 4);
    *rz = (uint8_t)((instr & 0x000F)     );
}

void decode_b_type_instruction(uint16_t instr, uint8_t *rx, uint8_t *ry, uint8_t *ix) {
    *rx = (uint8_t)((instr & 0x0F00) >> 8);
    *ry = (uint8_t)((instr & 0x00F0) >> 4);
    *ix = (uint8_t)((instr & 0x000F)     );
}

void decode_c_type_instruction(uint16_t instr, uint8_t *rx, uint8_t *ix) {
    *rx = (uint8_t)((instr & 0x0F00) >> 8);
    *ix = (uint8_t)((instr & 0x00FF)     );
}

void decode_d_type_instruction(uint16_t instr, uint8_t *rx) {
    *rx = (uint8_t)((instr & 0x0F00) >> 8);
}