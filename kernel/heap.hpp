#pragma once

using u32 = unsigned int;

extern "C" bool heap_init();
extern "C" void* heap_alloc(u32 size);
extern "C" void heap_free(void* pointer);
extern "C" u32 heap_free_bytes();
extern "C" bool heap_self_test();
