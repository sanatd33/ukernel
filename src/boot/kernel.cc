#include <stdint.h>

#include "kutil/cstring.h"
#include "kutil/stdio.h"
#include "trap.h"

extern char __BSS_START, __BSS_END, __STACK_TOP;

extern "C" [[gnu::naked, gnu::section(".text.boot")]] void boot() {
    asm volatile(
        "la sp, __STACK_TOP\n"
        "j kernel_main");
}

extern "C" void kernel_main() {
    kmemset(&__BSS_START, 0, &__BSS_END - &__BSS_START);
    asm volatile("csrw stvec, %0" : : "r"(trap));
    kprintf("\x1b[2J\x1b[3J\x1b[H");

    kprintf("ukernel\n");
    kprintf("BSS Start: %p\n", &__BSS_START);
    kprintf("BSS End: %p\n", &__BSS_END);
    kprintf("Stack Top: %p\n", &__STACK_TOP);

    asm volatile("ebreak");

    while (1) {
    }
}