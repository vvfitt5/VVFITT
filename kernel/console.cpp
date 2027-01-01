// VVFITT OS - VGA text console with COM1 serial mirroring.

using u8 = unsigned char;
using u16 = unsigned short;
using u32 = unsigned int;

namespace {
constexpr u32 VGA_WIDTH = 80;
constexpr u32 VGA_HEIGHT = 25;
constexpr u8 VGA_COLOUR = 0x0F;
constexpr u16 COM1 = 0x3F8;

volatile u16* const VGA = reinterpret_cast<volatile u16*>(0xB8000);
u32 cursor_row = 0;
u32 cursor_column = 0;

inline void outb(u16 port, u8 value) {
    __asm__ volatile ("outb %0, %1" : : "a"(value), "Nd"(port));
}

inline u8 inb(u16 port) {
    u8 value;
    __asm__ volatile ("inb %1, %0" : "=a"(value) : "Nd"(port));
    return value;
}

void serial_init() {
    outb(COM1 + 1, 0x00);
    outb(COM1 + 3, 0x80);
    outb(COM1 + 0, 0x03);
    outb(COM1 + 1, 0x00);
    outb(COM1 + 3, 0x03);
    outb(COM1 + 2, 0xC7);
    outb(COM1 + 4, 0x0B);
}

void serial_put(char ch) {
    while ((inb(COM1 + 5) & 0x20) == 0) {
    }
    outb(COM1, static_cast<u8>(ch));
}

void scroll_if_needed() {
    if (cursor_row < VGA_HEIGHT) {
        return;
    }

    for (u32 row = 1; row < VGA_HEIGHT; ++row) {
        for (u32 column = 0; column < VGA_WIDTH; ++column) {
            VGA[(row - 1) * VGA_WIDTH + column] =
                VGA[row * VGA_WIDTH + column];
        }
    }

    for (u32 column = 0; column < VGA_WIDTH; ++column) {
        VGA[(VGA_HEIGHT - 1) * VGA_WIDTH + column] =
            static_cast<u16>((VGA_COLOUR << 8) | ' ');
    }
    cursor_row = VGA_HEIGHT - 1;
}

void put_vga(char ch) {
    if (ch == '\r') {
        cursor_column = 0;
        return;
    }

    if (ch == '\n') {
        cursor_column = 0;
        ++cursor_row;
        scroll_if_needed();
        return;
    }

    if (ch == '\b') {
        if (cursor_column > 0) {
            --cursor_column;
            VGA[cursor_row * VGA_WIDTH + cursor_column] =
                static_cast<u16>((VGA_COLOUR << 8) | ' ');
        }
        return;
    }

    if (ch == '\t') {
        for (u32 i = 0; i < 4; ++i) {
            put_vga(' ');
        }
        return;
    }

    if (static_cast<u8>(ch) < 32 || static_cast<u8>(ch) > 126) {
        return;
    }

    VGA[cursor_row * VGA_WIDTH + cursor_column] =
        static_cast<u16>((VGA_COLOUR << 8) | static_cast<u8>(ch));

    ++cursor_column;
    if (cursor_column >= VGA_WIDTH) {
        cursor_column = 0;
        ++cursor_row;
        scroll_if_needed();
    }
}
} // namespace

extern "C" void console_clear();

extern "C" void console_init() {
    serial_init();
    console_clear();
}

extern "C" void console_clear() {
    for (u32 i = 0; i < VGA_WIDTH * VGA_HEIGHT; ++i) {
        VGA[i] = static_cast<u16>((VGA_COLOUR << 8) | ' ');
    }
    cursor_row = 0;
    cursor_column = 0;
}

extern "C" void console_put_char(char ch) {
    put_vga(ch);

    if (ch == '\n') {
        serial_put('\r');
        serial_put('\n');
    } else if (ch == '\b') {
        serial_put('\b');
        serial_put(' ');
        serial_put('\b');
    } else {
        serial_put(ch);
    }
}

extern "C" void console_write(const char* text) {
    if (text == nullptr) {
        return;
    }
    while (*text != '\0') {
        console_put_char(*text++);
    }
}

extern "C" void console_write_u32(u32 value) {
    char digits[11];
    u32 count = 0;

    do {
        digits[count++] = static_cast<char>('0' + (value % 10));
        value /= 10;
    } while (value != 0 && count < sizeof(digits));

    while (count > 0) {
        console_put_char(digits[--count]);
    }
}
