#pragma once
using u32 = unsigned int;

extern "C" bool graphics_init(u32 multiboot_info);
extern "C" u32 graphics_width();
extern "C" u32 graphics_height();
extern "C" bool graphics_ready();
extern "C" void gfx_clear(u32 color);
extern "C" void gfx_rect(int x, int y, int width, int height, u32 color);
extern "C" void gfx_text(int x, int y, const char* text, u32 color, u32 scale);
extern "C" void gfx_pixel(int x, int y, u32 color);
extern "C" u32 gfx_get_pixel(int x, int y);
