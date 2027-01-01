// VVFITT OS - Programmable Interval Timer (PIT) driver.
//
// Channel 0 is configured for approximately 100 ticks per second.
// The interrupt handler only increments a counter; it does not perform
// slow I/O from interrupt context.

using u8 = unsigned char;
using u16 = unsigned short;
using u32 = unsigned int;

namespace {
constexpr u16 PIT_COMMAND = 0x43;
constexpr u16 PIT_CHANNEL0 = 0x40;
constexpr u32 PIT_INPUT_HZ = 1193182;
constexpr u32 TARGET_TICK_HZ = 100;

volatile u32 timer_ticks = 0;

inline void outb(u16 port, u8 value) {
    __asm__ volatile ("outb %0, %1" : : "a"(value), "Nd"(port));
}
} // namespace

extern "C" bool timer_init() {
    const u32 divisor = PIT_INPUT_HZ / TARGET_TICK_HZ;
    if (divisor == 0 || divisor > 0xFFFFu) {
        return false;
    }

    timer_ticks = 0;

    // Channel 0, access low byte then high byte, mode 3, binary counter.
    outb(PIT_COMMAND, 0x36);
    outb(PIT_CHANNEL0, static_cast<u8>(divisor & 0xFFu));
    outb(PIT_CHANNEL0, static_cast<u8>((divisor >> 8) & 0xFFu));
    return true;
}

extern "C" void timer_interrupt_handler() {
    ++timer_ticks;
}

extern "C" u32 timer_get_ticks() {
    return timer_ticks;
}
