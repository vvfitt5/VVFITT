// VVFITT OS - first freestanding kernel milestone.
//
// This file is compiled without the C++ standard library or runtime.
// GRUB enters the kernel using the Multiboot2 protocol in 32-bit mode.
// The kernel writes directly to the legacy VGA text buffer.

using u16 = unsigned short;
using u32 = unsigned int;

namespace {
constexpr u32 MULTIBOOT2_BOOT_MAGIC = 0x36d76289;
constexpr u32 VGA_WIDTH = 80;
constexpr u32 VGA_HEIGHT = 25;
constexpr u16 VGA_ATTRIBUTE = 0x0F; // white text on black background

volatile u16* vga_buffer() {
    return reinterpret_cast<volatile u16*>(0xB8000);
}

void clear_screen() {
    volatile u16* const vga = vga_buffer();
    const u32 cell_count = VGA_WIDTH * VGA_HEIGHT;

    for (u32 i = 0; i < cell_count; ++i) {
        vga[i] = static_cast<u16>((VGA_ATTRIBUTE << 8) | ' ');
    }
}

void write_text(u32 row, u32 column, const char* text) {
    if (row >= VGA_HEIGHT || column >= VGA_WIDTH || text == nullptr) {
        return;
    }

    volatile u16* const vga = vga_buffer();
    u32 index = row * VGA_WIDTH + column;
    const u32 end = VGA_WIDTH * VGA_HEIGHT;

    while (*text != '\0' && index < end) {
        const u16 character = static_cast<unsigned char>(*text);
        vga[index] = static_cast<u16>((VGA_ATTRIBUTE << 8) | character);
        ++index;
        ++text;
    }
}
} // namespace

extern "C" void kernel_main(u32 boot_magic, u32 boot_info_address) {
    (void)boot_info_address;

    clear_screen();
    write_text(2, 4, "VVFITT OS");
    write_text(4, 4, "Independent Operating System");
    write_text(6, 4, "Kernel: C++ freestanding / x86 32-bit");

    if (boot_magic == MULTIBOOT2_BOOT_MAGIC) {
        write_text(8, 4, "Boot protocol: Multiboot2 OK");
    } else {
        write_text(8, 4, "Boot protocol: invalid magic");
    }

    write_text(11, 4, "Milestone 1: kernel entry reached.");
    write_text(13, 4, "Next: memory map, GDT, IDT and interrupts.");
    write_text(22, 4, "VVFITT OS - experimental development build");

    for (;;) {
        __asm__ volatile ("hlt");
    }
}
