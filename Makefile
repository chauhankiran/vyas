CC = gcc
LD = ld
QEMU ?= qemu-system-i386
CFLAGS := -std=c11 -Os -Wall -Wextra -Werror -ffreestanding \
          -fno-pie -fno-stack-protector -fno-asynchronous-unwind-tables

.PHONY: all run size clean
all: build/kernel.elf

build/kernel.elf: build/boot.o build/main.o build/serial.o build/multiboot.o build/pages.o kernel/arch/x86/kernel.ld
	$(LD) -m elf_i386 -T kernel/arch/x86/kernel.ld -o $@ $(filter %.o,$^)

build/boot.o: kernel/arch/x86/boot.S | build
	$(CC) -m32 -c $< -o $@

build/main.o: kernel/main.c kernel/pages.h kernel/arch/x86/serial.h kernel/arch/x86/multiboot.h | build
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
	$(QEMU) -m 16M -display none -serial stdio -monitor none -kernel $<

size: build/kernel.elf
	size $<

clean:
	rm -rf build
