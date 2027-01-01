// VVFITT OS - IDT, legacy PIC and hardware interrupt dispatch.
#include "interrupts.hpp"
#include "timer.hpp"
#include "keyboard.hpp"
#include "mouse.hpp"

using u8 = unsigned char;
using u16 = unsigned short;
using u32 = unsigned int;

extern "C" void* isr_stub_table[256];

namespace {
constexpr u32 IDT_ENTRIES = 256;
constexpr u32 SOFTWARE_TEST_VECTOR = 0x30;

struct __attribute__((packed)) IdtEntry {
    u16 offset_low;
    u16 selector;
    u8 zero;
    u8 type_attributes;
    u16 offset_high;
};
struct __attribute__((packed)) IdtRegister {
    u16 limit;
    u32 base;
};
struct InterruptFrame {
    u32 edi, esi, ebp, original_esp;
    u32 ebx, edx, ecx, eax;
    u32 vector, error_code, eip, cs, eflags;
};

IdtEntry idt[IDT_ENTRIES];
volatile u32 software_interrupt_count = 0;

inline void outb(u16 port, u8 value) {
    __asm__ volatile ("outb %0, %1" : : "a"(value), "Nd"(port));
}
inline u8 inb(u16 port) {
    u8 value;
    __asm__ volatile ("inb %1, %0" : "=a"(value) : "Nd"(port));
    return value;
}
void io_wait() { outb(0x80, 0); }

void pic_remap_and_mask() {
    outb(0x20, 0x11); io_wait();
    outb(0xA0, 0x11); io_wait();
    outb(0x21, 0x20); io_wait();
    outb(0xA1, 0x28); io_wait();
    outb(0x21, 0x04); io_wait();
    outb(0xA1, 0x02); io_wait();
    outb(0x21, 0x01); io_wait();
    outb(0xA1, 0x01); io_wait();
    outb(0x21, 0xFF);
    outb(0xA1, 0xFF);
}
void set_idt_gate(u32 vector, u32 address, u16 selector) {
    idt[vector].offset_low = static_cast<u16>(address & 0xFFFFu);
    idt[vector].selector = selector;
    idt[vector].zero = 0;
    idt[vector].type_attributes = 0x8E;
    idt[vector].offset_high = static_cast<u16>((address >> 16) & 0xFFFFu);
}
void serial_write(const char* text) {
    constexpr u16 COM1 = 0x3F8;
    if (!text) return;
    while (*text) {
        while ((inb(COM1 + 5) & 0x20u) == 0) {}
        if (*text == '\n') {
            outb(COM1, '\r');
            while ((inb(COM1 + 5) & 0x20u) == 0) {}
        }
        outb(COM1, static_cast<u8>(*text++));
    }
}
void send_pic_eoi(u32 vector) {
    if (vector >= 40 && vector <= 47) outb(0xA0, 0x20);
    outb(0x20, 0x20);
}
} // namespace

extern "C" bool interrupts_init() {
    u16 selector = 0;
    __asm__ volatile ("mov %%cs, %0" : "=r"(selector));
    for (u32 i = 0; i < IDT_ENTRIES; ++i)
        set_idt_gate(i, reinterpret_cast<u32>(isr_stub_table[i]), selector);

    const IdtRegister idtr = {
        static_cast<u16>(sizeof(idt) - 1), reinterpret_cast<u32>(&idt[0])
    };
    __asm__ volatile ("lidt %0" : : "m"(idtr));
    pic_remap_and_mask();
    serial_write("VVFITT OS: IDT loaded with 256 gates\n");
    serial_write("VVFITT OS: PIC remapped to vectors 32-47; IRQs masked\n");
    return true;
}

extern "C" void interrupts_enable_timer_keyboard_mouse(bool mouse_available) {
    // Unmask IRQ0 PIT, IRQ1 keyboard, IRQ2 cascade; optionally IRQ12 mouse.
    outb(0x21, 0xF8);
    outb(0xA1, mouse_available ? 0xEF : 0xFF);
    serial_write(mouse_available
        ? "VVFITT OS: PIC enabled timer keyboard and mouse IRQs\n"
        : "VVFITT OS: PIC enabled timer and keyboard IRQs\n");
}
extern "C" void interrupts_enable_cpu() { __asm__ volatile ("sti"); }

extern "C" void interrupt_dispatch(InterruptFrame* frame) {
    if (!frame) {
        serial_write("VVFITT OS: ERROR - null interrupt frame\n");
        for (;;) __asm__ volatile ("cli; hlt");
    }
    if (frame->vector == SOFTWARE_TEST_VECTOR) {
        ++software_interrupt_count;
        serial_write("VVFITT OS: software interrupt 0x30 handled\n");
        return;
    }
    if (frame->vector == 32) {
        timer_interrupt_handler();
        send_pic_eoi(frame->vector);
        return;
    }
    if (frame->vector == 33) {
        keyboard_interrupt_handler();
        send_pic_eoi(frame->vector);
        return;
    }
    if (frame->vector == 44) {
        mouse_interrupt_handler();
        send_pic_eoi(frame->vector);
        return;
    }
    if (frame->vector >= 32 && frame->vector <= 47) send_pic_eoi(frame->vector);
    serial_write("VVFITT OS: FATAL - unexpected interrupt or exception\n");
    for (;;) __asm__ volatile ("cli; hlt");
}

extern "C" bool interrupts_test() {
    software_interrupt_count = 0;
    __asm__ volatile ("int $0x30");
    return software_interrupt_count == 1;
}
