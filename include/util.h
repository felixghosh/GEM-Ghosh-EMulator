#ifndef UTIL_H
#define UTIL_H

#include <stdint.h>

void print_regs  (gisa_machine_t *machine);
void print_pc    (gisa_machine_t *machine);
void print_memory(gisa_machine_t *machine, uint16_t addr, unsigned int border_width);

#endif