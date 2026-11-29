#include "serial.h"

#include <stdint.h>

enum {
    COM1 = 0x3f8,
    UART_DATA = 0,
    UART_INTERRUPT_ENABLE = 1,
    UART_FIFO_CONTROL = 2,
    UART_LINE_CONTROL = 3,
    UART_LINE_STATUS = 5,
    UART_DIVISOR_ACCESS = 0x80,
    UART_8N1 = 0x03,
    UART_TRANSMIT_READY = 0x20,
};

static void port_write(uint16_t port, uint8_t value) {
    __asm__ volatile ("outb %0, %1" : : "a"(value), "Nd"(port));
}

static uint8_t port_read(uint16_t port) {
    uint8_t value;
    __asm__ volatile ("inb %1, %0" : "=a"(value) : "Nd"(port));
    return value;
}

void x86_serial_init(void) {
    port_write(COM1 + UART_LINE_CONTROL, UART_8N1);
    port_write(COM1 + UART_INTERRUPT_ENABLE, 0);
    port_write(COM1 + UART_LINE_CONTROL, UART_DIVISOR_ACCESS);
    port_write(COM1 + UART_DATA, 1);  /* 115200 baud divisor, low byte */
    port_write(COM1 + UART_INTERRUPT_ENABLE, 0);  /* Divisor high byte */
    port_write(COM1 + UART_LINE_CONTROL, UART_8N1);
    port_write(COM1 + UART_FIFO_CONTROL, 0);
}

void x86_serial_write(const char *text) {
    for (; *text; ++text) {
        while (!(port_read(COM1 + UART_LINE_STATUS) & UART_TRANSMIT_READY)) {
        }
        port_write(COM1 + UART_DATA, (uint8_t)*text);
    }
}
