#include "ecall.h"

#include <stdint.h>

sbi_ret sbi_call(sbi_in in) {
    register uint64_t a0 asm("a0") = in.args[0];
    register uint64_t a1 asm("a1") = in.args[1];
    register uint64_t a2 asm("a2") = in.args[2];
    register uint64_t a3 asm("a3") = in.args[3];
    register uint64_t a4 asm("a4") = in.args[4];
    register uint64_t a5 asm("a5") = in.args[5];
    register uint64_t a6 asm("a6") = in.fid;
    register uint64_t a7 asm("a7") = in.eid;

    asm volatile("ecall"
                 : "+r"(a0), "+r"(a1)
                 : "r"(a2), "r"(a3), "r"(a4), "r"(a5), "r"(a6), "r"(a7)
                 : "memory");

    return {.error = a0, .value = a1};
}

void kputchar(char c) {
    sbi_call({
        .eid = 1,
        .fid = 0,
        .args = {c},
    });
}