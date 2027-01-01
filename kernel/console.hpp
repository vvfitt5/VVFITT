#pragma once

using u32 = unsigned int;

extern "C" void console_init();
extern "C" void console_clear();
extern "C" void console_put_char(char ch);
extern "C" void console_write(const char* text);
extern "C" void console_write_u32(u32 value);
