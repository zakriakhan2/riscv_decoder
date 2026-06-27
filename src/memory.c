#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "memory.h"

int load_hex_file(const char* filename, Memory* mem) {
    if (!filename || !mem) {
        return -1;
    }

    FILE* file = fopen(filename, "r");
    if (!file) {
        fprintf(stderr, "Error: Cannot open file %s\n", filename);
        return -1;
    }

    mem->instruction_count = 0;
    char line[MAX_LINE_LENGTH];

    /* Read lines and parse hex strings directly into memory */
    while (fgets(line, sizeof(line), file)) {
        if (mem->instruction_count >= MEM_CAPACITY_WORDS) {
            break; 
        }
        
        /* Skip empty lines or lines with only whitespace */
        if (line[0] == '\n' || line[0] == '\r') {
            continue;
        }

        uint32_t inst;
        if (sscanf(line, "%x", &inst) == 1) {
            mem->words[mem->instruction_count] = inst;
            mem->instruction_count++;
        }
    }

    fclose(file);
    return 0;
}