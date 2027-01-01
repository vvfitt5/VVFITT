# VVFITT OS

VVFITT OS is an experimental independent 32-bit x86 operating-system kernel written in C++, C and Assembly.

## Current milestone: 0.4.0-storage-preview

The current build includes a real Multiboot2 linear framebuffer desktop preview:

- Multiboot2 boot path with a requested 800x600x32 framebuffer
- Framebuffer drawing primitives and a compact built-in bitmap font
- Desktop home screen with app cards and a bottom dock
- Windowed Terminal, Arcade, System Monitor, About, File Manager and Task Manager apps
- PS/2 keyboard input and PS/2 mouse pointer/click handling in QEMU
- Keyboard shortcuts to open applications
- Number Hunt, dice and coin mini-games
- Kernel memory, heap, timer and uptime telemetry
- Fixed-capacity RAM filesystem with HOME, DOCS and SYSTEM folders, text-file preview, file/folder creation and deletion
- Cooperative kernel service Task Manager showing service periods and run counts
- Text-shell fallback if the bootloader does not provide a supported framebuffer

The desktop is a kernel-mode graphical preview, not yet a general-purpose desktop operating system. The built-in filesystem stores data in RAM only; files and folders reset after reboot. The Task Manager reports cooperative kernel services, not isolated user processes.

## Desktop controls

- Mouse: click an app card or an item in the bottom dock.
- `T`: open Terminal.
- `A`: open Arcade.
- `S`: open System Monitor.
- `I`: open About.
- `Esc`: return to the desktop from Terminal or cancel the active Arcade game.

### Built-in Terminal commands

`help`, `about`, `status`, `mem`, `heap`, `uptime`, `tasks`, `files`, `taskmgr`, `arcade`, `dice`, `coin`, `matrix`, `clear`, `echo TEXT`.

### Arcade

Open Arcade and select Number Hunt, Dice Roll, Coin Flip or Matrix. Number Hunt uses the keyboard to enter guesses from 1 to 50.

## Build and download

Push to `main` or run the **Build VVFITT OS** workflow manually. A successful run uploads:

- `VVFITT-OS-ISO` — bootable ISO.
- `VVFITT-OS-QEMU-LOG` — serial diagnostics from the QEMU boot test.
- `VVFITT-OS-Windows-QEMU` — Windows x64 portable QEMU runtime, ISO and one-click launcher.

### Run on Windows without a USB drive

1. Open a successful **Build VVFITT OS** run in the repository's Actions tab.
2. Download `VVFITT-OS-Windows-QEMU` and extract the ZIP.
3. Keep the extracted folder structure intact.
4. Double-click `RUN-VVFITT.bat`.
5. QEMU boots the included ISO and opens the VVFITT desktop preview.

The Windows package uses QEMU software emulation and a virtual CD-ROM. It does not install VVFITT OS or write to a physical disk. Follow the rules of any shared/public computer and do not bypass security or administrator restrictions.

## Important limitations

This is not a production-ready operating system. It does not yet have persistent disk storage or a disk controller driver; the RAM filesystem is reset at reboot. User accounts, process isolation, paging/virtual memory, real context-switching/preemptive scheduling, TCP/IP networking, audio, USB and a general-purpose graphics acceleration stack are also not implemented. The current desktop and apps execute inside the kernel and are not separate user-space processes.

The graphical path depends on GRUB providing a supported 32-bit RGB framebuffer. The current mouse driver is a basic PS/2 three-byte packet driver intended for QEMU. The CI job verifies that the framebuffer desktop initializes and boots, but physical mouse interaction and broad real-hardware compatibility still require separate testing.

Use this build in QEMU only. Do not install this experimental kernel to a public/shared PC or overwrite a physical disk.
