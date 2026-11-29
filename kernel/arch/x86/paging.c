#include "paging.h"
#include "../../pages.h"

enum {
    PAGE_ENTRIES = 1024,
    PAGE_PRESENT = 1u << 0,
    PAGE_WRITABLE = 1u << 1,
    CR4_PAE = 1u << 5,
    CR0_WRITE_PROTECT = 1u << 16,
};

#define CR0_PAGING (UINT32_C(1) << 31)

extern char kernel_start[], kernel_writable_start[], kernel_end[];

_Alignas(PAGE_SIZE) static uint32_t page_directory[PAGE_ENTRIES];
_Alignas(PAGE_SIZE) static uint32_t kernel_page_table[PAGE_ENTRIES];

_Static_assert(sizeof(page_directory) == PAGE_SIZE, "Invalid x86 page directory size");

void x86_paging_init(void) {
    uintptr_t writable_start = (uintptr_t)kernel_writable_start;

    /* The linker keeps the entire kernel within directory entry zero. */
    for (uintptr_t address = (uintptr_t)kernel_start;
         address < (uintptr_t)kernel_end; address += PAGE_SIZE) {
        uint32_t flags = PAGE_PRESENT;
        if (address >= writable_start) {
            flags |= PAGE_WRITABLE;
        }
        kernel_page_table[address / PAGE_SIZE] = address | flags;
    }
    page_directory[0] = (uintptr_t)kernel_page_table | PAGE_PRESENT | PAGE_WRITABLE;

    uint32_t cr4;
    __asm__ volatile ("mov %%cr4, %0" : "=r"(cr4));
    cr4 &= ~CR4_PAE;
    __asm__ volatile ("mov %0, %%cr4" : : "r"(cr4) : "memory");
    __asm__ volatile ("mov %0, %%cr3" : : "r"((uintptr_t)page_directory) : "memory");

    uint32_t cr0;
    __asm__ volatile ("mov %%cr0, %0" : "=r"(cr0));
    cr0 |= CR0_PAGING | CR0_WRITE_PROTECT;
    __asm__ volatile ("mov %0, %%cr0" : : "r"(cr0) : "memory");
}
