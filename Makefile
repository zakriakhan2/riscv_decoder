CC = gcc
CFLAGS = -Wall -Wextra -Iinclude -std=c99 -O2

SRCS = src/main.c src/decoder.c src/memory.c
OBJS = $(SRCS:.c=.o)
TARGET = riscv_decoder
TEST_TARGET = test_runner

# Default rule
all: $(TARGET)

# Linking main program
$(TARGET): $(OBJS)
	$(CC) $(CFLAGS) -o $@ $^

# Compiling object files
src/%.o: src/%.c
	$(CC) $(CFLAGS) -c $< -o $@

# Cleanup build artifacts
clean:
	rm -f src/*.o $(TARGET) $(TEST_TARGET)

# Compile and run unit tests, followed by the main program
test: all
	@echo "\n=== Building and Running Unit Tests ==="
	$(CC) $(CFLAGS) test/test_decoder.c src/memory.c src/decoder.c -o $(TEST_TARGET)
	./$(TEST_TARGET)
	@echo "\n=== Running Main Program on mixed.hex ==="
	./$(TARGET) test/programs/mixed.hex

# Debug build
debug: CFLAGS = -Wall -Wextra -Iinclude -std=c99 -g -O0
debug: clean $(TARGET)

# Valgrind check (requires debug symbols for better output)
valgrind: debug
	valgrind --leak-check=full --show-leak-kinds=all --track-origins=yes ./$(TARGET) test/programs/mixed.hex

.PHONY: all clean test debug valgrind
