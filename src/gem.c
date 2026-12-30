#include <stdio.h>
#include <stdlib.h>
#include <errno.h>
#include <string.h>
#include <stdbool.h>
#include <gcl_colors.h>
#include <gcl_debug.h>

#include "gem.h"

gisa_machine_t machine = {0};
bool running = false;

char *src_filename;
FILE *src_file;

void execute_add(uint16_t instruction) {
    uint8_t dst_reg, src_reg_a, src_reg_b;
    dst_reg =   (uint8_t)((instruction & 0x0F00) >> 8);
    src_reg_a = (uint8_t)((instruction & 0x00F0) >> 4);
    src_reg_b = (uint8_t)((instruction & 0x000F)     );

    debug_printf(3, "ADD: dst_reg (r%u): %u, src_reg_a (r%u): %u, src_reg_b (r%u): %u\n", 
        dst_reg, machine.registers[dst_reg], src_reg_a, machine.registers[src_reg_a], src_reg_b, machine.registers[src_reg_b]);
    machine.registers[dst_reg] = machine.registers[src_reg_a] + machine.registers[src_reg_b];
    machine.program_counter += 2;
}

void execute_addi(uint16_t instruction) {
    uint8_t dst_reg, src_reg_a, src_imm_b;
    dst_reg =   (uint8_t)((instruction & 0x0F00) >> 8);
    src_reg_a = (uint8_t)((instruction & 0x00F0) >> 4);
    src_imm_b = (uint8_t)((instruction & 0x000F)     );

    debug_printf(3, "ADDI: dst_reg (r%u): %u, src_reg_a (r%u): %u, src_imm_b: %u\n", 
        dst_reg, machine.registers[dst_reg], src_reg_a, machine.registers[src_reg_a], src_imm_b);
    machine.registers[dst_reg] = machine.registers[src_reg_a] + src_imm_b;
    machine.program_counter += 2;
}

void execute_sub(uint16_t instruction) {
    uint8_t dst_reg, src_reg_a, src_reg_b;
    dst_reg =   (uint8_t)((instruction & 0x0F00) >> 8);
    src_reg_a = (uint8_t)((instruction & 0x00F0) >> 4);
    src_reg_b = (uint8_t)((instruction & 0x000F)     );

    debug_printf(3, "SUB: dst_reg (r%u): %u, src_reg_a (r%u): %u, src_reg_b (r%u): %u\n", 
        dst_reg, machine.registers[dst_reg], src_reg_a, machine.registers[src_reg_a], src_reg_b, machine.registers[src_reg_b]);
    machine.registers[dst_reg] = machine.registers[src_reg_a] - machine.registers[src_reg_b];
    machine.program_counter += 2;
}

void execute_and(uint16_t instruction) {
    uint8_t dst_reg, src_reg_a, src_reg_b;
    dst_reg =   (uint8_t)((instruction & 0x0F00) >> 8);
    src_reg_a = (uint8_t)((instruction & 0x00F0) >> 4);
    src_reg_b = (uint8_t)((instruction & 0x000F)     );

    machine.registers[dst_reg] = machine.registers[src_reg_a] & machine.registers[src_reg_b];
    machine.program_counter += 2;
}

void execute_or(uint16_t instruction) {
    uint8_t dst_reg, src_reg_a, src_reg_b;
    dst_reg =   (uint8_t)((instruction & 0x0F00) >> 8);
    src_reg_a = (uint8_t)((instruction & 0x00F0) >> 4);
    src_reg_b = (uint8_t)((instruction & 0x000F)     );

    machine.registers[dst_reg] = machine.registers[src_reg_a] | machine.registers[src_reg_b];
    machine.program_counter += 2;
}

void execute_lsft(uint16_t instruction) {
    uint8_t dst_reg, src_imm;
    dst_reg =   (uint8_t)((instruction & 0x0F00) >> 8);
    src_imm = (uint8_t)((instruction & 0x00FF)     );

    machine.registers[dst_reg] = (uint16_t)(machine.registers[dst_reg] << src_imm);
    machine.program_counter += 2;
}

void execute_read(uint16_t instruction) {
    uint8_t dst_reg, src_reg_a, src_imm_b;
    dst_reg =   (uint8_t)((instruction & 0x0F00) >> 8);
    src_reg_a = (uint8_t)((instruction & 0x00F0) >> 4);
    src_imm_b = (uint8_t)((instruction & 0x000F)     );

    machine.registers[dst_reg] = *(uint16_t*)(machine.memory + (machine.registers[src_reg_a] + src_imm_b));
    machine.program_counter += 2;
}

void execute_write(uint16_t instruction) {
    uint8_t src_reg_a, src_reg_b, src_imm_c;
    src_reg_a = (uint8_t)((instruction & 0x0F00) >> 8);
    src_reg_b = (uint8_t)((instruction & 0x00F0) >> 4);
    src_imm_c = (uint8_t)((instruction & 0x000F)     );

    debug_printf(3, "WRITE: dst_reg (r%u): %u, src_reg_a (r%u): %u, src_imm_c: %u\n", 
        src_reg_a, machine.registers[src_reg_a], src_reg_b, machine.registers[src_reg_b], src_imm_c);
    *(uint16_t*)(machine.memory + (machine.registers[src_reg_b] + src_imm_c)) = machine.registers[src_reg_a];
    machine.program_counter += 2;
}

void execute_movl(uint16_t instruction) {
    uint8_t dst_reg, src_imm;
    dst_reg =   (uint8_t)((instruction & 0x0F00) >> 8);
    src_imm = (uint8_t)((instruction & 0x00FF)     );
    uint8_t upper_bits_sign_extended = (src_imm & 0b10000000) == 0b10000000 ? 
                                            0xFF : 
                                            0x00;

    debug_printf(3, "MOVL: dst_reg (r%u): %u, src_imm: %u\n", 
        dst_reg, machine.registers[dst_reg], src_imm);
    machine.registers[dst_reg] = (uint16_t)(upper_bits_sign_extended << 8 | src_imm);
    machine.program_counter += 2;
}

void execute_movu(uint16_t instruction) {
    uint8_t dst_reg, src_imm;
    dst_reg =   (uint8_t)((instruction & 0x0F00) >> 8);
    src_imm = (uint8_t)((instruction & 0x00FF)     );

    debug_printf(3, "MOVU: dst_reg (r%u): %u, src_imm: %u\n", 
        dst_reg, machine.registers[dst_reg], src_imm);
    machine.registers[dst_reg] |= (uint16_t)(src_imm << 8);
    machine.program_counter += 2;
}


void execute_jmpz(uint16_t instruction) {
    uint8_t src_reg;
    src_reg =   (uint8_t)((instruction & 0x0F00) >> 8);

    debug_printf(3, "JMPZ: src_reg (r%u): %u addr_reg: %u PC: %u\n", 
        src_reg, machine.registers[src_reg], machine.registers[ADDR_REG_INDEX], machine.program_counter);
    machine.program_counter = machine.registers[src_reg] == 0 ? 
                                machine.registers[ADDR_REG_INDEX] : 
                                machine.program_counter + 2;
}

void execute_jmpnz(uint16_t instruction) {
    uint8_t src_reg;
    src_reg =   (uint8_t)((instruction & 0x0F00) >> 8);
    machine.program_counter = machine.registers[src_reg] != 0 ? 
                                machine.registers[ADDR_REG_INDEX] : 
                                machine.program_counter + 2;
}

void execute_output(uint16_t instruction) {
    uint8_t src_reg;
    src_reg =   (uint8_t)((instruction & 0x0F00) >> 8);

    putc((char)(machine.registers[src_reg] & 0x00FF), stdout);
    machine.program_counter += 2;
}

void execute_input(uint16_t instruction) {
    uint8_t src_reg;
    src_reg =   (uint8_t)((instruction & 0x0F00) >> 8);

    debug_printf(3, "INPUT: src_reg (r%u): %u\n", 
        src_reg, machine.registers[src_reg]);
    machine.registers[src_reg] = (uint16_t)(0xFF00 & 0x00) | (0x00FF & (uint8_t)getc(stdin));
    machine.program_counter += 2;
}

void execute_halt() {
    debug_printf(3, "HALT\n");
    running = false;
}

void execute_next_instruction() {
    //Fetch instruction at program counter
    uint16_t instruction = *((uint16_t*)(machine.memory + machine.program_counter));

    //Decode OPCODE
    uint8_t opcode = (uint8_t)((instruction & 0xF000) >> 12);

    //Execute instruction
    switch (opcode)
    {
    case OPCODE_ADD:
        execute_add(instruction);
        break;
    
    case OPCODE_ADDI:
        execute_addi(instruction);
        break;
    
    case OPCODE_SUB:
        execute_sub(instruction);
        break;

    case OPCODE_AND:
        execute_and(instruction);
        break;

    case OPCODE_OR:
        execute_or(instruction);
        break;

    case OPCODE_LSFT:
        execute_lsft(instruction);
        break;

    case OPCODE_READ:
        execute_read(instruction);
        break;

    case OPCODE_WRITE:
        execute_write(instruction);
        break;
    
    case OPCODE_MOVL:
        execute_movl(instruction);
        break;
    
    case OPCODE_MOVU:
        execute_movu(instruction);
        break;

    case OPCODE_JMPZ:
        execute_jmpz(instruction);
        break;

    case OPCODE_JMPNZ:
        execute_jmpnz(instruction);
        break;

    case OPCODE_OUTPUT:
        execute_output(instruction);
        break;

    case OPCODE_INPUT:
        execute_input(instruction);
        break;

    case OPCODE_HALT:
        execute_halt();
        break;
    
    default:
        fprintf(stderr, "%sERROR%s: Unknown instruction opcode '%s%01X%s' encountered at address %s%04X%s!\n", 
            GCL_RED, GCL_END, 
            GCL_RED, opcode, GCL_END, 
            GCL_YELLOW, machine.program_counter, GCL_END);
        
        //Possibly dump registers and the surrounding memory area?
        exit(EXIT_FAILURE);
        break;
    }
}

int main(int argc, char *argv[]) {

    //Arg parsing
    if(argc < 2 || argc > 4) {
        fprintf(stderr, "Usage: gem <src_file>\n");
        exit(EXIT_FAILURE);
    }
    src_filename = argv[1];
    if((src_file = fopen(src_filename, "r")) == NULL) {
        fprintf(stderr, "%sERROR%s: Could not read src file %s! %s\n", GCL_RED, GCL_END, src_filename, strerror(errno));
        exit(EXIT_FAILURE);
    }

    //TODO parse args
    gcl_program_verbosity_level = 0;
    if(argc >= 3) {
        for(int i = 0; i < argc; i++) {
            if(argv[i][0] == '-') {
                if(strcmp(argv[i], "-v") != 0) {
                    fprintf(stderr, "%sERROR%s: Unrecognize option %s!\n", GCL_RED, GCL_END, argv[i]);
                    fprintf(stderr, "Usage: gas <src_file> <optional:output_file> <optional: -v <verbosity level [1:3]>>\n");
                    exit(EXIT_FAILURE);
                }
                int arg_verbosity_level = atoi(argv[i+1]);
                if(arg_verbosity_level == 0) {
                    fprintf(stderr, "%sERROR%s: Failed to parse verbosity level %s!\n", GCL_RED, GCL_END, argv[i+1]);
                    fprintf(stderr, "Usage: gas <src_file> <optional:output_file> <optional: -v <verbosity level [1:3]>>\n");
                    exit(EXIT_FAILURE);
                }
                gcl_program_verbosity_level = (unsigned int)arg_verbosity_level;
            }
        }
    }

    //Program initialization
    debug_printf(1, "\n%sGEM%s: %sG%shosh %sEM%sulator Version 0.1\n\n", GCL_GREEN, GCL_END, GCL_BOLD, GCL_END, GCL_BOLD, GCL_END);


    //Load instructions into main memory
    uint8_t instruction[2];
    uint16_t address = 0;
    while(fread(&instruction, sizeof (uint8_t), 2, src_file) == 2) {
        machine.memory[address]   = instruction[0];
        machine.memory[address+1] = instruction[1];
        debug_printf(3, "Addr %04X: %04X\n", address, *((uint16_t*)(machine.memory+address)));
        address += 2;
    }

    debug_printf(2, "\n%sINSTRUCTIONS SUCESSFULLY LOADED INTO MAIN MEMORY! BEGINNING PROGRAM EXECUTION!\n\n%s", GCL_GREEN, GCL_END);

    //Loop over instructions until program termination
    running = true;
    while(running) {
        execute_next_instruction();
    }

    debug_printf(1, "\n%sPROGRAM TERMINATED SUCESSFULLY! SHUTTING DOWN!\n\n%s", GCL_GREEN, GCL_END);

    return(EXIT_SUCCESS);
}