ENTRY(boot)

SECTIONS {
    . = 0x80200000;

    .text.boot : {
        *(.text.boot)
    }
    
    .text : {
        *(.text)
        *(.text.*)
    }

    .rodata : {
        *(.rodata)
        *(.rodata.*)
        *(.srodata)
        *(.srodata.*)
        
    }

    .data : {
        *(.data)
        *(.data.*)
        *(.sdata)
        *(.sdata.*)
    }

    .bss : {
        . = ALIGN(8);
        __BSS_START = .;
        *(.bss)
        *(.bss.*)
        *(.sbss)
        *(.sbss.*)
        *(COMMON)
        . = ALIGN(8);
        __BSS_END = .;
    }

    . = ALIGN(16) + 0x4000;
    __STACK_TOP = .;
}