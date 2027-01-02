#pragma once
#include <stdint.h>

constexpr uint64_t SBI_DCN_EID = 0x4442434E;

enum class SBI_DCN_FID {
    DEBUG_CONSOLE_WRITE = 0,
    DEBUG_CONSOLE_READ = 1,
    DEBUG_CONSOLE_WRITE_BYTE = 2
};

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