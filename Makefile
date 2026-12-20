# Project configuration
PROJECT := ccc

USR_DIR := /usr/local/bin
SRC_DIR := src
INCLUDE_DIR := include
BUILD_DIR := build
OBJ_DIR := $(BUILD_DIR)/obj

TARGET := $(BUILD_DIR)/$(PROJECT)

# Toolchain
CC := gcc

# Compiler flags
CPPFLAGS := -I$(INCLUDE_DIR)
CFLAGS := -Wall -Wextra -Wpedantic -Wshadow -Wconversion \
          -O2 -std=c23

# Linker flags
LDFLAGS :=
LDLIBS := -lm -lyyjson

# Source and object files
SRC := $(wildcard $(SRC_DIR)/*.c)
OBJ := $(patsubst $(SRC_DIR)/%.c,$(OBJ_DIR)/%.o,$(SRC))


# Default target
.DEFAULT_GOAL := all

.PHONY: all build clean link run

all: build link


# Build
build: $(OBJ)

$(OBJ_DIR):
	mkdir -p $@

$(OBJ_DIR)/%.o: $(SRC_DIR)/%.c | $(OBJ_DIR)
	$(CC) $(CPPFLAGS) $(CFLAGS) -c $< -o $@


# Link
link:
	$(CC) $(LDFLAGS) $(OBJ) $(LDLIBS) -o $(TARGET)


# Run
run: all
	./$(TARGET) $(ARGS)

install: $(TARGET) 
	sudo install -Dm755 $(BUILD_DIR)/$(PROJECT) $(USR_DIR)/$(PROJECT)

uninstall: 
	sudo rm -f $(USR_DIR)/$(PROJECT)

# Clean
clean:
	rm -rf $(BUILD_DIR)
