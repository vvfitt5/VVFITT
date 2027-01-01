# VVFITT OS

An independent educational operating-system project built from C, C++ and Assembly.

## Current milestone: first bootable kernel

VVFITT OS currently targets **32-bit x86** and the **Multiboot2** boot protocol.
GRUB loads the freestanding C++ kernel, which writes a startup message to the VGA text buffer.

### Source layout

- `boot/boot.S` — Multiboot2 header, stack setup and kernel entry.
- `kernel/main.cpp` — freestanding C++ kernel entry and VGA text output.
- `linker.ld` — kernel memory layout.
- `iso/boot/grub/grub.cfg` — GRUB menu entry.
- `.github/workflows/build.yml` — CI build that creates a bootable ISO.
- `docs/BUILD.md` — build instructions and current limitations.

### Build

Push to `main`, or start the **Build VVFITT OS** workflow manually from the Actions tab.
A successful workflow uploads an artifact named `VVFITT-OS-ISO`; download and unzip it to obtain `VVFITT-OS.iso`.

Test the ISO in QEMU first. Do not install this experimental kernel on a shared or production computer.

### Roadmap

1. Bootable kernel skeleton (current).
2. Framebuffer / terminal output.
3. Parse the Multiboot2 memory map.
4. Set up a GDT, IDT and interrupt handlers.
5. Physical and virtual memory management.
6. Keyboard input, storage and filesystem.
7. Networking and security services.
