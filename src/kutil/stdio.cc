#include "stdio.h"

#include <stdarg.h>
#include <stddef.h>

#include "cstring.h"
#include "ecall.h"
#include "panic.h"

void kprintf(const char* format, ...) {
    va_list args;
    va_start(args, format);

    size_t offset = 0;
    while (format && *(format + offset) != '\0') {
        auto print_int = [](uint32_t x) {
            if (x == 0) {
                kputchar('0');
                return;
            }
            char buf[12];
            kmemset(buf, '\0', 12);

            char* ptr = buf + 10;
            while (x > 0) {
                *ptr = (x % 10) + '0';
                ptr--;
                x /= 10;
            }

            kprintf(ptr + 1);
        };

        if (*(format + offset) == '%') {
            char next = *(format + offset + 1);
            switch (next) {
                case 'd':
                case 'i': {
                    // signed decimal
                    int arg = va_arg(args, int);
                    if (arg < 0) {
                        kputchar('-');
                        arg *= -1;
                    }

                    print_int(arg);
                    break;
                }
                case 'u': {
                    // unsigned decimal
                    break;
                }
                case 'o': {
                    // unsigned octal
                    break;
                }
                case 'x': {
                    // unsigned hex
                    break;
                }
                case 'f': {
                    // decimal floating point
                    break;
                }
                case 'c': {
                    // character
                    break;
                }
                case 's': {
                    // string
                    break;
                }
                case 'p': {
                    // pointer
                    break;
                }
                case '%': {
                    kputchar('%');
                    break;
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
}