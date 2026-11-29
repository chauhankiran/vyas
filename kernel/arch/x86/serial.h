#ifndef VYAS_X86_SERIAL_H
#define VYAS_X86_SERIAL_H

#include <stdint.h>

void x86_serial_init(void);
void x86_serial_write(const char *text);

void x86_serial_write_hex(uint64_t value);

#endif
