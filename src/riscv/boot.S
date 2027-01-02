.section .text.boot
.global boot
boot:
    la sp, __STACK_TOP
    j kernel_main