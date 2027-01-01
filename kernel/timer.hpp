#pragma once

using u32 = unsigned int;

// Program the PIT channel 0 to generate periodic IRQ0 interrupts.
extern "C" bool timer_init();

// Called by the interrupt dispatcher for hardware IRQ0.
extern "C" void timer_interrupt_handler();

// Number of timer ticks since timer_init().
extern "C" u32 timer_get_ticks();
