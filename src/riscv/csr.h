#pragma once

#include <stdint.h>

enum class CSR { STVEC = 0x105, SEPC = 0x141, SCAUSE = 0x142, STVAL = 0x143 };

template <CSR csr>
inline uint64_t csr_read() {
    uint64_t csr_out;
    asm volatile("csrr %0, %1"
                 : "=r"(csr_out)
                 : "i"(static_cast<uint16_t>(csr)));
    return csr_out;
}

template <CSR csr>
inline void csr_write(uint64_t csr_in) {
    asm volatile("csrw %0, %1"
                 :
                 : "i"(static_cast<uint16_t>(csr)), "r"(csr_in));
}