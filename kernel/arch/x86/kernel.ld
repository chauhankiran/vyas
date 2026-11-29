ENTRY(_start)

SECTIONS
{
    . = 1M;
    .multiboot : { KEEP(*(.multiboot)) }
    .text : { *(.text .text.*) }
    .rodata : { *(.rodata .rodata.*) }
    .data ALIGN(4K) : { *(.data .data.*) }
    .bss ALIGN(4K) (NOLOAD) : { *(.bss .bss.*) *(COMMON) }
}
