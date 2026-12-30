#ifndef DECODE_H
#define DECODE_H

#include <stdint.h>

void decode_a_type_instruction(uint16_t instr, uint8_t *rx, uint8_t *ry, uint8_t *rz);
void decode_b_type_instruction(uint16_t instr, uint8_t *rx, uint8_t *ry, uint8_t *ix);
void decode_c_type_instruction(uint16_t instr, uint8_t *rx, uint8_t *ix);
void decode_d_type_instruction(uint16_t instr, uint8_t *rx);

#endif