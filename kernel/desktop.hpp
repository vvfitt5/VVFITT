#pragma once
using u32 = unsigned int;
extern "C" bool desktop_init(u32 multiboot_info);
extern "C" void desktop_start();
extern "C" void desktop_handle_key(char key);
extern "C" void desktop_update();
extern "C" bool desktop_self_test();
