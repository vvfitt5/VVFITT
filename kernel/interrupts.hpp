#pragma once

using u32 = unsigned int;

// Install the 256-entry IDT and remap/mask the legacy PIC.
extern "C" bool interrupts_init();

// Execute a software interrupt and verify it reached the dispatcher.
extern "C" bool interrupts_test();

// Unmask only PIT timer IRQ0 and PS/2 keyboard IRQ1.
extern "C" void interrupts_enable_timer_keyboard();

// Enable CPU maskable interrupts after all handlers are installed.
extern "C" void interrupts_enable_cpu();
