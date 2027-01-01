# Build and test VVFITT OS

## Current target

The first milestone targets **32-bit x86** and uses the **Multiboot2** boot protocol.
GRUB is the bootloader; it loads the kernel ELF file and transfers control to its
entry point. This is an educational kernel skeleton, not a general-purpose OS yet.

## Source files

- `boot/boot.S`: Multiboot2 header, stack allocation and entry-point assembly.
- `kernel/main.cpp`: freestanding C++ kernel and VGA text output.
- `linker.ld`: places the kernel at 1 MiB and keeps the Multiboot2 header first.
- `iso/boot/grub/grub.cfg`: GRUB menu entry.
- `.github/workflows/build.yml`: builds an ISO on GitHub Actions.

## Build using GitHub Actions

1. Open the repository's **Actions** tab.
2. Select **Build VVFITT OS**.
3. Select **Run workflow** (or push a commit to `main`).
4. Wait for the workflow to finish.
5. Open the successful run and download the `VVFITT-OS-ISO` artifact.
6. Unzip the artifact to obtain `VVFITT-OS.iso`.

Test the ISO in QEMU before considering any physical hardware.

## Current limitations

This milestone uses an existing GRUB bootloader and legacy VGA text output.
It does not install itself or replace the host operating system. It currently
does not implement memory management, GDT/IDT setup, interrupt handling,
device drivers, storage, a filesystem, networking, users, or security services.

Do not install this experimental kernel on a public or shared computer.
