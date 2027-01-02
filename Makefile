SRC := src
RISCV := $(SRC)/riscv
BUILD := build

CXX := riscv64-elf-g++
ARCH := -march=rv64imac_zicsr -mabi=lp64 -mcmodel=medany
CXXFLAGS := $(ARCH) -std=c++20 -ffreestanding -fno-exceptions -fno-rtti -g -Wall -Wextra -Werror \
	-I$(SRC) -MMD -MP -fno-tree-loop-distribute-patterns
LDFLAGS := $(ARCH) -nostdlib
QEMU := qemu-system-riscv64 -machine virt -nographic -bios default

SRCS := $(shell find $(SRC) -name "*.cc" -o -name "*.S")
CPPS := $(shell find $(SRC) -name "*.cc")
HDRS := $(shell find $(SRC) -name "*.h")
OBJS := $(patsubst $(SRC)/%.cc,$(BUILD)/%.o, $(patsubst $(SRC)/%.S,$(BUILD)/%.o,$(SRCS)))

.PHONY: all run debug format clean
all: $(BUILD)/kernel.elf

$(BUILD)/%.o: $(SRC)/%.S
	mkdir -p $(dir $@)
	$(CXX) $(ARCH) -c $< -o $@
	
$(BUILD)/%.o: $(SRC)/%.cc
	mkdir -p $(dir $@)
	$(CXX) $(CXXFLAGS) -c $< -o $@
	
$(BUILD)/kernel.elf: $(OBJS) $(RISCV)/kernel.ld
	$(CXX) $(LDFLAGS) -T $(RISCV)/kernel.ld $(OBJS) -o $@

run: $(BUILD)/kernel.elf
	$(QEMU) -kernel $<

debug: $(BUILD)/kernel.elf
	$(QEMU) -kernel $< -s -S

format:
	clang-format -i $(CPPS) $(HDRS)

clean:
	rm -rf $(BUILD)

-include $(OBJS:.o=.d)