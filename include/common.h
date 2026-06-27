#ifndef COMMON_H
#define COMMON_H

#include <stdint.h>

/* Constants to eliminate magic numbers */
#define INST_SIZE_BYTES 4
#define REG_COUNT 32
#define MEM_CAPACITY_WORDS 16384 // 64KB memory (16384 * 4 bytes)
#define MAX_LINE_LENGTH 256

/* Bit extraction macro */
#define EXTRACT_BITS(val, start, len) (((val) >> (start)) & ((1U << (len)) - 1))

#endif /* COMMON_H */