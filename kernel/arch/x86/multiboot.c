#include "multiboot.h"
#include "serial.h"

enum {
    MULTIBOOT_BOOT_MAGIC = 0x2badb002,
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

static void print_hex(uint64_t value) {
    static const char digits[] = "0123456789abcdef";
    char text[19] = "0x";

    for (unsigned int i = 18; i > 2; --i) {
        text[i - 1] = digits[value & 0xf];
        value >>= 4;
    }

    x86_serial_write(text);
}

void x86_multiboot_print_memory_map(uint32_t magic, uintptr_t info_address) {
    if (magic != MULTIBOOT_BOOT_MAGIC || info_address == 0) {
        x86_serial_write("Invalid Multiboot handoff\r\n");
        return;
    }

    const struct multiboot_info *info = (const void *)info_address;
    if (!(info->flags & MULTIBOOT_INFO_MEMORY_MAP)) {
        x86_serial_write("Multiboot memory map unavailable\r\n");
        return;
    }

    uintptr_t address = info->mmap_addr;
    uint32_t remaining = info->mmap_length;
    if (address == 0 || remaining == 0 || remaining > UINTPTR_MAX - address) {
        x86_serial_write("Invalid Multiboot memory map bounds\r\n");
        return;
    }

    x86_serial_write("Physical memory map (base, length in bytes, type)\r\n");
    while (remaining >= sizeof(struct multiboot_memory_entry)) {
        const struct multiboot_memory_entry *entry = (const void *)address;
        uint32_t payload = entry->size;
        if (payload < sizeof(*entry) - sizeof(entry->size) ||
            payload > remaining - sizeof(entry->size)) {
            break;
        }

        x86_serial_write("  ");
        print_hex(entry->base);
        x86_serial_write("  ");
        print_hex(entry->length);
        x86_serial_write("  ");
        print_hex(entry->type);
        if (entry->type == MULTIBOOT_MEMORY_AVAILABLE) {
            x86_serial_write("  available RAM");
        }
        x86_serial_write("\r\n");

        // The size field excludes itself. Entries may include extra data.
        uint32_t entry_bytes = payload + sizeof(entry->size);
        address += entry_bytes;
        remaining -= entry_bytes;
    }

    if (remaining != 0) {
        x86_serial_write("Malformed Multiboot memory map entry\r\n");
    }
}
