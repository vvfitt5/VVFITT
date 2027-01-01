#pragma once

using u32 = unsigned int;

// Initialize the physical frame allocator from the Multiboot2 memory map.
// The allocator manages 4 KiB frames below its configured 1 GiB limit.
extern "C" bool memory_init(
    u32 multiboot_info_address,
    u32 kernel_start,
    u32 kernel_end
);

// Return one free 4 KiB physical frame, or 0 if none is available.
extern "C" u32 memory_allocate_frame();

// Return a previously allocated frame to the free pool.
extern "C" void memory_free_frame(u32 physical_address);

extern "C" u32 memory_total_frames();
extern "C" u32 memory_free_frames();
