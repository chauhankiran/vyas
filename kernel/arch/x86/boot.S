#include "segments.h"

.set MULTIBOOT_MAGIC, 0x1badb002
.set MULTIBOOT_FLAGS, 0x00000002

.section .multiboot, "a", @progbits
.balign 4
.long MULTIBOOT_MAGIC
.long MULTIBOOT_FLAGS
.long -(MULTIBOOT_MAGIC + MULTIBOOT_FLAGS)

.section .rodata, "a", @progbits
.balign 8
gdt:
.quad 0
.quad 0x00cf9b000000ffff  /* Flat 32-bit kernel code, accessed */
.quad 0x00cf93000000ffff  /* Flat 32-bit kernel data, accessed */
gdt_end:
gdt_descriptor:
.word gdt_end - gdt - 1
.long gdt

.section .bss, "aw", @nobits
.balign 16
stack_bottom:
.skip 4096
stack_top:

.section .text, "ax", @progbits
.code32
.global _start
.type _start, @function
_start:
    cli
    cld
    lgdt gdt_descriptor
    ljmp $X86_KERNEL_CODE_SELECTOR, $reload_segments

reload_segments:
    mov $X86_KERNEL_DATA_SELECTOR, %cx
    mov %cx, %ds
    mov %cx, %es
    mov %cx, %fs
    mov %cx, %gs
    mov %cx, %ss
    mov $stack_top, %esp
    /* Keep the stack 16-byte aligned at the call site. */
    sub $8, %esp
    push %ebx    /* Multiboot information address */
    push %eax    /* Multiboot boot magic */
    call kernel_main

halt:
    hlt
    jmp halt
.size _start, . - _start

.section .note.GNU-stack, "", @progbits
