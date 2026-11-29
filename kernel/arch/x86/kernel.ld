ENTRY(_start)

SECTIONS {
    . = 1M;
    kernel_start = .;
    .multiboot : { KEEP(*(.multiboot)) }
    .text : { *(.text .text.*) }
    .rodata : { *(.rodata .rodata.*) }
    . = ALIGN(4K);
    kernel_writable_start = .;
    .data : { *(.data .data.*) }
    .bss ALIGN(4K) (NOLOAD) : { *(.bss .bss.*) *(COMMON) }
    kernel_end = .;
    ASSERT(kernel_end <= 4M, "Kernel exceeds the bootstrap page table")
}
