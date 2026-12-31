#pragma once
#include <stdint.h>

struct sbi_in {
    uint64_t eid;
    uint64_t fid;
    uint64_t args[6];
};

struct sbi_ret {
    uint64_t error;
    uint64_t value;
};

sbi_ret sbi_call(sbi_in in);
void kputchar(char c);
