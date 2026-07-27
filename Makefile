# ============================================================================
# Helpers Library Makefile
# 
# Copyright (C) Rishav Das
# ============================================================================

CC      := gcc
AR      := ar
RM      := rm -rf
INSTALL := install

CFLAGS  := -Wall -Wextra -O2 -std=c99
ARFLAGS := rcs

TARGET  := libhelpers.a

SRC_DIR     := src
INC_DIR     := include
BUILD_DIR   := build/main
LIB_DIR     := lib

PREFIX      := /usr/local
INSTALL_INC := $(PREFIX)/include/helpers
INSTALL_LIB := $(PREFIX)/lib

SRC := $(wildcard $(SRC_DIR)/*.c)
OBJ := $(patsubst $(SRC_DIR)/%.c,$(BUILD_DIR)/%.o,$(SRC))

# ============================================================================

.PHONY: all clean install uninstall

all: $(LIB_DIR)/$(TARGET)

# ----------------------------------------------------------------------------

$(LIB_DIR)/$(TARGET): $(OBJ)
	@mkdir -p $(LIB_DIR)
	$(AR) $(ARFLAGS) $@ $^

# ----------------------------------------------------------------------------

$(BUILD_DIR)/%.o: $(SRC_DIR)/%.c
	@mkdir -p $(BUILD_DIR)
	$(CC) $(CFLAGS) -I$(INC_DIR) -c $< -o $@

# ----------------------------------------------------------------------------

clean:
	$(RM) build
	$(RM) lib

# ----------------------------------------------------------------------------

install: all
	@echo "Installing headers..."
	@sudo mkdir -p $(INSTALL_INC)
	@sudo cp -r $(INC_DIR)/helpers/*.h $(INSTALL_INC)

	@echo "Installing library..."
	@sudo mkdir -p $(INSTALL_LIB)
	@sudo cp $(LIB_DIR)/$(TARGET) $(INSTALL_LIB)

	@echo "Updating linker cache..."
	@sudo ldconfig

	@echo ""
	@echo "Installation complete."

# ----------------------------------------------------------------------------

uninstall:
	@echo "Removing headers..."
	@sudo $(RM) $(INSTALL_INC)

	@echo "Removing library..."
	@sudo $(RM) $(INSTALL_LIB)/$(TARGET)

	@echo "Updating linker cache..."
	@sudo ldconfig

	@echo ""
	@echo "Helpers library removed."

# ----------------------------------------------------------------------------

test: all
	mkdir -p tests/
	gcc tests/main.c -Iinclude/ -Llib/ -lhelpers -o tests/test
test-clean: clean
	rm tests/ -rf
