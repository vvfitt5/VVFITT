# VVFITT OS

An independent educational operating-system project built from C, C++ and Assembly.

## Current milestones

1. **Bootable kernel** — Multiboot2 entry, VGA text output and serial diagnostics.
2. **Physical memory manager** — parses the Multiboot2 memory map and manages 4 KiB physical frames.
3. **Interrupt foundation** — installs a 256-entry IDT, remaps and masks the legacy PIC, and tests a software interrupt.

GitHub Actions builds a bootable ISO, starts it in QEMU, and checks the kernel's serial output.

Artifacts:
- `VVFITT-OS-ISO` — bootable ISO image.
- `VVFITT-OS-QEMU-LOG` — boot test diagnostics.

See [docs/BUILD.md](docs/BUILD.md) for details and limitations.
