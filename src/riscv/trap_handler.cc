#include <stdint.h>

#include "kernel/panic.h"
#include "kutil/stdio.h"
#include "riscv/csr.h"

struct registers {
    uint64_t ra;
    uint64_t sp;
    uint64_t gp;
    uint64_t tp;
    uint64_t t0, t1, t2;
    uint64_t s0, s1;
    uint64_t a0, a1, a2, a3, a4, a5, a6, a7;
    uint64_t s2, s3, s4, s5, s6, s7, s8, s9, s10, s11;
    uint64_t t3, t4, t5, t6;
};

extern "C" void trap_handler(registers* trap_registers) {
    uint64_t scause = csr_read<CSR::SCAUSE>();
    uint64_t sepc = csr_read<CSR::SEPC>();
    uint64_t stval = csr_read<CSR::STVAL>();

    kprintf("Kernel Trap: scause=%p sepc=%p stval=%p\n", scause, sepc, stval);
    kprintf("ra=%p sp=%p\n", trap_registers->ra, trap_registers->sp);
    panic("Trap!");
}