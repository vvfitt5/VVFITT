# VVFITT OS

VVFITT OS is an educational independent 32-bit x86 operating-system kernel written in C++, C and Assembly.

## Current milestone: 0.2.0-arcade

- Multiboot2 boot path and kernel entry
- Physical 4 KiB frame allocator
- Fixed 64 KiB kernel heap with allocation and coalescing
- 256-entry IDT and remapped/masked legacy PIC
- PIT timer at approximately 100 Hz
- PS/2 keyboard scan-code translator and input ring buffer
- Scrolling VGA/serial console
- Interactive kernel shell
- Cooperative scheduler for kernel services
- Built-in VVFITT Arcade: number hunt, dice, coin flip and Matrix screen
- System status dashboard
- QEMU boot and startup self-tests via GitHub Actions

## Shell and arcade

Commands: `help`, `arcade`, `guess`, `dice`, `coin`, `matrix`, `status`, `about`, `version`, `clear`, `mem`, `heap`, `uptime`, `tasks`, `echo TEXT`, `selftest`.

### Play

- Type `arcade` to see the built-in game menu.
- Type `guess` to find a secret number from 1 to 50 in six attempts. Type `quit` to leave.
- Type `dice` to roll two dice.
- Type `coin` to flip a coin.
- Type `matrix` for the retro terminal display.
- Type `status` for the system dashboard.

## Build and download

Push to `main` or run the **Build VVFITT OS** workflow manually. A successful run uploads:

- `VVFITT-OS-ISO` — bootable ISO by itself.
- `VVFITT-OS-QEMU-LOG` — serial diagnostics from the CI boot test.
- `VVFITT-OS-Windows-QEMU` — a Windows x64 portable package containing the ISO, QEMU runtime, and a one-click launcher.

### Run on Windows without a USB drive

1. Open the successful **Build VVFITT OS** run in the repository's Actions tab.
2. Download the `VVFITT-OS-Windows-QEMU` artifact and extract the ZIP.
3. Keep the extracted folder structure intact.
4. Double-click `RUN-VVFITT.bat`.
5. QEMU starts the included ISO using BIOS mode and 128 MB of guest RAM. Click inside the VM and type `help` or `arcade`.

The Windows package uses QEMU software emulation. It does not install VVFITT OS or write to a physical disk. Follow the rules of any shared/public computer and do not bypass security or administrator restrictions.

See [docs/BUILD.md](docs/BUILD.md) for build details and explicit limitations.
