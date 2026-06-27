#include <stdio.h>
#include <assert.h>
#include "../include/common.h"
#include "../include/decoder.h"
#include "../include/memory.h"

/* 
 * Unit Test 1: Verify the EXTRACT_BITS macro 
 * Uses a known ADDI instruction: 0x00500113 (addi x2, x0, 5)
 */
void test_macro_extract_bits() {
    uint32_t inst = 0x00500113; 
    
    // Check Opcode (bits 0-6)
    assert(EXTRACT_BITS(inst, 0, 7) == 0x13); 
    
    // Check rd (bits 7-11)
    assert(EXTRACT_BITS(inst, 7, 5) == 2);    
    
    // Check funct3 (bits 12-14)
    assert(EXTRACT_BITS(inst, 12, 3) == 0);   
    
    // Check rs1 (bits 15-19)
    assert(EXTRACT_BITS(inst, 15, 5) == 0);   
    
    printf("[PASS] Macro EXTRACT_BITS works correctly.\n");
}

/* 
 * Unit Test 2: Verify the Memory Loader 
 * Ensures it correctly opens a file, ignores whitespace, and parses hex.
 */
void test_memory_load() {
    Memory mem;
    
    // Note: This path assumes the test is run from the root of the project
    int result = load_hex_file("test/programs/r_type.hex", &mem);
    
    // Verify file loaded successfully
    assert(result == 0);
    
    // Verify the correct number of instructions were loaded 
    // (Based on the r_type.hex file we created earlier)
    assert(mem.instruction_count == 3);
    
    // Verify the exact bitwise value of the first loaded instruction
    assert(mem.words[0] == 0x003100B3); 
    
    printf("[PASS] Memory loader accurately parses hex files.\n");
}

int main() {
    printf("--- Running RISC-V Decoder Unit Tests ---\n");
    
    test_macro_extract_bits();
    test_memory_load();
    
    printf("--- All Unit Tests Passed Successfully! ---\n");
    return 0;
}