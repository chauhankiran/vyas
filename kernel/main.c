#include "arch/x86/multiboot.h"
#include "arch/x86/serial.h"

void kernel_main(uint32_t boot_magic, uintptr_t boot_info) {
    x86_serial_init();
    x86_serial_write("Vyas booted\r\n");
    x86_multiboot_print_memory_map(boot_magic, boot_info);
}
