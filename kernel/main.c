#include "arch/x86/exceptions.h"
#include "arch/x86/multiboot.h"
#include "arch/x86/paging.h"
#include "arch/x86/serial.h"
#include "pages.h"

extern char kernel_end[];

static bool check_page_allocator(void) {
    uintptr_t first = page_alloc();
    uintptr_t second = page_alloc();
    if (first < (uintptr_t)kernel_end || second < (uintptr_t)kernel_end || first == second ||
        (first & (PAGE_SIZE - 1)) || (second & (PAGE_SIZE - 1)) ||
        page_free(first + 1) || page_free(0x100000) ||
        !page_free(first) || page_free(first)) {
        return false;
    }

    uintptr_t reused = page_alloc();
    return reused == first && page_free(reused) && page_free(second);
}

void kernel_main(uint32_t boot_magic, uintptr_t boot_info) {
    x86_serial_init();
    x86_exceptions_init();
    x86_serial_write("Vyas booted\r\n");
    if (x86_multiboot_init_pages(boot_magic, boot_info)) {
        x86_serial_write(check_page_allocator() ? "Page allocator check passed\r\n" :
                                                 "Page allocator check failed\r\n");
    }
    x86_paging_init();
    x86_serial_write("Paging enabled\r\n");

#ifdef VYAS_TEST_BREAKPOINT
    x86_serial_write("Triggering test breakpoint\r\n");
    __asm__ volatile ("int3");
#elif defined(VYAS_TEST_PAGE_FAULT)
    x86_serial_write("Reading unmapped address 0x1000\r\n");
    __asm__ volatile ("movl (%0), %%eax" : : "r"((uintptr_t)0x1000) : "eax", "memory");
    x86_serial_write("Page fault check failed\r\n");
#endif
}
