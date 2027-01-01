#include <stdint.h>

#include "kutil/cstring.h"
#include "kutil/stdio.h"

extern char __BSS_START, __BSS_END, __STACK_TOP;

extern "C" __attribute__((naked)) __attribute__((section(".text.boot"))) void
boot() {
    asm volatile("la sp, __STACK_TOP\nj kernel_main");
}

extern "C" void kernel_main() {
    kmemset(&__BSS_START, 0, &__BSS_END - &__BSS_START);
    kprintf("\x1b[2J\x1b[3J\x1b[H");

    kprintf("ukernel\n");
    kprintf("BSS Start: %p\n", &__BSS_START);
    kprintf("BSS End: %p\n", &__BSS_END);
    kprintf("Stack Top: %p\n", &__STACK_TOP);
    while (1) {
    }
}