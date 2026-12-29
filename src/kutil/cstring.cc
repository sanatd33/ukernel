#include "cstring.h"

#include <stddef.h>
#include <stdint.h>

extern "C" void* memset(void* dest, int c, size_t size) {
    uint8_t* start = (uint8_t*) dest;

    while (size > 0 && ((uintptr_t) start & 0x7) != 0) {
        *start = c;
        start++;
        size--;
    }

    uint64_t* vptr = (uint64_t*) start;
    uint64_t vreg = (uint8_t) c * 0x0101010101010101ULL;
    while (size >= 8) {
        *vptr = vreg;
        vptr++;
        size -= 8;
    }

    start = (uint8_t*) vptr;
    while (size > 0) {
        *start = c;
        start++;
        size--;
    }
    return dest;
}