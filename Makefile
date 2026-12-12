# The compiler: gcc for C program
CC = gcc

# Compiler flags:
#  -Wall      - enables most common warnings
#  -Wextra    - enables extra warnings
#  -Wpedantic - ensures strict compliance with the C standard
#  -Werror    - treats all warnings as errors
#  -g         - includes debug information for gdb
#  -std=c11   - pin the language standard
CFLAGS  = -Wall -Wextra -Wpedantic -Werror -g -std=c11

SRC_DIR   = src
BUILD_DIR = build

SOURCE  = $(wildcard $(SRC_DIR)/*.c)
OBJECTS = $(patsubst $(SRC_DIR)/%.c,$(BUILD_DIR)/%.o,$(SOURCE))
DEPS    = $(OBJECTS:.o=.d)

# The build target
TARGET = $(BUILD_DIR)/compressor

all: $(TARGET)
	@echo "\n Build completed successfully! Run ./$(TARGET) to execute your program!"

$(TARGET): $(OBJECTS)
	$(CC) -o $(TARGET) $(OBJECTS) $(CFLAGS)

$(BUILD_DIR)/%.o: $(SRC_DIR)/%.c | $(BUILD_DIR)
	$(CC) $(CFLAGS) -MMD -MP -c $< -o $@

$(BUILD_DIR):
	mkdir -p $(BUILD_DIR)

clean:
	rm -f $(TARGET) $(OBJECTS) $(DEPS)
	rm -rf logs/*
	rm -rf out/*
	@echo "Logs and target have been cleaned."

-include $(DEPS)
