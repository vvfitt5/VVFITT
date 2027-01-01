// VVFITT OS - basic PS/2 keyboard driver.
//
// Handles scan-code set 1 and translates common US keyboard keys to ASCII.
// IRQ1 only reads/decodes the scan code and enqueues characters. The kernel
// main loop consumes the ring buffer outside interrupt context.

using u8 = unsigned char;
using u16 = unsigned short;
using u32 = unsigned int;

namespace {
constexpr u16 KEYBOARD_DATA_PORT = 0x60;
constexpr u16 KEYBOARD_STATUS_PORT = 0x64;
constexpr u32 BUFFER_SIZE = 128;
constexpr u32 BUFFER_MASK = BUFFER_SIZE - 1;

volatile char key_buffer[BUFFER_SIZE];
volatile u32 buffer_head = 0;
volatile u32 buffer_tail = 0;
volatile bool shift_pressed = false;
volatile bool caps_lock = false;

inline void outb(u16 port, u8 value) {
    __asm__ volatile ("outb %0, %1" : : "a"(value), "Nd"(port));
}

inline u8 inb(u16 port) {
    u8 value;
    __asm__ volatile ("inb %1, %0" : "=a"(value) : "Nd"(port));
    return value;
}

bool wait_input_buffer_clear() {
    for (u32 timeout = 0; timeout < 100000; ++timeout) {
        if ((inb(KEYBOARD_STATUS_PORT) & 0x02u) == 0) {
            return true;
        }
    }
    return false;
}

bool wait_output_buffer_full() {
    for (u32 timeout = 0; timeout < 100000; ++timeout) {
        if ((inb(KEYBOARD_STATUS_PORT) & 0x01u) != 0) {
            return true;
        }
    }
    return false;
}

bool send_keyboard_command(u8 command) {
    // PS/2 devices acknowledge commands with 0xFA. Consume that byte here
    // so it cannot be mistaken for the controller command byte by mouse_init().
    for (u32 attempt = 0; attempt < 2; ++attempt) {
        if (!wait_input_buffer_clear()) {
            return false;
        }
        outb(KEYBOARD_DATA_PORT, command);
        if (!wait_output_buffer_full()) {
            return false;
        }

        const u8 response = inb(KEYBOARD_DATA_PORT);
        if (response == 0xFA) {
            return true;
        }
        if (response != 0xFE) {
            return false;
        }
    }
    return false;
}

void enqueue_char(char value) {
    const u32 next = (buffer_head + 1) & BUFFER_MASK;
    if (next == buffer_tail) {
        return; // Buffer full; drop this character rather than overwrite unread data.
    }

    key_buffer[buffer_head] = value;
    buffer_head = next;
}

char translate_scancode(u8 code, bool shifted, bool caps) {
    // Letter keys use Shift XOR Caps Lock.
    const bool uppercase = shifted != caps;
    char letter = 0;

    switch (code) {
        case 0x10: letter = 'q'; break;
        case 0x11: letter = 'w'; break;
        case 0x12: letter = 'e'; break;
        case 0x13: letter = 'r'; break;
        case 0x14: letter = 't'; break;
        case 0x15: letter = 'y'; break;
        case 0x16: letter = 'u'; break;
        case 0x17: letter = 'i'; break;
        case 0x18: letter = 'o'; break;
        case 0x19: letter = 'p'; break;
        case 0x1E: letter = 'a'; break;
        case 0x1F: letter = 's'; break;
        case 0x20: letter = 'd'; break;
        case 0x21: letter = 'f'; break;
        case 0x22: letter = 'g'; break;
        case 0x23: letter = 'h'; break;
        case 0x24: letter = 'j'; break;
        case 0x25: letter = 'k'; break;
        case 0x26: letter = 'l'; break;
        case 0x2C: letter = 'z'; break;
        case 0x2D: letter = 'x'; break;
        case 0x2E: letter = 'c'; break;
        case 0x2F: letter = 'v'; break;
        case 0x30: letter = 'b'; break;
        case 0x31: letter = 'n'; break;
        case 0x32: letter = 'm'; break;
        default: break;
    }

    if (letter != 0) {
        if (uppercase) {
            return static_cast<char>(letter - 'a' + 'A');
        }
        return letter;
    }

    switch (code) {
        case 0x01: return 27; // Escape key for desktop navigation.
        case 0x02: return shifted ? '!' : '1';
        case 0x03: return shifted ? '@' : '2';
        case 0x04: return shifted ? '#' : '3';
        case 0x05: return shifted ? '$' : '4';
        case 0x06: return shifted ? '%' : '5';
        case 0x07: return shifted ? '^' : '6';
        case 0x08: return shifted ? '&' : '7';
        case 0x09: return shifted ? '*' : '8';
        case 0x0A: return shifted ? '(' : '9';
        case 0x0B: return shifted ? ')' : '0';
        case 0x0C: return shifted ? '_' : '-';
        case 0x0D: return shifted ? '+' : '=';
        case 0x0E: return '\b';
        case 0x0F: return '\t';
        case 0x1A: return shifted ? '{' : '[';
        case 0x1B: return shifted ? '}' : ']';
        case 0x1C: return '\n';
        case 0x27: return shifted ? ':' : ';';
        case 0x28: return shifted ? '"' : '\'';
        case 0x29: return shifted ? '~' : '`';
        case 0x2B: return shifted ? '|' : '\\';
        case 0x33: return shifted ? '<' : ',';
        case 0x34: return shifted ? '>' : '.';
        case 0x35: return shifted ? '?' : '/';
        case 0x39: return ' ';
        default: return 0;
    }
}

void process_scancode(u8 code) {
    // Shift key make/break codes are handled before generic release filtering.
    if (code == 0x2A || code == 0x36) {
        shift_pressed = true;
        return;
    }
    if (code == 0xAA || code == 0xB6) {
        shift_pressed = false;
        return;
    }

    // Ignore all other key-release codes.
    if ((code & 0x80u) != 0) {
        return;
    }

    if (code == 0x3A) {
        caps_lock = !caps_lock;
        return;
    }

    const char translated =
        translate_scancode(code, shift_pressed, caps_lock);
    if (translated != 0) {
        enqueue_char(translated);
    }
}
} // namespace

extern "C" bool keyboard_init() {
    // Discard stale bytes from the controller output buffer.
    for (u32 count = 0; count < 32; ++count) {
        if ((inb(KEYBOARD_STATUS_PORT) & 0x01u) == 0) {
            break;
        }
        (void)inb(KEYBOARD_DATA_PORT);
    }

    buffer_head = 0;
    buffer_tail = 0;
    shift_pressed = false;
    caps_lock = false;

    // Enable the first PS/2 keyboard port.
    if (!wait_input_buffer_clear()) {
        return false;
    }
    outb(KEYBOARD_STATUS_PORT, 0xAE);

    // Ask the keyboard to enable scan-code reporting and consume its ACK.
    return send_keyboard_command(0xF4);
}

extern "C" void keyboard_interrupt_handler() {
    const u8 scancode = inb(KEYBOARD_DATA_PORT);
    process_scancode(scancode);
}

extern "C" bool keyboard_read_char(char* output) {
    if (output == nullptr || buffer_tail == buffer_head) {
        return false;
    }

    *output = key_buffer[buffer_tail];
    buffer_tail = (buffer_tail + 1) & BUFFER_MASK;
    return true;
}

extern "C" bool keyboard_test() {
    char result = 0;

    buffer_head = 0;
    buffer_tail = 0;
    shift_pressed = false;
    caps_lock = false;

    process_scancode(0x1E); // A key -> 'a'
    if (!keyboard_read_char(&result) || result != 'a') {
        return false;
    }

    process_scancode(0x2A); // Left Shift down.
    process_scancode(0x30); // B key -> 'B'
    process_scancode(0xAA); // Left Shift up.
    if (!keyboard_read_char(&result) || result != 'B') {
        return false;
    }

    process_scancode(0x3A); // Caps Lock on.
    process_scancode(0x2E); // C key -> 'C'
    if (!keyboard_read_char(&result) || result != 'C') {
        return false;
    }

    process_scancode(0x3A); // Caps Lock off.
    return buffer_tail == buffer_head;
}
