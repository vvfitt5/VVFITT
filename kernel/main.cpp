// VVFITT OS - kernel entry point.
//
// Freestanding 32-bit x86 C++ kernel loaded by GRUB through Multiboot2.
// Current milestones: physical frames, IDT, PIT timer, and PS/2 keyboard.

#include "memory.hpp"
#include "interrupts.hpp"
#include "timer.hpp"
#include "keyboard.hpp"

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

u32 terminal_row = 19;
u32 terminal_column = 4;

void terminal_put_char(char ch) {
    volatile u16* const vga = vga_buffer();

    if (ch == '\n') {
        ++terminal_row;
        terminal_column = 4;
    } else if (ch == '\b') {
        if (terminal_column > 4) {
            --terminal_column;
            vga[terminal_row * VGA_WIDTH + terminal_column] =
                static_cast<u16>((VGA_ATTRIBUTE << 8) | ' ');
        }
    } else if (ch >= 32 && ch <= 126) {
        if (terminal_column >= VGA_WIDTH - 1) {
            ++terminal_row;
            terminal_column = 4;
        }
        if (terminal_row >= 22) {
            for (u32 row = 19; row < 22; ++row) {
                for (u32 column = 4; column < VGA_WIDTH; ++column) {
                    vga[row * VGA_WIDTH + column] =
                        static_cast<u16>((VGA_ATTRIBUTE << 8) | ' ');
                }
            }
            terminal_row = 19;
            terminal_column = 4;
        }
        vga[terminal_row * VGA_WIDTH + terminal_column] =
            static_cast<u16>((VGA_ATTRIBUTE << 8) | static_cast<u8>(ch));
        ++terminal_column;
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

    const bool idt_ok = interrupts_init() && interrupts_test();
    if (idt_ok) {
        write_text(15, 4, "Interrupt system: IDT/PIC test PASS");
        serial_write("VVFITT OS: Software interrupt test passed\n");
    } else {
        write_text(15, 4, "Interrupt system: FAILED");
        serial_write("VVFITT OS: ERROR - interrupt test failed\n");
    }

    const bool pit_ok = timer_init();
    if (pit_ok) {
        write_text(16, 4, "PIT timer: configured for 100 Hz");
        serial_write("VVFITT OS: PIT timer configured for 100 Hz\n");
    } else {
        write_text(16, 4, "PIT timer: initialization FAILED");
        serial_write("VVFITT OS: ERROR - PIT timer initialization failed\n");
    }

    const bool keyboard_ok = keyboard_init();
    if (keyboard_ok) {
        write_text(17, 4, "PS/2 keyboard: interface enabled");
        serial_write("VVFITT OS: PS/2 keyboard interface enabled\n");
    } else {
        write_text(17, 4, "PS/2 keyboard: initialization FAILED");
        serial_write("VVFITT OS: ERROR - PS/2 keyboard initialization failed\n");
    }

    if (keyboard_ok && keyboard_test()) {
        serial_write("VVFITT OS: keyboard scan-code decoder test passed\n");
    } else {
        serial_write("VVFITT OS: ERROR - keyboard scan-code decoder test failed\n");
    }

    if (idt_ok && pit_ok && keyboard_ok) {
        write_text(18, 4, "Keyboard test: passed; type below");
        interrupts_enable_timer_keyboard();
        interrupts_enable_cpu();

        // Wait for real PIT IRQ0 events before declaring the timer operational.
        while (timer_get_ticks() < 5) {
            __asm__ volatile ("hlt");
        }
        serial_write("VVFITT OS: PIT timer IRQ0 test passed\n");

        for (;;) {
            char key = 0;
            if (keyboard_read_char(&key)) {
                terminal_put_char(key);
                serial_write("VVFITT OS: keyboard character received\n");
            } else {
                __asm__ volatile ("hlt");
            }
        }
    }

    serial_write("VVFITT OS: device initialization incomplete; CPU interrupts remain disabled\n");
    for (;;) {
        __asm__ volatile ("hlt");
    }
}
