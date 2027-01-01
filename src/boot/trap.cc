#include "trap.h"

#include <stdint.h>

#include "kutil/panic.h"
#include "kutil/stdio.h"

extern "C" [[gnu::naked, gnu::aligned(4)]] void trap() {
    asm volatile(
        "addi sp, sp, -256\n"
        "sd x1, 0(sp)\n"
        "sd x3, 16(sp)\n"
        "sd x4, 24(sp)\n"
        "sd x5, 32(sp)\n"
        "sd x6, 40(sp)\n"
        "sd x7, 48(sp)\n"
        "sd x8, 56(sp)\n"
        "sd x9, 64(sp)\n"
        "sd x10, 72(sp)\n"
        "sd x11, 80(sp)\n"
        "sd x12, 88(sp)\n"
        "sd x13, 96(sp)\n"
        "sd x14, 104(sp)\n"
        "sd x15, 112(sp)\n"
        "sd x16, 120(sp)\n"
        "sd x17, 128(sp)\n"
        "sd x18, 136(sp)\n"
        "sd x19, 144(sp)\n"
        "sd x20, 152(sp)\n"
        "sd x21, 160(sp)\n"
        "sd x22, 168(sp)\n"
        "sd x23, 176(sp)\n"
        "sd x24, 184(sp)\n"
        "sd x25, 192(sp)\n"
        "sd x26, 200(sp)\n"
        "sd x27, 208(sp)\n"
        "sd x28, 216(sp)\n"
        "sd x29, 224(sp)\n"
        "sd x30, 232(sp)\n"
        "sd x31, 240(sp)\n"
        "addi t0, sp, 256\n"
        "sd t0, 8(sp)\n"
        "mv a0, sp\n"
        "call trap_handler");
}

extern "C" void trap_handler(registers* trap_registers) {
    uint64_t scause, sepc, stval;
    asm volatile(
        "csrr %0, scause\n"
        "csrr %1, sepc\n"
        "csrr %2, stval\n"
        : "=r"(scause), "=r"(sepc), "=r"(stval));
    kprintf("Kernel Trap: scause=%p sepc=%p stval=%p\n", scause, sepc, stval);
    kprintf("ra=%p sp=%p\n", trap_registers->ra, trap_registers->sp);
    panic("Trap!");
}