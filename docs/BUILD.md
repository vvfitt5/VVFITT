# VVFITT OS 0.5 - Persistent Disk Preview

## Platform and boot

- 32-bit x86 protected-mode kernel.
- GRUB with Multiboot2 boot protocol.
- Multiboot2 framebuffer request for 800x600x32 RGB graphics.
- COM1 serial diagnostics.
- QEMU system boot and desktop initialization checks in GitHub Actions.

## Kernel modules

- `boot/boot.S`: Multiboot2 entry and framebuffer request.
- `kernel/main.cpp`: subsystem initialization, desktop selection and kernel event loop.
- `kernel/memory.cpp`: 4 KiB physical frame bitmap allocator using the Multiboot2 memory map; currently manages the first 1 GiB of physical address space.
- `kernel/heap.cpp`: fixed 64 KiB kernel heap with aligned first-fit allocation, free, splitting and adjacent-block coalescing.
- `kernel/interrupts.cpp` and `kernel/interrupts.S`: 256-entry IDT, legacy PIC remapping and IRQ dispatch, including IRQ12 for the mouse.
- `kernel/timer.cpp`: PIT channel 0 at approximately 100 Hz.
- `kernel/keyboard.cpp`: basic PS/2 set-1 scan-code translation and character ring buffer.
- `kernel/mouse.cpp`: basic PS/2 auxiliary three-byte mouse packet decoder.
- `kernel/graphics.cpp`: Multiboot2 linear framebuffer discovery, RGB pixel drawing, filled rectangles and a compact 5x7 bitmap font.
- `kernel/desktop.cpp`: desktop home screen, mouse pointer, window chrome, dock, Terminal, Arcade, System Monitor, About, File Manager and Task Manager apps.
- `kernel/ata.cpp` and `kernel/ata.hpp`: polled primary-master ATA PIO LBA28 sector driver with IDENTIFY, read, write and cache-flush support.
- `kernel/vfs.cpp` and `kernel/vfs.hpp`: persistent VVFITT filesystem with a superblock, sector allocation bitmap, 128 directory entries, contiguous multi-sector text-file extents and on-disk readback self-test.
- `kernel/tasks.cpp`: cooperative scheduler for short kernel services such as uptime and heartbeat; exposes service metadata to Task Manager. This is not process-level multitasking.
- `kernel/console.cpp`: VGA text console mirrored to COM1 serial; used for boot diagnostics and fallback mode.
- `kernel/shell.cpp`: text-shell fallback and parser self-test.

## Desktop controls

- Mouse click: open app cards and dock items.
- `T`: Terminal.
- `A`: Arcade.
- `S`: System Monitor.
- `I`: About.
- `F`: File Manager.
- `M`: Task Manager.

### File Manager

- Click a folder once to select it; click it again or press `Enter` to open it.
- Click a text file to preview its contents; press `E` to edit, type text and press `Enter` to save to the virtual disk. Press `Esc` to cancel editing.
- `N` creates a text file, `D` creates a folder, `X` deletes the selected file or empty folder, and `Backspace` moves to the parent folder.
- The filesystem is stored on the separate 32 MB virtual IDE disk image and survives QEMU reboots. It supports up to 128 entries and text files up to 4095 bytes. The current desktop editor accepts shorter text.
- `Esc`: return home from Terminal or cancel the active Arcade game.

## Terminal commands

- `help` — show the command list.
- `about` — project information.
- `status` — memory, heap, uptime and service counters.
- `mem` — physical memory status.
- `heap` — free kernel heap bytes.
- `uptime` — system uptime.
- `tasks` — cooperative kernel-service counters.
- `files` — open File Manager.
- `taskmgr` — open Task Manager.
- `arcade` — open the arcade app.
- `dice` — roll two dice.
- `coin` — flip heads or tails.
- `matrix` — show a Matrix-style terminal message.
- `clear` — clear terminal history.
- `echo TEXT` — print text.

## Arcade

- Number Hunt: type a number from 1 to 50 and press Enter; six attempts.
- Dice Roll: click the Dice Roll card.
- Coin Flip: click the Coin Flip card.
- Matrix: click the Matrix card.

The toy random-number generator is not cryptographically secure.

## Windows portable QEMU package

The **Build VVFITT OS** workflow creates the `VVFITT-OS-Windows-QEMU` artifact only after the ISO boot test passes.

The package contains the tested ISO, a pinned Windows x64 QEMU runtime, `RUN-VVFITT.bat`, and third-party notices. Download and extract the complete ZIP, keep the folder structure, and double-click `RUN-VVFITT.bat`. The launcher starts QEMU in BIOS mode with 128 MB guest RAM and VGA output. It boots from the ISO as a virtual CD-ROM and attaches `%LOCALAPPDATA%\\VVFITT\\VVFITT-DATA.img` as a separate 32 MB IDE disk. The image is reused by later package versions under the same Windows account. It never attaches the host's physical disks.

## Known limitations - not production-ready

- The persistent filesystem is an experimental custom format on the virtual IDE disk: 128 directory entries, contiguous extents, and text files up to 4095 bytes. It has no journaling, crash-recovery, partition table, or FAT/NTFS/ext4 compatibility.
- ATA PIO supports only the QEMU primary-master IDE disk. No SATA AHCI, NVMe, USB storage, partition manager, or general physical hardware qualification.
- No network stack, TCP/IP, Wi-Fi, Bluetooth or USB support.
- No user accounts, permissions model, process isolation or user-space ABI.
- No paging/virtual memory manager; physical frames are tracked only within the existing allocator limits.
- Task Manager displays cooperative kernel services only; there is no true process scheduler, stack switching or preemptive task/context switching.
- No audio stack, graphics acceleration, compositor or hardware-independent GPU driver.
- GUI apps run in kernel space and are not isolated processes.
- The PS/2 mouse driver is a small QEMU-oriented implementation; real hardware support has not been qualified.
- The desktop requires a supported Multiboot2 RGB framebuffer. If unavailable, the kernel falls back to the text shell.

This milestone is a graphical OS development preview. It must not be installed on or used to replace the operating system of a public/shared or production computer. Test it in QEMU only.
