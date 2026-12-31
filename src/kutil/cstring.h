#pragma once
#include <stddef.h>

extern "C" void* memset(void* dest, int c, size_t count);
extern "C" void* memcpy(void* dest, const void* src, size_t count);
extern "C" void* memmove(void* dest, const void* src, size_t count);
extern "C" int memcmp(const void* lhs, const void* rhs, size_t count);

void* kmemset(void* dest, int c, size_t count);
