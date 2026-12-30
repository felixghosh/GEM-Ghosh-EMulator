#include <stdio.h>
#include <gcl_colors.h>

#include "gem.h"
#include "util.h"

void print_regs(gisa_machine_t *machine) {
    if(machine != NULL) {
        for(unsigned int i = 0; i < NUM_REGS; i++)
            printf("R%-2u: %s%04X%s\n", i, GCL_CYAN, machine->registers[i], GCL_END);
    }
}

void print_pc(gisa_machine_t *machine) {
    if(machine != NULL) {
        printf("PC : %s%04X%s\n", GCL_CYAN, machine->program_counter, GCL_END);
    }
}
void print_memory(gisa_machine_t *machine, uint16_t addr, unsigned int border_width) {
    if(machine != NULL) {
        uint16_t start_addr = (uint16_t)((addr < border_width*2) ? 0 : addr - border_width*2);
        uint16_t end_addr   = (uint16_t)(((addr + border_width*2) >= MEMORY_HEIGTH) ? MEMORY_HEIGTH-2 : addr + border_width*2);
        uint16_t i = start_addr;
        while(1) {
            if(i == addr)
                printf("%smem[%s%s%04X%s%s]%s: %s%04X%s\n", GCL_BOLD, GCL_END, GCL_YELLOW, i, GCL_END, GCL_BOLD, GCL_END, GCL_CYAN, (*(uint16_t*)(machine->memory+i)), GCL_END);
            else
                printf("mem[%04X]: %s%04X%s\n", i, GCL_CYAN, (*(uint16_t*)(machine->memory+i)), GCL_END);
            if(i == end_addr) break;
            i += 2;
        }
    }
}