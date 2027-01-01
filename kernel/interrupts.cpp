// VVFITT OS - Interrupt Descriptor Table and legacy PIC setup.
//
// Installs all 256 IDT gates, remaps the PIC, and initially masks all hardware
// IRQs. Once the PIT and PS/2 keyboard handlers are ready, only IRQ0 and IRQ1
// are unmasked. Other hardware IRQ lines remain disabled.

#include "interrupts.hpp"
#include "timer.hpp"
#include "keyboard.hpp"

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
    u32 edi;
    u32 esi;
    u32 ebp;
    u32 original_esp;
    u32 ebx;
    u32 edx;
    u32 ecx;
    u32 eax;
    u32 vector;
    u32 error_code;
    u32 eip;
    u32 cs;
    u32 eflags;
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

void io_wait() {
    outb(0x80, 0);
}

void pic_remap_and_mask() {
    outb(0x20, 0x11); io_wait();
    outb(0xA0, 0x11); io_wait();
    outb(0x21, 0x20); io_wait();
    outb(0xA1, 0x28); io_wait();
    outb(0x21, 0x04); io_wait();
    outb(0xA1, 0x02); io_wait();
    outb(0x21, 0x01); io_wait();
    outb(0xA1, 0x01); io_wait();

    // Keep every hardware interrupt masked until its driver is initialized.
    outb(0x21, 0xFF);
    outb(0xA1, 0xFF);
}

void set_idt_gate(u32 vector, u32 address, u16 code_selector) {
    idt[vector].offset_low = static_cast<u16>(address & 0xFFFFu);
    idt[vector].selector = code_selector;
    idt[vector].zero = 0;
    idt[vector].type_attributes = 0x8E;
    idt[vector].offset_high = static_cast<u16>((address >> 16) & 0xFFFFu);
}

void serial_write(const char* text) {
    constexpr u16 COM1 = 0x3F8;
    if (text == nullptr) return;

    while (*text != '\0') {
        while ((inb(COM1 + 5) & 0x20) == 0) {
        }
        if (*text == '\n') {
            outb(COM1, '\r');
            while ((inb(COM1 + 5) & 0x20) == 0) {
            }
        }
        outb(COM1, static_cast<u8>(*text++));
    }
}

void send_pic_eoi(u32 vector) {
    // Slave PIC interrupts require an EOI to both slave and master.
    if (vector >= 40 && vector <= 47) {
        outb(0xA0, 0x20);
    }
    outb(0x20, 0x20);
}
} // namespace

extern "C" bool interrupts_init() {
    u16 current_code_selector = 0;
    __asm__ volatile ("mov %%cs, %0" : "=r"(current_code_selector));

    for (u32 vector = 0; vector < IDT_ENTRIES; ++vector) {
        const u32 stub_address =
            reinterpret_cast<u32>(isr_stub_table[vector]);
        set_idt_gate(vector, stub_address, current_code_selector);
    }

    const IdtRegister idtr = {
        static_cast<u16>(sizeof(idt) - 1),
        reinterpret_cast<u32>(&idt[0])
    };

    __asm__ volatile ("lidt %0" : : "m"(idtr));
    pic_remap_and_mask();

    serial_write("VVFITT OS: IDT loaded with 256 gates\n");
    serial_write("VVFITT OS: PIC remapped to vectors 32-47; IRQs masked\n");
    return true;
}

extern "C" void interrupts_enable_timer_keyboard() {
    // IRQ0 (PIT) and IRQ1 (PS/2 keyboard) only. Mask all other IRQs.
    outb(0x21, 0xFC);
    outb(0xA1, 0xFF);
    serial_write("VVFITT OS: PIC enabled IRQ0 timer and IRQ1 keyboard\n");
}

extern "C" void interrupts_enable_cpu() {
    __asm__ volatile ("sti");
}

extern "C" void interrupt_dispatch(InterruptFrame* frame) {
    if (frame == nullptr) {
        serial_write("VVFITT OS: ERROR - null interrupt frame\n");
        for (;;) {
            __asm__ volatile ("cli; hlt");
        }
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

    if (frame->vector >= 32 && frame->vector <= 47) {
        send_pic_eoi(frame->vector);
    }

    serial_write("VVFITT OS: FATAL - unexpected interrupt or exception\n");
    for (;;) {
        __asm__ volatile ("cli; hlt");
    }
}

extern "C" bool interrupts_test() {
    software_interrupt_count = 0;
    __asm__ volatile ("int $0x30");
    return software_interrupt_count == 1;
}
