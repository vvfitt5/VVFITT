# VVFITT OS

VVFITT OS is an educational independent 32-bit x86 operating-system kernel written in C++, C and Assembly.

## Current integrated baseline: 0.1.0-dev

- Multiboot2 boot path and kernel entry
- Physical 4 KiB frame allocator
- Fixed 64 KiB kernel heap with allocation and coalescing
- 256-entry IDT and remapped/masked legacy PIC
- PIT timer at approximately 100 Hz
- PS/2 keyboard scan-code translator and input ring buffer
- Scrolling VGA/serial console
- Interactive kernel shell
- Cooperative scheduler for kernel services
- QEMU boot and startup self-tests via GitHub Actions

## Shell

Commands: `help`, `about`, `version`, `clear`, `mem`, `heap`, `uptime`, `tasks`, `echo TEXT`, `selftest`.

## Build

Push to `main` or run the **Build VVFITT OS** workflow manually. A successful run uploads `VVFITT-OS-ISO` and `VVFITT-OS-QEMU-LOG`.

See [docs/BUILD.md](docs/BUILD.md) for build details and explicit limitations.
