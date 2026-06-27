#ifndef MEMORY_H
#define MEMORY_H

#include "common.h"

/* Memory structure */
typedef struct {
    uint32_t words[MEM_CAPACITY_WORDS];
    uint32_t instruction_count;
} Memory;

/* Function to load hex values from a file */
int load_hex_file(const char* filename, Memory* mem);

#endif /* MEMORY_H */