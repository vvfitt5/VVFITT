#pragma once

using u32 = unsigned int;

// Install the 256-entry IDT and remap/mask the legacy PIC.
extern "C" bool interrupts_init();

// Execute a software interrupt and verify it reached the dispatcher.
extern "C" bool interrupts_test();
