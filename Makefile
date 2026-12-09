CC = gcc
CFLAGS = -std=c11 -Wall -Wextra -Wpedantic
BUILD_DIR = build
OBJECTS = $(BUILD_DIR)/main.o $(BUILD_DIR)/helpers.o
PROGRAM = $(BUILD_DIR)/program

.PHONY: all clean

all: $(PROGRAM)

$(BUILD_DIR):
	mkdir -p $@

$(BUILD_DIR)/%.o: %.c helpers.h | $(BUILD_DIR)
	$(CC) $(CFLAGS) -c $< -o $@

$(PROGRAM): $(OBJECTS)
	$(CC) $(LDFLAGS) -o $@ $^ $(LDLIBS)

clean:
	rm -f $(OBJECTS) $(PROGRAM)
	rmdir $(BUILD_DIR) 2>/dev/null || true
