#include "pages.h"

enum {
    PAGE_SHIFT = 12,
    PAGE_COUNT = 1 << (32 - PAGE_SHIFT),
    PAGES_PER_BYTE = 4,
    PAGE_FREE = 1,
    PAGE_ALLOCATED = 2,
};

static const uint64_t physical_limit = (uint64_t)PAGE_COUNT * PAGE_SIZE;
static uint8_t page_states[PAGE_COUNT / PAGES_PER_BYTE];
static uint32_t next_page;
static bool enabled;

static unsigned int page_state(uint32_t page) {
    unsigned int shift = (page % PAGES_PER_BYTE) * 2;
    return (page_states[page / PAGES_PER_BYTE] >> shift) & 3u;
}

static void set_page_state(uint32_t page, unsigned int state) {
    uint8_t *states = &page_states[page / PAGES_PER_BYTE];
    unsigned int shift = (page % PAGES_PER_BYTE) * 2;
    *states = (*states & ~(3u << shift)) | (state << shift);
}

static void set_range(uint64_t base, uint64_t length, bool available) {
    if (enabled || length == 0 || base >= physical_limit) {
        return;
    }

    uint64_t bytes_left = physical_limit - base;
    uint64_t end = base + (length < bytes_left ? length : bytes_left);

    // Available ranges contribute whole pages. Reservations remove any overlap.
    uint32_t first = (base + (available ? PAGE_SIZE - 1 : 0)) >> PAGE_SHIFT;
    uint32_t last = (end + (available ? 0 : PAGE_SIZE - 1)) >> PAGE_SHIFT;
    for (uint32_t page = first; page < last; ++page) {
        set_page_state(page, available ? PAGE_FREE : 0);
    }
}

void pages_add_ram(uint64_t base, uint64_t length) {
    set_range(base, length, true);
}

void pages_reserve(uint64_t base, uint64_t length) {
    set_range(base, length, false);
}

void pages_enable(void) {
    enabled = true;
}

uintptr_t page_alloc(void) {
    if (!enabled) {
        return 0;
    }

    for (; next_page < PAGE_COUNT; ++next_page) {
        if (page_state(next_page) == PAGE_FREE) {
            set_page_state(next_page, PAGE_ALLOCATED);
            return (uintptr_t)next_page++ << PAGE_SHIFT;
        }
    }

    return 0;
}

bool page_free(uintptr_t address) {
    uint32_t page = address >> PAGE_SHIFT;
    if (!enabled || (address & (PAGE_SIZE - 1)) || page_state(page) != PAGE_ALLOCATED) {
        return false;
    }

    set_page_state(page, PAGE_FREE);
    if (page < next_page) {
        next_page = page;
    }
    return true;
}
