// VVFITT OS - kernel entry point.
//
// Freestanding 32-bit x86 C++ kernel loaded by GRUB through Multiboot2.
// Current milestones: VGA/serial output, physical frames, IDT and PIC setup.

#include "memory.hpp"
#include "interrupts.hpp"

using u8 = unsigned char;
using u16 = unsigned short;
using u32 = unsigned int;

extern "C" u8 __kernel_start;
extern "C" u8 __kernel_end;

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
    outb(COM1 + 1, 0x00);
    outb(COM1 + 3, 0x80);
    outb(COM1 + 0, 0x03);
    outb(COM1 + 1, 0x00);
    outb(COM1 + 3, 0x03);
    outb(COM1 + 2, 0xC7);
    outb(COM1 + 4, 0x0B);
}

void serial_write_char(char ch) {
    constexpr u16 COM1 = 0x3F8;
    while ((inb(COM1 + 5) & 0x20) == 0) {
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

void serial_write_u32(u32 value) {
    char digits[11];
    u32 count = 0;
    do {
        digits[count++] = static_cast<char>('0' + (value % 10));
        value /= 10;
    } while (value != 0 && count < sizeof(digits));
    while (count > 0) serial_write_char(digits[--count]);
}

volatile u16* vga_buffer() {
    return reinterpret_cast<volatile u16*>(0xB8000);
}

void clear_screen() {
    volatile u16* const vga = vga_buffer();
    for (u32 i = 0; i < VGA_WIDTH * VGA_HEIGHT; ++i) {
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

    if (boot_magic == MULTIBOOT2_BOOT_MAGIC &&
        memory_init(boot_info_address,
                    reinterpret_cast<u32>(&__kernel_start),
                    reinterpret_cast<u32>(&__kernel_end))) {
        write_text(11, 4, "Memory manager: initialized");
        serial_write("VVFITT OS: Memory manager initialized\n");
        serial_write("VVFITT OS: Free 4 KiB frames: ");
        serial_write_u32(memory_free_frames());
        serial_write("\n");

        const u32 test_frame = memory_allocate_frame();
        if (test_frame != 0) {
            memory_free_frame(test_frame);
            write_text(13, 4, "Physical frame allocate/free: PASS");
            serial_write("VVFITT OS: Frame allocation test passed\n");
        } else {
            write_text(13, 4, "Physical frame allocation: FAILED");
            serial_write("VVFITT OS: ERROR - no free physical frame\n");
        }
    } else {
        write_text(11, 4, "Memory manager: initialization FAILED");
        serial_write("VVFITT OS: ERROR - memory manager initialization failed\n");
    }

    if (interrupts_init() && interrupts_test()) {
        write_text(15, 4, "Interrupt system: IDT/PIC test PASS");
        serial_write("VVFITT OS: Software interrupt test passed\n");
    } else {
        write_text(15, 4, "Interrupt system: FAILED");
        serial_write("VVFITT OS: ERROR - interrupt test failed\n");
    }

    write_text(22, 4, "VVFITT OS - experimental development build");
    for (;;) {
        __asm__ volatile ("hlt");
    }
}
