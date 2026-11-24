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
	@if not exist "$(BIN_PATH)" mkdir "$(BIN_PATH)"
	$(CC) $^ -o $@ $(LLVM_LDFLAGS) $(LLVM_LIBS)

$(OBJ_PATH)/%.o: $(SRC_PATH)/%.c
	@if not exist "$(OBJ_PATH)" mkdir "$(OBJ_PATH)"
	$(CC) $(CFLAGS) $(LLVM_CFLAGS) -c $< -o $@

clean:
	@if exist "$(OBJ_PATH)" rmdir /s /q "$(OBJ_PATH)"
	@if exist "$(BIN_PATH)\$(TARGET)" del /q "$(BIN_PATH)\$(TARGET)"