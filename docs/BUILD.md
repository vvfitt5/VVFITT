# VVFITT OS 0.1 - build and test

## Current platform

- 32-bit x86 protected-mode kernel
- GRUB with Multiboot2 boot protocol
- VGA text console and COM1 serial diagnostics
- QEMU system test in GitHub Actions

## Integrated kernel modules

- `boot/boot.S`: Multiboot2 entry point and initial stack.
- `kernel/main.cpp`: startup, subsystem initialization and kernel event loop.
- `kernel/memory.cpp`: 4 KiB physical frame bitmap allocator using the Multiboot2 memory map. It currently manages the first 1 GiB of physical address space.
- `kernel/heap.cpp`: fixed 64 KiB kernel heap with aligned first-fit allocation, free, splitting and adjacent-block coalescing.
- `kernel/interrupts.cpp` and `kernel/interrupts.S`: 256-entry IDT, interrupt stubs, PIC remapping, IRQ dispatch and software interrupt test.
- `kernel/timer.cpp`: PIT channel 0 at approximately 100 Hz.
- `kernel/keyboard.cpp`: basic PS/2 set-1 scan-code translation and ring buffer.
- `kernel/tasks.cpp`: cooperative scheduler for short kernel services such as uptime and heartbeat.
- `kernel/console.cpp`: scrolling VGA text console mirrored to COM1 serial.
- `kernel/shell.cpp`: interactive command shell.
- `.github/workflows/build.yml`: builds an ISO, boots it in QEMU and checks serial diagnostics.

## Shell commands

- `help` — list commands.
- `about` — system information.
- `version` — kernel version.
- `clear` — clear the screen.
- `mem` — physical memory availability.
- `heap` — free kernel heap bytes.
- `uptime` — system uptime.
- `tasks` — cooperative kernel service statistics.
- `echo TEXT` — print text.
- `selftest` — run heap allocation/free checks.

## Important scope limits

This is an educational kernel milestone, not a desktop-ready or secure multi-user operating system.

The scheduler is cooperative and only runs kernel services. It does not switch CPU contexts or provide user processes, privilege isolation, or preemption. There is no kernel-owned GDT yet; the initial code segment is inherited from GRUB. Physical memory frames are tracked, but paging/virtual memory and a general-purpose page mapper are not yet implemented.

The heap is a fixed 64 KiB region and cannot grow. The keyboard driver handles common PS/2 scan-code set 1 keys; physical keyboard input should be tested in a GUI-enabled QEMU session. CI checks the scan-code translator with test input and verifies real PIT timer IRQs. No disk driver, persistent filesystem, network stack, TCP/IP, graphical desktop, user accounts, package manager, or update/backup system is included yet.

## Build

GitHub Actions compiles the kernel, validates the Multiboot2 header, creates `VVFITT-OS.iso`, boots it in QEMU and checks subsystem self-tests. Download the `VVFITT-OS-ISO` artifact from the successful run.

Always test in QEMU first. Do not install this experimental kernel on a shared/public computer or overwrite a computer's boot drive.
