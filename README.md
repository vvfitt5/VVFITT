# VVFITT OS

VVFITT OS is an experimental independent 32-bit x86 operating-system kernel written in C++, C and Assembly.

## Current milestone: 0.5.0-persistent-disk-preview

The current build includes a real Multiboot2 linear framebuffer desktop preview:

- Multiboot2 boot path with a requested 800x600x32 framebuffer
- Framebuffer drawing primitives and a compact built-in bitmap font
- Desktop home screen with app cards and a bottom dock
- Windowed Terminal, Arcade, System Monitor, About, File Manager and Task Manager apps
- PS/2 keyboard input and PS/2 mouse pointer/click handling in QEMU
- Keyboard shortcuts to open applications
- Number Hunt, dice and coin mini-games
- Kernel memory, heap, timer and uptime telemetry
- Persistent ATA PIO IDE disk driver with LBA28 sector reads/writes and cache flush
- VVFITT disk filesystem with a superblock, allocation bitmap, fixed directory table and multi-sector text-file extents
- File Manager with HOME, DOCS and SYSTEM folders, file/folder creation, deletion, preview and editing; data survives guest reboot
- Cooperative kernel service Task Manager showing service periods and run counts
- Text-shell fallback if the bootloader does not provide a supported framebuffer

The desktop is a kernel-mode graphical preview, not yet a general-purpose desktop operating system. Persistent files live on a separate 32 MB raw virtual IDE disk image. The Task Manager reports cooperative kernel services, not isolated user processes.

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

### Persistent data disk on Windows

The Windows launcher creates and reuses `%LOCALAPPDATA%\\VVFITT\\VVFITT-DATA.img` (32 MB) as VVFITT's virtual IDE hard disk. It is separate from the boot ISO and survives closing/reopening QEMU and downloading a newer package under the same Windows account. Do not delete this file if you want to keep your data. Back it up by copying it while VVFITT is shut down. The guest does not access or modify the host's physical C: drive.

### Run on Windows without a USB drive

1. Open a successful **Build VVFITT OS** run in the repository's Actions tab.
2. Download `VVFITT-OS-Windows-QEMU` and extract the ZIP.
3. Keep the extracted folder structure intact.
4. Double-click `RUN-VVFITT.bat`.
5. QEMU boots the included ISO and opens the VVFITT desktop preview.

The Windows package uses QEMU software emulation, a virtual CD-ROM for boot, and a separate raw virtual IDE disk image for persistent files. It does not install VVFITT OS or write to a host physical disk. Follow the rules of any shared/public computer and do not bypass security or administrator restrictions.

## Important limitations

This is not a production-ready operating system. Persistent storage is an experimental custom filesystem on a 32 MB IDE image, with 128 directory entries and a maximum text-file size of 4095 bytes. It has no journaling, recovery tooling, partition table, FAT/NTFS/ext4 compatibility, or physical-disk driver qualification. User accounts, process isolation, paging/virtual memory, real context-switching/preemptive scheduling, TCP/IP networking, audio, USB and a general-purpose graphics acceleration stack are also not implemented. The current desktop and apps execute inside the kernel and are not separate user-space processes.

The graphical path depends on GRUB providing a supported 32-bit RGB framebuffer. The current mouse driver is a basic PS/2 three-byte packet driver intended for QEMU. The CI job verifies that the framebuffer desktop initializes and boots, but physical mouse interaction and broad real-hardware compatibility still require separate testing.

Use this build in QEMU only. Do not install this experimental kernel to a public/shared PC or overwrite a physical disk.
