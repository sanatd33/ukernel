#include "kutil/stdio.h"
#include "mm/page.h"
#include "riscv/arch.h"

extern "C" void kernel_main() {
    arch_init();
    init_pages();

    kclear();
    kprintf("ukernel\n");

    halt();
}