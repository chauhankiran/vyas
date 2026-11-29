.section .text, "ax", @progbits
.code32

.macro exception_stub vector
exception_\vector:
    /* These vectors already have an error code pushed by the CPU. */
    .if !(\vector == 8 || (\vector >= 10 && \vector <= 14) || \vector == 17 || \vector == 21 || \vector == 29 || \vector == 30)
        pushl $0
    .endif
    pushl $\vector
    jmp exception_common
.endm

.irp vector,0,1,2,3,4,5,6,7,8,9,10,11,12,13,14,15,16,17,18,19,20,21,22,23,24,25,26,27,28,29,30,31
    exception_stub \vector
.endr

exception_common:
    cld
    mov %esp, %eax
    and $-16, %esp
    sub $12, %esp
    push %eax
    call x86_exception_panic

.section .rodata, "a", @progbits
.balign 4
.global x86_exception_stubs
x86_exception_stubs:
.irp vector,0,1,2,3,4,5,6,7,8,9,10,11,12,13,14,15,16,17,18,19,20,21,22,23,24,25,26,27,28,29,30,31
    .long exception_\vector
.endr

.section .note.GNU-stack, "", @progbits
