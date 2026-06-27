#include <stdio.h>
#include "decoder.h"
#include "memory.h"

int main(int argc, char* argv[]) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <hex_file>\n", argv[0]);
        return 1;
    }

    Memory mem;

    if (load_hex_file(argv[1], &mem) != 0) {
        return 1;
    }

    uint32_t current_address = 0x00000000;

    for (uint32_t i = 0; i < mem.instruction_count; i++) {
        decode_instruction(current_address, mem.words[i]);
        current_address += INST_SIZE_BYTES;
    }

    return 0;
}