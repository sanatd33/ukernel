#include "kutil/stdio.h"
#include "riscv/arch.h"

extern "C" void kernel_main() {
    arch_init();

    kclear();
    kprintf("ukernel\n");

    asm volatile("ebreak");

    halt();
}