#pragma once
using u32 = unsigned int;
extern "C" bool interrupts_init();
extern "C" bool interrupts_test();
extern "C" void interrupts_enable_timer_keyboard_mouse(bool mouse_available);
extern "C" void interrupts_enable_cpu();
