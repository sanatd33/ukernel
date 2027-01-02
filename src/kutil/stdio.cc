#include "stdio.h"

#include <stdarg.h>
#include <stddef.h>
#include <stdint.h>

#include "cstring.h"
#include "kernel/panic.h"

namespace {
template <typename T, unsigned Base>
void print_num(T x) {
    if (x == 0) {
        kputchar('0');
        return;
    }

    constexpr size_t length = sizeof(T) * 8;

    char buf[length + 1];
    kmemset(buf, '\0', length + 1);

    char* ptr = buf + length - 1;
    while (x > 0) {
        char digit = (x % Base) + '0';
        if (digit > '9') digit += 'A' - '9' - 1;
        *ptr = digit;
        ptr--;
        x /= Base;
    }

    kputs(ptr + 1);
};
}  // namespace

void kputs(const char* format) {
    size_t offset = 0;
    while (format && *(format + offset) != '\0') {
        kputchar(*(format + offset));
        offset++;
    }
}

void kclear() { kprintf("\x1b[2J\x1b[3J\x1b[H"); }

void kprintf(const char* format, ...) {
    va_list args;
    va_start(args, format);

    size_t offset = 0;
    while (format && *(format + offset) != '\0') {
        if (*(format + offset) == '%') {
            char next = *(format + offset + 1);
            switch (next) {
                case '%': {
                    kputchar('%');
                    break;
                }
                case 'd':
                case 'i': {
                    // signed decimal
                    int32_t arg = va_arg(args, int32_t);
                    uint32_t uarg = arg;
                    if (arg < 0) {
                        kputchar('-');
                        uarg = 0u - (uint32_t) arg;
                    }

                    print_num<uint32_t, 10>(uarg);
                    break;
                }
                case 'u': {
                    // unsigned decimal
                    uint32_t arg = va_arg(args, uint32_t);
                    print_num<uint32_t, 10>(arg);
                    break;
                }
                case 'l': {
                    // unsigned long
                    uint64_t arg = va_arg(args, uint64_t);
                    print_num<uint64_t, 10>(arg);
                    break;
                }
                case 'p': {
                    // pointer
                    uint64_t arg = va_arg(args, uint64_t);
                    kputchar('0');
                    kputchar('x');
                    print_num<uint64_t, 16>(arg);
                    break;
                }
                case 'x': {
                    // unsigned hex
                    uint32_t arg = va_arg(args, uint32_t);
                    print_num<uint32_t, 16>(arg);
                    break;
                }
                case 'c': {
                    // character
                    unsigned char arg = (unsigned char) va_arg(args, int);
                    kputchar(arg);
                    break;
                }
                case 's': {
                    // string
                    const char* arg = va_arg(args, char*);
                    kputs(arg);
                    break;
                }
                case 'o': {
                    // unsigned octal
                    uint32_t arg = va_arg(args, uint32_t);
                    print_num<uint32_t, 8>(arg);
                    break;
                }
                case 'f': {
                    // decimal floating point
                }
                default: {
                    panic("Bad kprintf format");
                }
            };
            offset += 2;
            continue;
        }
        kputchar(*(format + offset));
        offset++;
    }

    va_end(args);
}