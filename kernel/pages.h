#ifndef VYAS_PAGES_H
#define VYAS_PAGES_H

#include <stdbool.h>
#include <stdint.h>

enum { PAGE_SIZE = 4096 };

/* During boot, add available RAM before reserving ranges and enabling allocation. */
void pages_add_ram(uint64_t base, uint64_t length);
void pages_reserve(uint64_t base, uint64_t length);
void pages_enable(void);
/* Returns a physical address or zero when no page is available. */
uintptr_t page_alloc(void);
bool page_free(uintptr_t address);

#endif
