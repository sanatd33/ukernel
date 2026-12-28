CXX := riscv64-elf-g++
ARCH := -march=rv64imac_zicsr -mabi=lp64 -mcmodel=medany
CXXFLAGS := $(ARCH) -std=c++20 -ffreestanding -fno-exceptions -fno-rtti -g -Wall -Wextra
LDFLAGS := $(ARCH) -nostdlib
QEMU := qemu-system-riscv64 -machine virt -nographic -bios default
SRC := src
BOOT := $(SRC)/boot
BUILD := build

.PHONY: all run debug clean
all: $(BUILD)/kernel.elf

$(BUILD)/kernel.o: $(BOOT)/kernel.cc
	mkdir -p $(BUILD)
	$(CXX) $(CXXFLAGS) -c $< -o $@

$(BUILD)/kernel.elf: $(BUILD)/kernel.o $(BOOT)/kernel.ld
	$(CXX) $(LDFLAGS) -T $(BOOT)/kernel.ld $(BUILD)/kernel.o -o $@

run: $(BUILD)/kernel.elf
	$(QEMU) -kernel $<

debug: $(BUILD)/kernel.elf
	$(QEMU) -kernel $< -s -S

clean:
	rm -rf $(BUILD)