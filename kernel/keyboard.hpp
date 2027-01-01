#pragma once

// Initialize the legacy PS/2 keyboard interface and enable scan-code reporting.
extern "C" bool keyboard_init();

// Called by the interrupt dispatcher for hardware IRQ1.
extern "C" void keyboard_interrupt_handler();

// Read one translated ASCII character from the keyboard ring buffer.
// Returns false when no character is ready.
extern "C" bool keyboard_read_char(char* output);

// Test the scan-code translator and ring buffer without physical key presses.
extern "C" bool keyboard_test();
