extern char __BSS_START, __BSS_END, __STACK_TOP;

extern "C" __attribute__((naked)) __attribute__((section(".text.boot"))) void boot() {
    asm volatile("la sp, __STACK_TOP\nj kernel_main");
}

extern "C" void kernel_main() {
    asm volatile ("wfi");

    while (1) {
        
    }
}