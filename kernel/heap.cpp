// VVFITT OS - bounded 64 KiB kernel heap.
//
// This is a small first-fit allocator over a statically reserved kernel heap.
// It supports 16-byte aligned allocations, splitting, freeing and coalescing.
// It is not a virtual-memory manager and cannot grow beyond this heap region.

using u8 = unsigned char;
using u32 = unsigned int;

namespace {
constexpr u32 HEAP_BYTES = 64u * 1024u;
constexpr u32 HEAP_MAGIC = 0x56484654u;
constexpr u32 ALIGNMENT = 16;

struct __attribute__((aligned(16))) HeapBlock {
    u32 size;
    u32 magic;
    HeapBlock* next;
    u32 is_free;
};

alignas(16) u8 heap_region[HEAP_BYTES];
HeapBlock* first_block = nullptr;
bool heap_ready = false;

u32 align_up(u32 value) {
    return (value + (ALIGNMENT - 1u)) & ~(ALIGNMENT - 1u);
}

void merge_with_next(HeapBlock* block) {
    if (block == nullptr || block->next == nullptr || block->next->is_free == 0) {
        return;
    }

    HeapBlock* next = block->next;
    if (next->magic != HEAP_MAGIC) {
        return;
    }

    block->size += static_cast<u32>(sizeof(HeapBlock)) + next->size;
    block->next = next->next;
    next->magic = 0;
}

bool pointer_in_heap(const void* pointer) {
    const u32 address = reinterpret_cast<u32>(pointer);
    const u32 start = reinterpret_cast<u32>(&heap_region[0]);
    const u32 end = start + HEAP_BYTES;
    return address >= start + sizeof(HeapBlock) && address < end;
}
} // namespace

extern "C" bool heap_init() {
    first_block = reinterpret_cast<HeapBlock*>(&heap_region[0]);
    first_block->size = HEAP_BYTES - static_cast<u32>(sizeof(HeapBlock));
    first_block->magic = HEAP_MAGIC;
    first_block->next = nullptr;
    first_block->is_free = 1;
    heap_ready = true;
    return true;
}

extern "C" void* heap_alloc(u32 requested_size) {
    if (!heap_ready || requested_size == 0 ||
        requested_size > HEAP_BYTES - sizeof(HeapBlock)) {
        return nullptr;
    }

    const u32 size = align_up(requested_size);
    for (HeapBlock* block = first_block; block != nullptr; block = block->next) {
        if (block->magic != HEAP_MAGIC) {
            return nullptr;
        }
        if (block->is_free == 0 || block->size < size) {
            continue;
        }

        const u32 remaining = block->size - size;
        if (remaining >= sizeof(HeapBlock) + ALIGNMENT) {
            auto* split = reinterpret_cast<HeapBlock*>(
                reinterpret_cast<u8*>(block + 1) + size
            );
            split->size = remaining - static_cast<u32>(sizeof(HeapBlock));
            split->magic = HEAP_MAGIC;
            split->next = block->next;
            split->is_free = 1;

            block->next = split;
            block->size = size;
        }

        block->is_free = 0;
        return static_cast<void*>(block + 1);
    }

    return nullptr;
}

extern "C" void heap_free(void* pointer) {
    if (!heap_ready || pointer == nullptr || !pointer_in_heap(pointer)) {
        return;
    }

    HeapBlock* previous = nullptr;
    for (HeapBlock* block = first_block; block != nullptr; block = block->next) {
        if (block->magic != HEAP_MAGIC) {
            return;
        }

        if (static_cast<void*>(block + 1) == pointer) {
            if (block->is_free != 0) {
                return; // Ignore double-free attempts.
            }

            block->is_free = 1;
            merge_with_next(block);
            if (previous != nullptr && previous->is_free != 0) {
                merge_with_next(previous);
            }
            return;
        }
        previous = block;
    }
}

extern "C" u32 heap_free_bytes() {
    if (!heap_ready) {
        return 0;
    }

    u32 total = 0;
    for (HeapBlock* block = first_block; block != nullptr; block = block->next) {
        if (block->magic != HEAP_MAGIC) {
            return 0;
        }
        if (block->is_free != 0) {
            total += block->size;
        }
    }
    return total;
}

extern "C" bool heap_self_test() {
    if (!heap_ready || heap_alloc(0) != nullptr) {
        return false;
    }

    const u32 before = heap_free_bytes();
    void* first = heap_alloc(17);
    void* second = heap_alloc(100);
    void* third = heap_alloc(512);

    if (first == nullptr || second == nullptr || third == nullptr) {
        if (first != nullptr) heap_free(first);
        if (second != nullptr) heap_free(second);
        if (third != nullptr) heap_free(third);
        return false;
    }

    const bool aligned =
        (reinterpret_cast<u32>(first) % ALIGNMENT) == 0 &&
        (reinterpret_cast<u32>(second) % ALIGNMENT) == 0 &&
        (reinterpret_cast<u32>(third) % ALIGNMENT) == 0;

    static_cast<u8*>(first)[0] = 0xA5;
    static_cast<u8*>(second)[0] = 0x5A;
    static_cast<u8*>(third)[0] = 0x3C;
    const bool data_ok =
        static_cast<u8*>(first)[0] == 0xA5 &&
        static_cast<u8*>(second)[0] == 0x5A &&
        static_cast<u8*>(third)[0] == 0x3C;

    heap_free(second);
    heap_free(first);
    heap_free(third);

    // Adjacent free blocks must coalesce back into the original free region.
    return aligned && data_ok && heap_free_bytes() == before;
}
