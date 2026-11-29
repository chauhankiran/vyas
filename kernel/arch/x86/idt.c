#include "exceptions.h"
#include "segments.h"
#include "serial.h"

enum {
    EXCEPTION_COUNT = 32,
    INTERRUPT_GATE = 0x8e,
};

struct idt_gate {
    uint16_t offset_low;
    uint16_t selector;
    uint8_t reserved;
    uint8_t attributes;
    uint16_t offset_high;
};

struct __attribute__((packed)) idt_register {
    uint16_t limit;
    uint32_t base;
};

struct exception_frame {
    uint32_t vector;
    uint32_t error_code;
    uint32_t instruction_pointer;
};

_Static_assert(sizeof(struct idt_gate) == 8, "Invalid IDT gate size");
_Static_assert(sizeof(struct idt_register) == 6, "Invalid IDTR operand size");

extern void (*const x86_exception_stubs[EXCEPTION_COUNT])(void);
static struct idt_gate idt[EXCEPTION_COUNT];

void x86_exceptions_init(void) {
    for (unsigned int vector = 0; vector < EXCEPTION_COUNT; ++vector) {
        uintptr_t address = (uintptr_t)x86_exception_stubs[vector];
        idt[vector] = (struct idt_gate){
            .offset_low = address,
            .selector = X86_KERNEL_CODE_SELECTOR,
            .attributes = INTERRUPT_GATE,
            .offset_high = address >> 16,
        };
    }

    const struct idt_register descriptor = {
        .limit = sizeof(idt) - 1,
        .base = (uintptr_t)idt,
    };
    __asm__ volatile ("lidt %0" : : "m"(descriptor) : "memory");
}

_Noreturn void x86_exception_panic(const struct exception_frame *frame) {
    x86_serial_write("CPU exception vector=");
    x86_serial_write_hex(frame->vector);
    x86_serial_write(" error=");
    x86_serial_write_hex(frame->error_code);
    x86_serial_write(" eip=");
    x86_serial_write_hex(frame->instruction_pointer);
    if (frame->vector == 14) {
        uintptr_t fault_address;
        __asm__ volatile ("mov %%cr2, %0" : "=r"(fault_address));
        x86_serial_write(" cr2=");
        x86_serial_write_hex(fault_address);
    }
    x86_serial_write("\r\n");
    for (;;) {
        __asm__ volatile ("hlt");
    }
}
