#include "panic.h"

#include <stddef.h>

#include "kutil/stdio.h"
#include "riscv/arch.h"

[[noreturn]] void panic(const char* error) {
    kputs("Kernel Panic!\n");
    kputs("Error Message: ");
    kputs(error);
    kputs("\n");

    halt();
}