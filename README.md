# VVFITT OS

An independent educational operating-system project built from C, C++ and Assembly.

## Current milestones

1. **Bootable kernel skeleton** — Multiboot2 entry point, VGA text output and serial diagnostics.
2. **Physical memory manager** — parses the Multiboot2 memory map and manages 4 KiB physical frames with a bitmap. QEMU checks one allocate/free cycle.

## Build and test

GitHub Actions builds a bootable ISO, starts it in QEMU, and verifies expected kernel messages.
A successful workflow uploads:

- `VVFITT-OS-ISO` — bootable ISO image.
- `VVFITT-OS-QEMU-LOG` — serial boot diagnostics.

See [docs/BUILD.md](docs/BUILD.md) for details and limitations.
