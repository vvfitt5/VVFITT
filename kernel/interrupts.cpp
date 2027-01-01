// VVFITT OS - Interrupt Descriptor Table and legacy PIC setup.
//
// This milestone installs all 256 IDT gates, remaps the PIC away from CPU
// exception vectors, and keeps hardware IRQ lines masked. A software
// interrupt (vector 0x30) exercises the assembly entry/return path.
// Hardware IRQs are NOT enabled until dedicated device handlers exist.

#include "interrupts.hpp"

using u8 = unsigned char;
using u16 = unsigned short;
using u32 = unsigned int;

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

extern "C" void* isr_stub_table[IDT_ENTRIES];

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
    // Save the original masks, remap master/slave PIC vectors, then mask all
    // IRQs until handlers are added in a later milestone.
    const u8 master_mask = inb(0x21);
    const u8 slave_mask = inb(0xA1);
    (void)master_mask;
    (void)slave_mask;

    outb(0x20, 0x11); io_wait();
    outb(0xA0, 0x11); io_wait();
    outb(0x21, 0x20); io_wait(); // Master IRQs: vectors 32..39.
    outb(0xA1, 0x28); io_wait(); // Slave IRQs: vectors 40..47.
    outb(0x21, 0x04); io_wait();
    outb(0xA1, 0x02); io_wait();
    outb(0x21, 0x01); io_wait();
    outb(0xA1, 0x01); io_wait();

    outb(0x21, 0xFF); // Keep all master IRQs masked.
    outb(0xA1, 0xFF); // Keep all slave IRQs masked.
}

void set_idt_gate(u32 vector, u32 address, u16 code_selector) {
    idt[vector].offset_low = static_cast<u16>(address & 0xFFFFu);
    idt[vector].selector = code_selector;
    idt[vector].zero = 0;
    idt[vector].type_attributes = 0x8E; // Present, ring 0, 32-bit interrupt gate.
    idt[vector].offset_high = static_cast<u16>((address >> 16) & 0xFFFFu);
}

void serial_write(const char* text) {
    constexpr u16 COM1 = 0x3F8;
    if (text == nullptr) return;

    while (*text != '\0') {
        while ((inb(COM1 + 5) & 0x20) == 0) {
        }
        if (*text == '\n') {
            while ((inb(COM1 + 5) & 0x20) == 0) {
            }
            outb(COM1, '\r');
        }
        outb(COM1, static_cast<u8>(*text++));
    }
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

    // Load the IDT before changing the PIC configuration.
    __asm__ volatile ("lidt %0" : : "m"(idtr));
    pic_remap_and_mask();

    serial_write("VVFITT OS: IDT loaded with 256 gates\n");
    serial_write("VVFITT OS: PIC remapped to vectors 32-47; IRQs masked\n");
    return true;
}

extern "C" void interrupt_dispatch(InterruptFrame* frame) {
    if (frame == nullptr) {
        serial_write("VVFITT OS: ERROR - null interrupt frame\n");
        for (;;) {
            __asm__ volatile ("hlt");
        }
    }

    if (frame->vector == SOFTWARE_TEST_VECTOR) {
        ++software_interrupt_count;
        serial_write("VVFITT OS: software interrupt 0x30 handled\n");
        return;
    }

    // A hardware IRQ should never arrive while all PIC lines are masked.
    // Acknowledge it defensively, then stop: no device handler exists yet.
    if (frame->vector >= 32 && frame->vector <= 47) {
        if (frame->vector >= 40) {
            outb(0xA0, 0x20);
        }
        outb(0x20, 0x20);
    }

    serial_write("VVFITT OS: FATAL - unexpected interrupt or exception\n");
    for (;;) {
        __asm__ volatile ("hlt");
    }
}

extern "C" bool interrupts_test() {
    software_interrupt_count = 0;
    __asm__ volatile ("int $0x30");
    return software_interrupt_count == 1;
}
