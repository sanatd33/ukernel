#include <stdint.h>

#include "kutil/stdio.h"
#include "sbi.h"

void kputchar(char c) {
    sbi_call({
        .eid = SBI_DCN_EID,
        .fid = static_cast<uint64_t>(SBI_DCN_FID::DEBUG_CONSOLE_WRITE_BYTE),
        .args = {c},
    });
}