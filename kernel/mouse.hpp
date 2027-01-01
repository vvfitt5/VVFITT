#pragma once
using u8 = unsigned char;
using u32 = unsigned int;
extern "C" bool mouse_init();
extern "C" void mouse_interrupt_handler();
extern "C" void mouse_get_state(int* x, int* y, u8* buttons);
extern "C" bool mouse_self_test();
