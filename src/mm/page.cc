#include "page.h"

#include <stdint.h>

#include "kernel/panic.h"
#include "kutil/cstring.h"
#include "kutil/stdio.h"

void init_pages() {
    kprintf("Stack Top: %p\n", &__STACK_TOP);
    kprintf("Stack Bottom: %p\n", STACK_BOTTOM);
    page_t* cur = reinterpret_cast<page_t*>(
        (reinterpret_cast<uintptr_t>(&__STACK_TOP) + sizeof(page_t)) &
        ~(sizeof(page_t) - 1));
    kmemset(cur, 0, STACK_BOTTOM - reinterpret_cast<uintptr_t>(cur));
    page_t* prev = nullptr;
    head = cur;
    while (reinterpret_cast<uintptr_t>(cur) < STACK_BOTTOM) {
        if (prev != nullptr) prev->next = cur;
        prev = cur;
        cur++;
    }
}

void* alloc_page() {
    if (!head) {
        panic("Out of Pages");
    }
    page_t* out = head;
    head = head->next;
    return out;
}

void free_page(void* data) {
    page_t* page = reinterpret_cast<page_t*>(data);
    page->next = head;
    head = page;
}