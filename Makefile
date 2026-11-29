CC = gcc
LD = ld
QEMU ?= qemu-system-i386
CFLAGS := -std=c11 -Os -Wall -Wextra -Werror -ffreestanding \
          -fno-pie -fno-stack-protector -fno-asynchronous-unwind-tables

KERNEL_OBJECTS := build/boot.o build/serial.o build/multiboot.o build/pages.o \
                  build/exceptions.o build/idt.o build/paging.o
MAIN_HEADERS := kernel/pages.h kernel/arch/x86/serial.h kernel/arch/x86/multiboot.h \
                kernel/arch/x86/exceptions.h kernel/arch/x86/paging.h
LINKER_SCRIPT := kernel/arch/x86/kernel.ld
QEMU_FLAGS := -m 16M -display none -serial stdio -monitor none

.PHONY: all run run-breakpoint run-page-fault size clean
all: build/kernel.elf

build/kernel.elf: build/main.o $(KERNEL_OBJECTS) $(LINKER_SCRIPT)
	$(LD) -m elf_i386 -T $(LINKER_SCRIPT) -o $@ $(filter %.o,$^)

build/kernel-breakpoint.elf: build/main-breakpoint.o $(KERNEL_OBJECTS) $(LINKER_SCRIPT)
	$(LD) -m elf_i386 -T $(LINKER_SCRIPT) -o $@ $(filter %.o,$^)

build/kernel-page-fault.elf: build/main-page-fault.o $(KERNEL_OBJECTS) $(LINKER_SCRIPT)
	$(LD) -m elf_i386 -T $(LINKER_SCRIPT) -o $@ $(filter %.o,$^)

build/boot.o: kernel/arch/x86/boot.S kernel/arch/x86/segments.h | build
	$(CC) -m32 -c $< -o $@

build/exceptions.o: kernel/arch/x86/exceptions.S | build
	$(CC) -m32 -c $< -o $@

build/idt.o: kernel/arch/x86/idt.c kernel/arch/x86/exceptions.h kernel/arch/x86/segments.h kernel/arch/x86/serial.h | build
	$(CC) -m32 $(CFLAGS) -c $< -o $@

build/main.o: kernel/main.c $(MAIN_HEADERS) | build
	$(CC) -m32 $(CFLAGS) -c $< -o $@

build/main-breakpoint.o: kernel/main.c $(MAIN_HEADERS) | build
	$(CC) -m32 $(CFLAGS) -DVYAS_TEST_BREAKPOINT -c $< -o $@

build/main-page-fault.o: kernel/main.c $(MAIN_HEADERS) | build
	$(CC) -m32 $(CFLAGS) -DVYAS_TEST_PAGE_FAULT -c $< -o $@

build/paging.o: kernel/arch/x86/paging.c kernel/arch/x86/paging.h kernel/pages.h | build
	$(CC) -m32 $(CFLAGS) -c $< -o $@

build/serial.o: kernel/arch/x86/serial.c kernel/arch/x86/serial.h | build
	$(CC) -m32 $(CFLAGS) -c $< -o $@

build/multiboot.o: kernel/arch/x86/multiboot.c kernel/arch/x86/multiboot.h kernel/arch/x86/serial.h kernel/pages.h | build
	$(CC) -m32 $(CFLAGS) -c $< -o $@

build/pages.o: kernel/pages.c kernel/pages.h | build
	$(CC) -m32 $(CFLAGS) -c $< -o $@

build:
	mkdir -p $@

run: build/kernel.elf
	$(QEMU) $(QEMU_FLAGS) -kernel $<

run-breakpoint: build/kernel-breakpoint.elf
	$(QEMU) $(QEMU_FLAGS) -kernel $<

run-page-fault: build/kernel-page-fault.elf
	$(QEMU) $(QEMU_FLAGS) -kernel $<

size: build/kernel.elf
	size $<

clean:
	rm -rf build
