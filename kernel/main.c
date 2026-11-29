#include "arch/x86/serial.h"

void kernel_main(void) {
    x86_serial_init();
    x86_serial_write("Vyas booted\r\n");
}
