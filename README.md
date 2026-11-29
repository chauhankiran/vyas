# Vyas

Vyas is a mobile OS project written in C. It aims for a touch-first experience with user-selectable themes, icon packs, launchers, and app sources. The kernel and core services are built from scratch.

## Milestone 1 · Boot a C kernel

The development target is an emulated 32-bit x86 PC. It needs GNU Make, GCC with x86 32-bit code generation, GNU binutils, and QEMU with `qemu-system-i386`. The kernel links without a host C library.

```sh
make
make run
```

The kernel prints `Vyas booted` and the physical memory map to the terminal, then halts. Press Ctrl+C to exit QEMU. `make size` shows the linked sections, including the stack in BSS. `wc -c < build/kernel.elf` measures the ELF on disk. The QEMU launch config assigns 16 MiB of guest RAM.

QEMU loads the ELF through the [Multiboot protocol](https://www.gnu.org/software/grub/manual/multiboot/multiboot.pdf). The linker script places the boot header early in the file. The assembly entry point sets up the stack and calls C. The C entry point initializes the serial port and prints the boot message.

## Milestone 2 · Inspect physical memory

At entry, Multiboot supplies the boot magic in EAX and the boot information address in EBX. The assembly entry point passes both to C. The parser checks for the memory map flag and walks the variable-length records, checking each record against the reported map length. Serial output shows each range's starting physical address, byte length, and Multiboot type in hexadecimal. Type 1 is firmware-reported available RAM. The kernel and live boot data may occupy pages within those ranges.

Use `make run` to see the map with 16 MiB of guest RAM. To compare it with 32 MiB, run:

```sh
qemu-system-i386 -m 32M -display none -serial stdio -monitor none -kernel build/kernel.elf
```

### Allocate physical pages

The allocator tracks 4 KiB pages below 4 GiB using two bits per page, for 256 KiB of zero-initialized storage. Startup adds whole pages from available RAM ranges, then removes every page touched by reserved ranges. It also reserves the first MiB, the linked kernel image including its stack and allocator state, and the Multiboot information and map. Booting with Multiboot modules currently leaves the allocator disabled.

On a successful boot, the serial log includes `Page allocator check passed`. The check allocates two distinct aligned pages beyond the kernel image, verifies that reserved, unaligned, and duplicate frees are rejected, and confirms that a released page can be allocated again.

## Milestone 3 · Report CPU exceptions

Startup loads a kernel-owned Global Descriptor Table (GDT). After serial initialization, C installs an Interrupt Descriptor Table (IDT) for CPU vectors 0–31. Assembly stubs give C a consistent stack layout for exceptions with and without CPU error codes. The handler prints the vector, error code, and saved instruction pointer, then halts. Page faults also report the fault address from CR2. [Intel architecture manual](https://cdrdv2-public.intel.com/843820/325462-sdm-vol-1-2abcd-3abcd-4-1.pdf)

Run `make run-breakpoint` to boot a separate test image that executes `int3`. The serial log should show `CPU exception vector=0x0000000000000003 error=0x0000000000000000` followed by the saved `eip`. Press Ctrl+C to exit QEMU. External hardware interrupts stay disabled for this checkpoint.

### Enable paging

After reading the boot information, the kernel installs a 4 KiB page directory and a 4 KiB page table. The initial mapping covers the linked kernel image at the same virtual and physical addresses. Code and read-only data are write-protected, and the stack and writable data remain writable. The linker checks that the image fits within the first 4 MiB covered by this page table. [Intel system programming guide](https://cdrdv2-public.intel.com/843856/253668-sdm-vol-3a-dec-24.pdf)

`make run` prints `Paging enabled`. `make run-page-fault` boots a separate image that then attempts a read at unmapped address `0x1000`. Expect vector `0x000000000000000e`, error code zero for a supervisor read of a non-present page, and `cr2=0x0000000000001000`. Press Ctrl+C to exit QEMU.

The allocator still returns physical addresses. Accessing newly allocated pages will require adding virtual mappings for them.

## Development sequence

1. Boot and serial output in QEMU.
2. Read the boot memory map, reserve occupied regions, and verify physical page allocation.
3. Add exception handling, virtual memory, and a userspace process with a minimal system call interface.
4. Bring up an AArch64 virtual target, then select a handheld with a documented boot path and hardware interfaces.
5. Add storage, a compositor, touch input, and a launcher. Add networking, audio, and power management in separate milestones.
6. Run isolated apps and expose APIs for installed apps, themes, icons, and launcher selection.

Lua is the initial candidate for app scripting. A native C SDK could use managed handles and explicit ownership rules for OS resources. Native C code still needs process isolation because handle management does not make arbitrary C memory accesses safe. App ABI and licensing decisions remain open.
