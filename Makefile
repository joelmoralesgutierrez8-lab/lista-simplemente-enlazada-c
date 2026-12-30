CC       := gcc
CFLAGS   := -Wall -Wextra -Werror -pedantic -std=c11 -O2 -Iinclude
ASANFLAGS := -Wall -Wextra -Werror -pedantic -std=c11 -g -O1 -fsanitize=address,undefined -Iinclude
BUILD_DIR := build

LIB_SRC  := src/linked_list.c
MAIN_BIN := $(BUILD_DIR)/main_lista
EJ_BIN   := $(BUILD_DIR)/ejemplos_lista
TEST_BIN := $(BUILD_DIR)/test_list
ASAN_BIN := $(BUILD_DIR)/test_list_asan
BENCH_BIN := $(BUILD_DIR)/bench_list_vs_array

.PHONY: all run-main run-ejemplos test asan bench clean

all: $(MAIN_BIN) $(EJ_BIN) $(TEST_BIN)

$(BUILD_DIR):
	mkdir -p $(BUILD_DIR)

$(MAIN_BIN): src/main.c $(LIB_SRC) include/linked_list.h | $(BUILD_DIR)
	$(CC) $(CFLAGS) src/main.c $(LIB_SRC) -o $@

$(EJ_BIN): src/ejemplos_operaciones.c $(LIB_SRC) include/linked_list.h | $(BUILD_DIR)
	$(CC) $(CFLAGS) src/ejemplos_operaciones.c $(LIB_SRC) -o $@

$(TEST_BIN): tests/test_list.c $(LIB_SRC) include/linked_list.h | $(BUILD_DIR)
	$(CC) $(CFLAGS) tests/test_list.c $(LIB_SRC) -o $@ -lm

$(ASAN_BIN): tests/test_list.c $(LIB_SRC) include/linked_list.h | $(BUILD_DIR)
	$(CC) $(ASANFLAGS) tests/test_list.c $(LIB_SRC) -o $@ -lm

$(BENCH_BIN): benchmarks/bench_list_vs_array.c $(LIB_SRC) include/linked_list.h | $(BUILD_DIR)
	$(CC) $(CFLAGS) benchmarks/bench_list_vs_array.c $(LIB_SRC) -o $@

run-main: $(MAIN_BIN)
	./$(MAIN_BIN)

run-ejemplos: $(EJ_BIN)
	./$(EJ_BIN)

test: $(TEST_BIN)
	./$(TEST_BIN)

asan: $(ASAN_BIN)
	./$(ASAN_BIN)

bench: $(BENCH_BIN)
	./$(BENCH_BIN)

clean:
	rm -rf $(BUILD_DIR)
