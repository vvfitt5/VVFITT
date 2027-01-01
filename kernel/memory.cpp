// VVFITT OS - basic physical frame allocator.
//
// Uses the Multiboot2 memory map to discover usable RAM. Physical memory is
// divided into 4 KiB frames and tracked with a static bitmap. This first
// implementation deliberately manages only the first 1 GiB of physical RAM.
// The first 1 MiB, kernel image, and Multiboot2 information block are reserved.

#include "memory.hpp"

using u8 = unsigned char;
using u64 = unsigned long long;

namespace {
constexpr u32 PAGE_SIZE = 4096;
constexpr u32 LOW_MEMORY_LIMIT = 1024 * 1024;
constexpr u32 MAX_MANAGED_BYTES = 1024u * 1024u * 1024u;
constexpr u32 MAX_FRAMES = MAX_MANAGED_BYTES / PAGE_SIZE;
constexpr u32 BITMAP_WORDS = MAX_FRAMES / 32;

constexpr u32 MULTIBOOT2_TAG_END = 0;
constexpr u32 MULTIBOOT2_TAG_MEMORY_MAP = 6;
constexpr u32 MULTIBOOT2_MEMORY_AVAILABLE = 1;

struct Multiboot2InfoHeader {
    u32 total_size;
    u32 reserved;
};

struct Multiboot2Tag {
    u32 type;
    u32 size;
};

struct Multiboot2MemoryMapTag {
    u32 type;
    u32 size;
    u32 entry_size;
    u32 entry_version;
};

struct __attribute__((packed)) Multiboot2MemoryMapEntry {
    u64 address;
    u64 length;
    u32 type;
    u32 reserved;
};

u32 frame_bitmap[BITMAP_WORDS];
u32 highest_frame = 0;
u32 available_frame_count = 0;
bool allocator_ready = false;

bool frame_is_used(u32 frame) {
    const u32 word = frame / 32;
    const u32 bit = frame % 32;
    return (frame_bitmap[word] & (1u << bit)) != 0;
}

void mark_frame_used(u32 frame) {
    const u32 mask = 1u << (frame % 32);
    u32& word = frame_bitmap[frame / 32];

    if ((word & mask) == 0) {
        word |= mask;
        if (available_frame_count > 0) {
            --available_frame_count;
        }
    }
}

void mark_frame_free(u32 frame) {
    const u32 mask = 1u << (frame % 32);
    u32& word = frame_bitmap[frame / 32];

    if ((word & mask) != 0) {
        word &= ~mask;
        ++available_frame_count;
    }
}

void reserve_range(u64 start_address, u64 end_address) {
    if (end_address <= start_address) {
        return;
    }

    u64 first = start_address / PAGE_SIZE;
    u64 last = (end_address + PAGE_SIZE - 1) / PAGE_SIZE;

    if (first >= MAX_FRAMES) {
        return;
    }
    if (last > MAX_FRAMES) {
        last = MAX_FRAMES;
    }

    for (u64 frame = first; frame < last; ++frame) {
        mark_frame_used(static_cast<u32>(frame));
    }
}

void add_available_range(u64 start_address, u64 length) {
    if (length == 0 || start_address + length < start_address) {
        return;
    }

    u64 end_address = start_address + length;
    if (end_address <= LOW_MEMORY_LIMIT) {
        return;
    }
    if (start_address < LOW_MEMORY_LIMIT) {
        start_address = LOW_MEMORY_LIMIT;
    }
    if (start_address >= MAX_MANAGED_BYTES) {
        return;
    }
    if (end_address > MAX_MANAGED_BYTES) {
        end_address = MAX_MANAGED_BYTES;
    }

    const u64 first = (start_address + PAGE_SIZE - 1) / PAGE_SIZE;
    const u64 last = end_address / PAGE_SIZE;
    if (last <= first) {
        return;
    }

    for (u64 frame = first; frame < last; ++frame) {
        mark_frame_free(static_cast<u32>(frame));
    }

    if (last > highest_frame) {
        highest_frame = static_cast<u32>(last);
    }
}
} // namespace

extern "C" bool memory_init(
    u32 multiboot_info_address,
    u32 kernel_start,
    u32 kernel_end
) {
    for (u32 i = 0; i < BITMAP_WORDS; ++i) {
        frame_bitmap[i] = 0xFFFFFFFFu; // All frames start reserved.
    }

    highest_frame = 0;
    available_frame_count = 0;
    allocator_ready = false;

    if (multiboot_info_address == 0) {
        return false;
    }

    const auto* const info =
        reinterpret_cast<const Multiboot2InfoHeader*>(multiboot_info_address);
    const u32 total_size = info->total_size;

    // Reject implausible or overflowing boot-information blocks.
    if (total_size < 16 || total_size > 16u * 1024u * 1024u ||
        multiboot_info_address > 0xFFFFFFFFu - total_size) {
        return false;
    }

    const u8* const bytes = reinterpret_cast<const u8*>(multiboot_info_address);
    u32 offset = 8;
    bool found_memory_map = false;

    while (offset + sizeof(Multiboot2Tag) <= total_size) {
        const auto* const tag =
            reinterpret_cast<const Multiboot2Tag*>(bytes + offset);

        if (tag->size < sizeof(Multiboot2Tag) ||
            tag->size > total_size - offset) {
            return false;
        }

        if (tag->type == MULTIBOOT2_TAG_END) {
            break;
        }

        if (tag->type == MULTIBOOT2_TAG_MEMORY_MAP) {
            if (tag->size < sizeof(Multiboot2MemoryMapTag)) {
                return false;
            }

            const auto* const map =
                reinterpret_cast<const Multiboot2MemoryMapTag*>(tag);
            if (map->entry_size < sizeof(Multiboot2MemoryMapEntry)) {
                return false;
            }

            u32 entry_offset = offset + sizeof(Multiboot2MemoryMapTag);
            const u32 tag_end = offset + tag->size;

            while (entry_offset + map->entry_size <= tag_end) {
                const auto* const entry =
                    reinterpret_cast<const Multiboot2MemoryMapEntry*>(
                        bytes + entry_offset
                    );

                if (entry->type == MULTIBOOT2_MEMORY_AVAILABLE) {
                    add_available_range(entry->address, entry->length);
                }

                entry_offset += map->entry_size;
            }

            found_memory_map = true;
        }

        // Multiboot2 tags are aligned to an 8-byte boundary.
        const u32 next_offset = (offset + tag->size + 7u) & ~7u;
        if (next_offset <= offset || next_offset > total_size) {
            break;
        }
        offset = next_offset;
    }

    if (!found_memory_map || highest_frame == 0) {
        return false;
    }

    // Keep low firmware memory, the running kernel, and boot data unavailable.
    reserve_range(0, LOW_MEMORY_LIMIT);
    reserve_range(kernel_start, kernel_end);
    reserve_range(multiboot_info_address,
                  static_cast<u64>(multiboot_info_address) + total_size);

    allocator_ready = available_frame_count > 0;
    return allocator_ready;
}

extern "C" u32 memory_allocate_frame() {
    if (!allocator_ready) {
        return 0;
    }

    for (u32 frame = LOW_MEMORY_LIMIT / PAGE_SIZE;
         frame < highest_frame; ++frame) {
        if (!frame_is_used(frame)) {
            mark_frame_used(frame);
            return frame * PAGE_SIZE;
        }
    }

    return 0;
}

extern "C" void memory_free_frame(u32 physical_address) {
    if (!allocator_ready || physical_address == 0 ||
        (physical_address % PAGE_SIZE) != 0) {
        return;
    }

    const u32 frame = physical_address / PAGE_SIZE;
    if (frame < LOW_MEMORY_LIMIT / PAGE_SIZE || frame >= highest_frame) {
        return;
    }

    mark_frame_free(frame);
}

extern "C" u32 memory_total_frames() {
    return highest_frame;
}

extern "C" u32 memory_free_frames() {
    return available_frame_count;
}
