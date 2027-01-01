# VVFITT OS 0.2 - build, test and arcade

## Current platform

- 32-bit x86 protected-mode kernel
- GRUB with Multiboot2 boot protocol
- VGA text console and COM1 serial diagnostics
- Interactive kernel shell and built-in arcade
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
- `kernel/console.cpp`: scrolling VGA text console mirrored to COM1.
- `kernel/shell.cpp`: interactive kernel shell, system dashboard and VVFITT Arcade mini-games.
- `.github/workflows/build.yml`: builds an ISO, boots it in QEMU, checks serial diagnostics, and packages a Windows x64 QEMU runner.

## Shell and arcade commands

- `help` — list all commands.
- `arcade` / `games` — show the built-in arcade menu.
- `guess` — number hunt: guess a number from 1 to 50 in six attempts; enter `quit` to exit.
- `dice` — roll two six-sided dice.
- `coin` — flip heads or tails.
- `matrix` — show a retro Matrix-style terminal screen.
- `status` — show kernel version, memory, heap, uptime, timer ticks and cooperative service counters.
- `about` — system information.
- `version` — kernel version.
- `clear` — clear the screen.
- `mem` — physical memory availability.
- `heap` — free kernel heap bytes.
- `uptime` — system uptime.
- `tasks` — cooperative kernel service statistics.
- `echo TEXT` — print text.
- `selftest` — run heap and shell parser checks.

The mini-game pseudo-random generator is for entertainment only and is not cryptographically secure.

## Windows portable QEMU package

The **Build VVFITT OS** workflow creates a separate `VVFITT-OS-Windows-QEMU` artifact after the ISO has passed its CI boot checks.

The ZIP contains:
- `VVFITT-OS.iso` — the tested VVFITT boot image.
- `qemu/` — Windows x64 QEMU runtime files from the pinned upstream QEMU Portable project revision.
- `RUN-VVFITT.bat` — starts QEMU with the ISO as a virtual CD-ROM, BIOS boot, 128 MB guest RAM, and software emulation.
- `README-WINDOWS.txt` and third-party license notices.

To run it, download and extract the complete ZIP, keep its folder structure intact, then double-click `RUN-VVFITT.bat`. No USB drive or QEMU installation is needed. This artifact is a portable runtime package, not a Windows installer. It launches VVFITT only inside QEMU and does not target a physical drive.

## Important scope limits

This is an educational kernel milestone, not a desktop-ready or secure multi-user operating system.

The scheduler is cooperative and only runs kernel services. It does not switch CPU contexts or provide user processes, privilege isolation, or preemption. There is no kernel-owned GDT yet; the initial code segment is inherited from GRUB. Physical memory frames are tracked, but paging/virtual memory and a general-purpose page mapper are not yet implemented.

The heap is a fixed 64 KiB region and cannot grow. The keyboard driver handles common PS/2 scan-code set 1 keys; physical keyboard input should be tested in a GUI-enabled QEMU session. CI checks the scan-code translator with test input and verifies real PIT timer IRQs. No disk driver, persistent filesystem, network stack, TCP/IP, graphical desktop, user accounts, package manager, or update/backup system is included yet.

## Build

GitHub Actions compiles the kernel, validates the Multiboot2 header, creates `VVFITT-OS.iso`, boots it in Linux QEMU and checks startup self-tests. The Windows packaging job then builds the portable x64 runner using a pinned upstream QEMU runtime revision.

Always test in QEMU first. Do not install this experimental kernel on a shared/public computer or overwrite a computer's boot drive.
