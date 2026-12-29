#include "stdio.h"

#include <stddef.h>

#include "ecall.h"

void putchar(char c) {
    sbi_call({
        .eid = 1,
        .fid = 0,
        .args = {c},
    });
}

void printf(const char* str) {
    size_t offset = 0;
    while (str && *(str + offset) != '\0') {
        putchar(*(str + offset));
        offset++;
    }
}