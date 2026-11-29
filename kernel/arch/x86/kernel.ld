ENTRY(_start)

SECTIONS {
    . = 1M;
    kernel_start = .;
    .multiboot : { KEEP(*(.multiboot)) }
    .text : { *(.text .text.*) }
    .rodata : { *(.rodata .rodata.*) }
    .data ALIGN(4K) : { *(.data .data.*) }
    .bss ALIGN(4K) (NOLOAD) : { *(.bss .bss.*) *(COMMON) }
    kernel_end = .;
}
