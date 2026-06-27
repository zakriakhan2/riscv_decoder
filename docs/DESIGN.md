# Decoder Design Decisions

## Memory Subsystem
The memory is implemented as a static array `uint32_t words[MEM_CAPACITY_WORDS]` wrapped in a `Memory` struct. This approach avoids dynamic memory allocation (`malloc`/`free`), inherently satisfying the "zero memory leaks" requirement while providing enough space (64KB) for standard testing.

## Bit Manipulation & Decoding
Instruction fields are extracted using a custom `EXTRACT_BITS` macro defined in `common.h`. This ensures no magic numbers are hardcoded directly into the bit-shifting logic. 

Sign extension is handled via a dedicated `sign_extend` static helper function. It calculates a bitmask based on the required bit width and uses XOR and subtraction to safely extend the sign bit to 32 bits, which is critical for branches and negative immediates.

## Control Flow
The decoding logic relies on extracting the 7-bit opcode first. A `switch` statement routes the instruction to the correct handler (`OPC_LOAD`, `OPC_IMM`, etc.). Secondary `switch` statements map `funct3` and `funct7` values to string mnemonics. Unknown or invalid bit patterns trigger a fallback state that flags `is_valid = 0`, safely printing "UNKNOWN" without crashing the application.
