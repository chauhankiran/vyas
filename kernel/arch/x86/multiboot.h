#ifndef VYAS_X86_MULTIBOOT_H
#define VYAS_X86_MULTIBOOT_H

#include <stdbool.h>
#include <stdint.h>

bool x86_multiboot_init_pages(uint32_t magic, uintptr_t info_address);

#endif
