CC := gcc
CFLAGS = -std=c99 -Wall -O0 -Iinc $(shell pkg-config --cflags check)
LDFLAGS = $(shell pkg-config --libs check)

OUT = out
SRC = src
TEST = tests

TEST_SOURCES = $(wildcard $(TEST)/*.c)
TEST_OBJECTS = $(patsubst $(TEST)/%.c,$(OUT)/%.o,$(TEST_SOURCES))

all: manual

$(OUT)/app_manual: $(OUT)/mx.o $(OUT)/main_manual.o
	$(CC) -o $@ $^ $(CFLAGS) $(LDFLAGS)

$(OUT)/app_auto: $(OUT)/mx.o $(OUT)/main_auto.o
	$(CC) -o $@ $^ $(CFLAGS) $(LDFLAGS)

$(OUT)/unit-testing: CFLAGS += --coverage
$(OUT)/unit-testing: $(OUT)/mx.o $(TEST_OBJECTS)
	$(CC) -o $@ $^ $(CFLAGS) $(LDFLAGS)

$(OUT)/%.o: $(TEST)/%.c
	mkdir -p $(OUT)
	$(CC) -o $@ -c $< $(CFLAGS)

$(OUT)/%.o: $(SRC)/%.c
	mkdir -p $(OUT)
	$(CC) -o $@ -c $< $(CFLAGS)

.PHONY: clean manual auto all unit-testing format

clean:
	rm -rf $(OUT)

manual: $(OUT)/app_manual

auto: $(OUT)/app_auto

format:
	find . -iname "*.c" -exec clang-format --style=LLVM -i {} \;
	find . -iname "*.h" -exec clang-format --style=LLVM -i {} \;
	shfmt -w .

unit-testing: $(OUT)/unit-testing
	./collect_units.sh
