# Build and test VVFITT OS

## Current target

The first milestones target **32-bit x86** and the **Multiboot2** boot protocol.
GRUB loads the freestanding C++ kernel and transfers control to its entry point.

## Source files

- `boot/boot.S`: Multiboot2 header, stack allocation and entry-point assembly.
- `kernel/main.cpp`: kernel entry point, VGA output and serial diagnostics.
- `kernel/memory.hpp`: physical frame allocator interface.
- `kernel/memory.cpp`: Multiboot2 memory map parser and 4 KiB physical frame allocator.
- `linker.ld`: kernel memory layout and exported kernel boundaries.
- `iso/boot/grub/grub.cfg`: GRUB menu entry.
- `.github/workflows/build.yml`: builds an ISO and boots it in QEMU.

## Physical memory manager: current scope

The allocator manages 4 KiB frames in the first 1 GiB of physical address space.
It reads available RAM regions from the Multiboot2 memory-map tag, then reserves
the first 1 MiB, the linked kernel image, and the Multiboot2 information block.
A static bitmap tracks used and free frames. The QEMU workflow checks that the
allocator initializes and that one frame can be allocated and returned.

This is an early physical-frame allocator, not a complete virtual-memory system.
Paging, heap allocation, memory protection, and out-of-memory policies are not
implemented yet.

## Build using GitHub Actions

1. Open the repository's **Actions** tab.
2. Select **Build VVFITT OS**.
3. Select **Run workflow**, or push a commit to `main`.
4. Wait for the workflow to complete successfully.
5. Download `VVFITT-OS-ISO` to obtain `VVFITT-OS.iso`.
6. Download `VVFITT-OS-QEMU-LOG` to inspect the boot diagnostics.

Test the ISO in QEMU before considering any physical hardware. Do not install
this experimental kernel on a public or shared computer.
