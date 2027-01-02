#pragma once

#include <stddef.h>
#include <stdint.h>

extern char __STACK_TOP;
constexpr uintptr_t STACK_BOTTOM = 0x88000000;
constexpr size_t PAGE_SIZE = 4096;

struct page_t {
    page_t* next;
    uint8_t data[4088];
};
inline page_t* head;

void init_pages();
void* alloc_page();
void free_page(void* page);