#include <stdio.h>
#include <stdlib.h>
#include <errno.h>
#include <string.h>
#include <gcl_colors.h>

#include "gem.h"

gisa_machine_t machine = {0};

char *src_filename;
FILE *src_file;

int main(int argc, char *argv[]) {

    //Arg parsing
    if(argc < 2 || argc > 3) {
        fprintf(stderr, "Usage: gem <src_file>\n");
        exit(EXIT_FAILURE);
    }
    src_filename = argv[1];
    if((src_file = fopen(src_filename, "r")) == NULL) {
        fprintf(stderr, "%sERROR%s: Could not read src file %s! %s\n", GCL_RED, GCL_END, src_filename, strerror(errno));
        exit(EXIT_FAILURE);
    }

    //Program initialization
    printf("\n%sGEM%s: %sG%shosh %sEM%sulator Version 0.1\n\n", GCL_GREEN, GCL_END, GCL_BOLD, GCL_END, GCL_BOLD, GCL_END);


    //Load instructions into main memory
    uint8_t instruction[2];
    uint16_t address = 0;
    while(fread(&instruction, sizeof (uint8_t), 2, src_file) == 2) {
        machine.memory[address]   = instruction[0];
        machine.memory[address+1] = instruction[1];
        printf("Addr %04X: %04X\n", address, *((uint16_t*)(machine.memory+address)));
        address += 2;
    }

    printf("\n%sINSTRUCTIONS SUCESSFULLY LOADED INTO MAIN MEMORY! BEGINNING PROGRAM EXECUTION!\n\n%s", GCL_GREEN, GCL_END);

    //Loop over instructions until program termination

    return(EXIT_SUCCESS);
}