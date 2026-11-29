#include "multiboot.h"
#include "serial.h"
#include "../../pages.h"

enum {
    MULTIBOOT_BOOT_MAGIC = 0x2badb002,
    MULTIBOOT_INFO_MODULES = 1 << 3,
    MULTIBOOT_INFO_BYTES = 116,
    MULTIBOOT_INFO_MEMORY_MAP = 1 << 6,
    MULTIBOOT_MEMORY_AVAILABLE = 1,
};

struct multiboot_info {
    uint32_t flags;
    uint32_t mem_lower;
    uint32_t mem_upper;
    uint32_t boot_device;
    uint32_t cmdline;
    uint32_t mods_count;
    uint32_t mods_addr;
    uint32_t symbols[4];
    uint32_t mmap_length;
    uint32_t mmap_addr;
};

struct __attribute__((packed)) multiboot_memory_entry {
    uint32_t size;
    uint64_t base;
    uint64_t length;
    uint32_t type;
};

extern char kernel_start[], kernel_end[];

static void print_hex(uint64_t value) {
    static const char digits[] = "0123456789abcdef";
    char text[19] = "0x";

    for (unsigned int i = 18; i > 2; --i) {
        text[i - 1] = digits[value & 0xf];
        value >>= 4;
    }

    x86_serial_write(text);
}

static bool read_memory_map(uintptr_t address, uint32_t remaining, bool available_pass) {
    while (remaining >= sizeof(struct multiboot_memory_entry)) {
        const struct multiboot_memory_entry *entry = (const void *)address;
        uint32_t payload = entry->size;
        if (payload < sizeof(*entry) - sizeof(entry->size) ||
            payload > remaining - sizeof(entry->size)) {
            return false;
        }

        bool available = entry->type == MULTIBOOT_MEMORY_AVAILABLE;
        if (available_pass) {
            x86_serial_write("  ");
            print_hex(entry->base);
            x86_serial_write("  ");
            print_hex(entry->length);
            x86_serial_write("  ");
            print_hex(entry->type);
            if (available) {
                x86_serial_write("  available RAM");
                pages_add_ram(entry->base, entry->length);
            }
            x86_serial_write("\r\n");
        } else if (!available) {
            pages_reserve(entry->base, entry->length);
        }

        // The size field excludes itself. Entries may include extra data.
        uint32_t entry_bytes = payload + sizeof(entry->size);
        address += entry_bytes;
        remaining -= entry_bytes;
    }

    return remaining == 0;
}

bool x86_multiboot_init_pages(uint32_t magic, uintptr_t info_address) {
    if (magic != MULTIBOOT_BOOT_MAGIC || info_address == 0 ||
        info_address > UINTPTR_MAX - (MULTIBOOT_INFO_BYTES - 1)) {
        x86_serial_write("Invalid Multiboot handoff\r\n");
        return false;
    }

    const struct multiboot_info *info = (const void *)info_address;
    if (!(info->flags & MULTIBOOT_INFO_MEMORY_MAP)) {
        x86_serial_write("Multiboot memory map unavailable\r\n");
        return false;
    }

    uintptr_t address = info->mmap_addr;
    uint32_t length = info->mmap_length;
    if (address == 0 || length == 0 || length > UINTPTR_MAX - address) {
        x86_serial_write("Invalid Multiboot memory map bounds\r\n");
        return false;
    }

    x86_serial_write("Physical memory map (base, length in bytes, type)\r\n");
    if (!read_memory_map(address, length, true) ||
        !read_memory_map(address, length, false)) {
        x86_serial_write("Malformed Multiboot memory map entry\r\n");
        return false;
    }

    if ((info->flags & MULTIBOOT_INFO_MODULES) && info->mods_count != 0) {
        x86_serial_write("Multiboot modules prevent allocator initialization\r\n");
        return false;
    }

    pages_reserve(0, 0x100000);
    pages_reserve((uintptr_t)kernel_start, (uintptr_t)kernel_end - (uintptr_t)kernel_start);
    pages_reserve(info_address, MULTIBOOT_INFO_BYTES);
    pages_reserve(address, length);
    pages_enable();
    return true;
}
