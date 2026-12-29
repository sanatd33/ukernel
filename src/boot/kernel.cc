#include <stdint.h>

#include "kutil/cstring.h"

extern char __BSS_START, __BSS_END, __STACK_TOP;

extern "C" __attribute__((naked)) __attribute__((section(".text.boot"))) void
boot() {
    asm volatile("la sp, __STACK_TOP\nj kernel_main");
}

volatile uint8_t bss_test[37];

extern "C" void kernel_main() {
    memset(&__BSS_START, 0, &__BSS_END - &__BSS_START);

    while (1) {
    }
}