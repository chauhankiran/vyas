# Vyas

Vyas is a mobile OS project written in C. It aims for a touch-first experience with user-selectable themes, icon packs, launchers, and app sources. The kernel and core services are built from scratch.

## Milestone 1 · Boot a C kernel

The development target is an emulated 32-bit x86 PC. It needs GNU Make, GCC with x86 32-bit code generation, GNU binutils, and QEMU with `qemu-system-i386`. The kernel links without a host C library.

```sh
make
make run
```

The kernel prints `Vyas booted` to the terminal and halts. Press Ctrl+C to exit QEMU. `make size` shows the linked sections, including the stack in BSS. `wc -c < build/kernel.elf` measures the ELF on disk. The QEMU launch config assigns 16 MiB of guest RAM.

QEMU loads the ELF through the [Multiboot protocol](https://www.gnu.org/software/grub/manual/multiboot/multiboot.pdf). The linker script places the boot header early in the file. The assembly entry point sets up the stack and calls C. The C entry point initializes the serial port and prints the boot message.

## Development sequence

1. Boot and serial output in QEMU.
2. Read the boot memory map, reserve occupied regions, and verify physical page allocation.
3. Add exception handling, virtual memory, and a userspace process with a minimal system call interface.
4. Bring up an AArch64 virtual target, then select a handheld with a documented boot path and hardware interfaces.
5. Add storage, a compositor, touch input, and a launcher. Add networking, audio, and power management in separate milestones.
6. Run isolated apps and expose APIs for installed apps, themes, icons, and launcher selection.

Lua is the initial candidate for app scripting. A native C SDK could use managed handles and explicit ownership rules for OS resources. Native C code still needs process isolation because handle management does not make arbitrary C memory accesses safe. App ABI and licensing decisions remain open.
