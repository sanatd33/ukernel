#include "cstring.h"

#include <stddef.h>
#include <stdint.h>

extern "C" void* memset(void* dest, int c, size_t count) {
    uint8_t* start = (uint8_t*) dest;

    while (count > 0 && ((uintptr_t) start & 0x7) != 0) {
        *start = c;
        start++;
        count--;
    }

    uint64_t* vptr = (uint64_t*) start;
    uint64_t vreg = (uint8_t) c * 0x0101010101010101ULL;
    while (count >= 8) {
        *vptr = vreg;
        vptr++;
        count -= 8;
    }

    start = (uint8_t*) vptr;
    while (count > 0) {
        *start = c;
        start++;
        count--;
    }
    return dest;
}

extern "C" void* memcpy(void* dest, const void* src, size_t count) {
    char* cdest = (char*) dest;
    const char* csrc = (const char*) src;
    for (size_t i = 0; i < count; i++) {
        *(cdest + i) = *(csrc + i);
    }

    return dest;
}

extern "C" void* memmove(void* dest, const void* src, size_t count) {
    char* cdest = (char*) dest;
    const char* csrc = (const char*) src;
    if (cdest == csrc || count == 0) return dest;
    if (cdest > csrc && cdest < (csrc + count)) {
        for (size_t i = count - 1;; i--) {
            *(cdest + i) = *(csrc + i);
            if (i == 0) break;
        }
        return dest;
    } else
        return memcpy(dest, src, count);
}

extern "C" int memcmp(const void* lhs, const void* rhs, size_t count) {
    const unsigned char* clhs = (const unsigned char*) lhs;
    const unsigned char* crhs = (const unsigned char*) rhs;

    for (size_t i = 0; i < count; i++) {
        if (*(clhs + i) < *(crhs + i)) return -1;
        if (*(clhs + i) > *(crhs + i)) return 1;
    }
    return 0;
}

void* kmemset(void* dest, int c, size_t count) {
    return memset(dest, c, count);
}