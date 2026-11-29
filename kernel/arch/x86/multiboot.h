#ifndef VYAS_X86_MULTIBOOT_H
#define VYAS_X86_MULTIBOOT_H

#include <stdint.h>

void x86_multiboot_print_memory_map(uint32_t magic, uintptr_t info_address);

#endif
