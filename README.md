# VVFITT OS

An independent educational operating-system project built from C, C++ and Assembly.

## Current milestones

1. **Bootable kernel** — Multiboot2 entry, VGA text output and serial diagnostics.
2. **Physical memory manager** — Multiboot2 memory-map parser and 4 KiB physical frame allocator.
3. **Interrupt foundation** — 256-entry IDT, PIC remapping, and software interrupt test.
4. **Basic devices** — PIT timer IRQ0, PS/2 keyboard IRQ1, scan-code translation, and a small keyboard input buffer.

GitHub Actions builds a bootable ISO, starts it in QEMU, and checks the kernel's serial output.

Artifacts:
- `VVFITT-OS-ISO` — bootable ISO image.
- `VVFITT-OS-QEMU-LOG` — boot test diagnostics.

See [docs/BUILD.md](docs/BUILD.md) for details and current limitations.
