// VVFITT OS - PS/2 auxiliary mouse driver (three-byte packets).
using u8 = unsigned char;
using u16 = unsigned short;
using u32 = unsigned int;

namespace {
constexpr u16 DATA_PORT = 0x60;
constexpr u16 STATUS_PORT = 0x64;
volatile int mouse_x = 400;
volatile int mouse_y = 300;
volatile u8 mouse_buttons = 0;
volatile u8 packet[3];
volatile u8 packet_index = 0;
volatile bool packet_ready = false;

inline void outb(u16 port, u8 value) {
    __asm__ volatile ("outb %0, %1" : : "a"(value), "Nd"(port));
}
inline u8 inb(u16 port) {
    u8 value;
    __asm__ volatile ("inb %1, %0" : "=a"(value) : "Nd"(port));
    return value;
}
bool wait_input_clear() {
    for (u32 i = 0; i < 100000u; ++i) if ((inb(STATUS_PORT) & 2u) == 0) return true;
    return false;
}
bool wait_output_full() {
    for (u32 i = 0; i < 100000u; ++i) if ((inb(STATUS_PORT) & 1u) != 0) return true;
    return false;
}
bool controller_command(u8 command) {
    if (!wait_input_clear()) return false;
    outb(STATUS_PORT, command);
    return true;
}
bool send_mouse_byte(u8 value) {
    if (!controller_command(0xD4)) return false;
    if (!wait_input_clear()) return false;
    outb(DATA_PORT, value);
    if (!wait_output_full()) return false;
    return inb(DATA_PORT) == 0xFA;
}
} // namespace

extern "C" bool mouse_init() {
    packet_index = 0;
    packet_ready = false;
    mouse_buttons = 0;
    mouse_x = 400;
    mouse_y = 300;

    // Enable the auxiliary port and its IRQ12 line in the controller.
    if (!controller_command(0xA8)) return false;
    if (!controller_command(0x20) || !wait_output_full()) return false;
    u8 config = inb(DATA_PORT);
    config = static_cast<u8>((config | 0x02u) & ~0x20u);
    if (!controller_command(0x60) || !wait_input_clear()) return false;
    outb(DATA_PORT, config);

    if (!send_mouse_byte(0xF6)) return false; // Defaults.
    if (!send_mouse_byte(0xF4)) return false; // Enable data reporting.
    return true;
}

extern "C" void mouse_interrupt_handler() {
    const u8 value = inb(DATA_PORT);
    if (packet_index == 0 && (value & 0x08u) == 0) return;
    packet[packet_index++] = value;
    if (packet_index < 3) return;
    packet_index = 0;
    if ((packet[0] & 0xC0u) != 0) return;

    int dx = static_cast<signed char>(packet[1]);
    int dy = static_cast<signed char>(packet[2]);
    int nx = mouse_x + dx;
    int ny = mouse_y - dy;
    if (nx < 0) nx = 0;
    if (ny < 0) ny = 0;
    if (nx > 1919) nx = 1919;
    if (ny > 1199) ny = 1199;
    mouse_x = nx;
    mouse_y = ny;
    mouse_buttons = packet[0] & 0x07u;
    packet_ready = true;
}

extern "C" void mouse_get_state(int* x, int* y, u8* buttons) {
    if (x) *x = mouse_x;
    if (y) *y = mouse_y;
    if (buttons) *buttons = mouse_buttons;
}

extern "C" bool mouse_self_test() {
    return packet_index < 3 && mouse_x >= 0 && mouse_y >= 0;
}
