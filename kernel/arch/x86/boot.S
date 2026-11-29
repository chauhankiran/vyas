.set MULTIBOOT_MAGIC, 0x1badb002
.set MULTIBOOT_FLAGS, 0x00000002

.section .multiboot, "a", @progbits
.balign 4
.long MULTIBOOT_MAGIC
.long MULTIBOOT_FLAGS
.long -(MULTIBOOT_MAGIC + MULTIBOOT_FLAGS)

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
