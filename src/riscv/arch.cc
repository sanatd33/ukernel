#include "arch.h"

#include <stdint.h>

#include "csr.h"
#include "kutil/cstring.h"

extern char __BSS_START, __BSS_END;
extern "C" void trap();

void arch_init() {
    kmemset(&__BSS_START, 0, &__BSS_END - &__BSS_START);
    csr_write<CSR::STVEC>((uint64_t) trap);
}

[[noreturn]] void halt() {
    while (1) {
        asm volatile("wfi");
    }
}