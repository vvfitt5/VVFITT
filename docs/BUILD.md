# Build and test VVFITT OS

## Current target

The early milestones target 32-bit x86 and the Multiboot2 boot protocol.
GRUB loads the freestanding C++ kernel and transfers control to its entry point.

## Source files

- `boot/boot.S`: Multiboot2 header, stack allocation and kernel entry.
- `kernel/main.cpp`: kernel entry, VGA terminal output, and subsystem integration.
- `kernel/memory.hpp`, `kernel/memory.cpp`: Multiboot2 memory-map parser and 4 KiB physical frame allocator.
- `kernel/interrupts.hpp`, `kernel/interrupts.cpp`: 256-entry IDT, PIC remapping, IRQ dispatch and software interrupt test.
- `kernel/interrupts.S`: x86 exception/interrupt entry stubs and common dispatcher.
- `kernel/timer.hpp`, `kernel/timer.cpp`: PIT channel 0 at approximately 100 Hz.
- `kernel/keyboard.hpp`, `kernel/keyboard.cpp`: basic PS/2 scan-code set 1 decoder and ring buffer.
- `linker.ld`: kernel memory layout and exported kernel boundaries.
- `iso/boot/grub/grub.cfg`: GRUB menu entry.
- `.github/workflows/build.yml`: builds an ISO and checks it in QEMU.

## Memory manager scope

The physical allocator manages 4 KiB frames within the first 1 GiB of physical
address space. It reads available RAM regions from the Multiboot2 memory map,
then reserves low memory, the kernel image and the Multiboot2 information block.
Paging, a kernel heap, memory protection and out-of-memory policies are not
implemented yet.

## Interrupt and device scope

The IDT contains 256 32-bit interrupt gates. The legacy PIC is remapped to
vectors 32-47. Only IRQ0 (PIT timer) and IRQ1 (PS/2 keyboard) are unmasked after
their drivers initialize. Other hardware IRQs remain masked.

The PIT runs at approximately 100 Hz and increments a tick counter in IRQ0.
The PS/2 keyboard driver handles common US scan-code set 1 keys, Shift and Caps
Lock, and places translated characters into a fixed-size ring buffer. The main
kernel loop reads that buffer and echoes received characters to VGA text memory.

QEMU's headless CI test verifies real PIT IRQ0 ticks and tests the keyboard
scan-code decoder using synthetic scan codes. It also initializes the PS/2
controller. It does **not** simulate a person physically typing into a visible
QEMU window; test actual keystrokes in a GUI-enabled virtual machine later.

A kernel-owned GDT, paging/virtual memory, a heap, task scheduler, storage,
filesystem, networking, and broader device support are not implemented yet.

## Build using GitHub Actions

1. Open the repository's Actions tab.
2. Select Build VVFITT OS.
3. Select Run workflow, or push a commit to main.
4. Wait for the workflow to finish successfully.
5. Download `VVFITT-OS-ISO` to obtain `VVFITT-OS.iso`.
6. Download `VVFITT-OS-QEMU-LOG` for boot diagnostics.

Test the ISO in QEMU before considering physical hardware. Do not install this
experimental kernel on a public or shared computer.
