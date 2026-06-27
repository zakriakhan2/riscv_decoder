# RISC-V RV32I Instruction Decoder

A command-line tool built in C that reads a hex file containing RISC-V machine code, decodes each RV32I instruction, and prints the human-readable assembly format. This acts as the front-end for a custom CPU simulator.

## Build Instructions

To compile the project, use the provided Makefile:
`make all`

To build with debug symbols for gdb or valgrind:
`make debug`

To clean build artifacts:
`make clean`

## Usage Examples

Run the compiled executable and pass the path to a hex file as an argument:
`./riscv_decoder test/programs/mixed.hex`

## Sample Output

0x00000000: 00500113 addi x2, x0, 5
0x00000004: 00A00193 addi x3, x0, 10
0x00000008: 003100B3 add x1, x2, x3
0x0000000C: 0020A023 sw x2, 0(x1)
0x00000010: 00108063 beq x1, x1, 0
0x00000014: DEADBEEF UNKNOWN
