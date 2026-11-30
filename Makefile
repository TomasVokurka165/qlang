CC := gcc
TARGET := qlang.exe

CFLAGS := -Wall -Wextra -g

OBJ_PATH := obj
SRC_PATH := src
BIN_PATH := bin

LLVM_CFLAGS := $(shell llvm-config --cflags)
LLVM_LDFLAGS := $(shell llvm-config --ldflags)
LLVM_LIBS := $(shell llvm-config --libs core)

SOURCES := $(wildcard $(SRC_PATH)/*.c)
OBJECTS := $(patsubst $(SRC_PATH)/%.c,$(OBJ_PATH)/%.o,$(SOURCES))

.PHONY: all clean

all: $(BIN_PATH)/$(TARGET)

$(BIN_PATH)/$(TARGET): $(OBJECTS)
	@mkdir -p $(BIN_PATH)
	$(CC) $^ -o $@ $(LLVM_LDFLAGS) $(LLVM_LIBS)

$(OBJ_PATH)/%.o: $(SRC_PATH)/%.c
	@mkdir -p $(OBJ_PATH)
	$(CC) $(CFLAGS) $(LLVM_CFLAGS) -c $< -o $@

clean:
	@rm -rf $(OBJ_PATH) $(BIN_PATH)/$(TARGET)