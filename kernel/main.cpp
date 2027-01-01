// VVFITT OS - first freestanding kernel milestone.
//
// This file is compiled without the C++ standard library or runtime.
// GRUB enters the kernel using the Multiboot2 protocol in 32-bit mode.
// The kernel writes to VGA text memory and COM1 serial output.

using u8 = unsigned char;
using u16 = unsigned short;
using u32 = unsigned int;

namespace {
constexpr u32 MULTIBOOT2_BOOT_MAGIC = 0x36d76289;
constexpr u32 VGA_WIDTH = 80;
constexpr u32 VGA_HEIGHT = 25;
constexpr u16 VGA_ATTRIBUTE = 0x0F;

inline void outb(u16 port, u8 value) {
    __asm__ volatile ("outb %0, %1" : : "a"(value), "Nd"(port));
}

inline u8 inb(u16 port) {
    u8 value;
    __asm__ volatile ("inb %1, %0" : "=a"(value) : "Nd"(port));
    return value;
}

void serial_init() {
    constexpr u16 COM1 = 0x3F8;
    outb(COM1 + 1, 0x00); // Disable UART interrupts.
    outb(COM1 + 3, 0x80); // Enable divisor latch.
    outb(COM1 + 0, 0x03); // 38400 baud, divisor low byte.
    outb(COM1 + 1, 0x00); // Divisor high byte.
    outb(COM1 + 3, 0x03); // 8 data bits, no parity, one stop bit.
    outb(COM1 + 2, 0xC7); // Enable and clear FIFO.
    outb(COM1 + 4, 0x0B); // IRQs enabled, RTS/DSR set.
}

void serial_write_char(char ch) {
    constexpr u16 COM1 = 0x3F8;
    while ((inb(COM1 + 5) & 0x20) == 0) {
        // Wait until the UART transmit holding register is empty.
    }
    outb(COM1, static_cast<u8>(ch));
}

void serial_write(const char* text) {
    if (text == nullptr) return;
    while (*text != '\0') {
        if (*text == '\n') serial_write_char('\r');
        serial_write_char(*text++);
    }
}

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
    if (row >= VGA_HEIGHT || column >= VGA_WIDTH || text == nullptr) return;

    volatile u16* const vga = vga_buffer();
    u32 index = row * VGA_WIDTH + column;
    const u32 end = VGA_WIDTH * VGA_HEIGHT;

    while (*text != '\0' && index < end) {
        const u16 character = static_cast<unsigned char>(*text);
        vga[index++] = static_cast<u16>((VGA_ATTRIBUTE << 8) | character);
        ++text;
    }
}
} // namespace

extern "C" void kernel_main(u32 boot_magic, u32 boot_info_address) {
    (void)boot_info_address;

    serial_init();
    serial_write("VVFITT OS: kernel entry reached\n");
    serial_write("VVFITT OS: COM1 serial output ready\n");

    clear_screen();
    write_text(2, 4, "VVFITT OS");
    write_text(4, 4, "Independent Operating System");
    write_text(6, 4, "Kernel: C++ freestanding / x86 32-bit");

    if (boot_magic == MULTIBOOT2_BOOT_MAGIC) {
        write_text(8, 4, "Boot protocol: Multiboot2 OK");
        serial_write("VVFITT OS: Multiboot2 boot protocol OK\n");
    } else {
        write_text(8, 4, "Boot protocol: invalid magic");
        serial_write("VVFITT OS: ERROR - invalid boot magic\n");
    }

    write_text(11, 4, "Milestone 1: kernel entry reached.");
    write_text(13, 4, "Next: memory map, GDT, IDT and interrupts.");
    write_text(22, 4, "VVFITT OS - experimental development build");

    serial_write("VVFITT OS: Milestone 1 boot test passed\n");

    for (;;) {
        __asm__ volatile ("hlt");
    }
}
