TOOLCHAIN ?= $(OO_PS4_TOOLCHAIN)
CC := clang
AS := clang
LD := ld.lld
OBJCOPY := llvm-objcopy

TEXT := 0x926200000
DATA := 0x926300000
TARGET := PS4.elf
BUILD := build
SRC := $(wildcard source/*.cpp) $(wildcard source/*.s)
OBJS := $(patsubst source/%.cpp,$(BUILD)/%.o,$(filter %.cpp,$(SRC))) \
        $(patsubst source/%.s,$(BUILD)/%.o,$(filter %.s,$(SRC)))

COMMON := --target=x86_64-scei-ps4 -march=btver2 -mtune=btver2 -m64 -fPIC -fno-stack-protector -fno-builtin -nostdlib -nostartfiles -mcmodel=large -masm=intel -O2 -Wall -Wextra -Iinclude -DTEXT_ADDRESS=$(TEXT) -DDATA_ADDRESS=$(DATA)
LDFLAGS := -m elf_x86_64 -T linker.x --build-id=none

.PHONY: all clean
all: $(TARGET)

$(TARGET): $(OBJS) linker.x
	$(LD) $(LDFLAGS) -o $@ $(OBJS)

$(BUILD):
	mkdir -p $(BUILD)

$(BUILD)/%.o: source/%.cpp | $(BUILD)
	$(CC) $(COMMON) -std=c++14 -c $< -o $@

$(BUILD)/%.o: source/%.s | $(BUILD)
	$(AS) --target=x86_64-scei-ps4 -c $< -o $@

clean:
	rm -rf $(BUILD) $(TARGET)
