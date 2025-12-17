CC := gcc
CFLAGS = -std=c99 -Wall -Wextra -Wpedantic -Iinc $(shell pkg-config --cflags check)
LDFLAGS = $(shell pkg-config --libs check)

ifeq ($(BUILD), debug)
	CFLAGS += -fno-optimize-sibling-calls -O0 
endif

OUT = out
SRC = src
TEST = tests

TEST_SOURCES = $(wildcard $(TEST)/*.c)
TEST_OBJECTS = $(patsubst $(TEST)/%.c,$(OUT)/%.o,$(TEST_SOURCES))

$(OUT)/app-cli: $(OUT)/bin.o $(OUT)/main_cli.o
	@$(CC) -o $@ $^ $(CFLAGS) $(LDFLAGS)

$(OUT)/app-tui: $(OUT)/bin.o $(OUT)/main_tui.o
	@$(CC) -o $@ $^ $(CFLAGS) $(LDFLAGS)

$(OUT)/unit-testing: CFLAGS += --coverage
$(OUT)/unit-testing: $(OUT)/bin.o $(TEST_OBJECTS)
	@$(CC) -o $@ $^ $(CFLAGS) $(LDFLAGS)

$(OUT)/%.o: $(TEST)/%.c
	@mkdir -p $(OUT)
	@$(CC) -o $@ -c $< $(CFLAGS)

$(OUT)/%.o: $(SRC)/%.c
	@mkdir -p $(OUT)
	@$(CC) -o $@ -c $< $(CFLAGS)

.PHONY: clean unit-testing format app-tui app-cli

clean:
	@rm -rf $(OUT)
	@rm *.json

app-tui: $(OUT)/app-tui
app-cli: $(OUT)/app-cli

format:
	@find . -iname "*.c" -exec clang-format --style=LLVM -i {} \;
	@find . -iname "*.h" -exec clang-format --style=LLVM -i {} \;
	@shfmt -w .
	@echo "Source files formatted"

unit-testing: $(OUT)/unit-testing
	@./$<
	@./collect-units.sh
