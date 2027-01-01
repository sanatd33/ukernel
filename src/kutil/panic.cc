#include "panic.h"

#include <stddef.h>

#include "ecall.h"

[[noreturn]] void panic(const char* error) {
    auto pprintf = [](const char* format) {
        size_t offset = 0;
        while (format && *(format + offset) != '\0') {
            kputchar(*(format + offset));
            offset++;
        }
    };

    pprintf("Kernel Panic!\n");
    pprintf("Error Message: ");
    pprintf(error);
    pprintf("\n");

    while (1) {
        asm volatile("wfi");
    }
}