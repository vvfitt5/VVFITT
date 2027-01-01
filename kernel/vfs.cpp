// VVFITT OS - fixed-capacity RAM filesystem for the desktop preview.
// This is an in-memory VFS, not persistent disk storage. A reboot resets it.

#include "vfs.hpp"

using u8 = unsigned char;

namespace {
constexpr u32 MAX_NODES = 32;
constexpr u32 NAME_CAPACITY = 24;
constexpr u32 DATA_CAPACITY = 192;

struct Node {
    bool used;
    bool directory;
    u32 parent;
    u32 size;
    char name[NAME_CAPACITY];
    char data[DATA_CAPACITY];
};

Node nodes[MAX_NODES];
bool ready = false;

bool text_equal(const char* a, const char* b) {
    if (a == nullptr || b == nullptr) return false;
    u32 i = 0;
    while (a[i] && b[i]) {
        char ca = a[i], cb = b[i];
        if (ca >= 'a' && ca <= 'z') ca = static_cast<char>(ca - 32);
        if (cb >= 'a' && cb <= 'z') cb = static_cast<char>(cb - 32);
        if (ca != cb) return false;
        ++i;
    }
    return a[i] == b[i];
}

bool valid_name(const char* name) {
    if (name == nullptr || name[0] == '\0') return false;
    u32 length = 0;
    while (name[length]) {
        const char ch = name[length];
        if (ch == '/' || ch == '\\' || ch < 32 || length + 1 >= NAME_CAPACITY) return false;
        ++length;
    }
    return true;
}

void copy_text(char* destination, u32 capacity, const char* source) {
    if (capacity == 0) return;
    u32 i = 0;
    if (source) while (source[i] && i + 1 < capacity) {
        destination[i] = source[i];
        ++i;
    }
    destination[i] = '\0';
}

u32 allocate_node(u32 parent, const char* name, bool directory) {
    if (!ready || parent >= MAX_NODES || !nodes[parent].used ||
        !nodes[parent].directory || !valid_name(name) ||
        vfs_find(parent, name) != VFS_INVALID_NODE) return VFS_INVALID_NODE;

    u32 slot = VFS_INVALID_NODE;
    for (u32 i = 1; i < MAX_NODES; ++i) {
        if (!nodes[i].used) { slot = i; break; }
    }
    if (slot == VFS_INVALID_NODE) return slot;

    Node& node = nodes[slot];
    node.used = true;
    node.directory = directory;
    node.parent = parent;
    node.size = 0;
    copy_text(node.name, NAME_CAPACITY, name);
    node.data[0] = '\0';
    return slot;
}
} // namespace

extern "C" bool vfs_init() {
    ready = false;
    for (u32 i = 0; i < MAX_NODES; ++i) {
        nodes[i].used = false;
        nodes[i].directory = false;
        nodes[i].parent = VFS_INVALID_NODE;
        nodes[i].size = 0;
        nodes[i].name[0] = '\0';
        nodes[i].data[0] = '\0';
    }

    nodes[0].used = true;
    nodes[0].directory = true;
    nodes[0].parent = 0;
    copy_text(nodes[0].name, NAME_CAPACITY, "ROOT");
    ready = true;

    u32 home = VFS_INVALID_NODE, docs = VFS_INVALID_NODE, system = VFS_INVALID_NODE;
    if (!vfs_create_directory(0, "HOME", &home) ||
        !vfs_create_directory(0, "DOCS", &docs) ||
        !vfs_create_directory(0, "SYSTEM", &system)) {
        ready = false;
        return false;
    }

    u32 file = VFS_INVALID_NODE;
    if (!vfs_create_file(home, "WELCOME.TXT", &file) ||
        !vfs_write_text(file, "WELCOME TO VVFITT OS.\nYOUR FILES LIVE IN RAM FOR THIS PREVIEW.")) {
        ready = false;
        return false;
    }
    if (!vfs_create_file(docs, "README.TXT", &file) ||
        !vfs_write_text(file, "VVFITT OS RAM FILE SYSTEM\nCREATE FILES AND FOLDERS IN THE FILE MANAGER.\nFILES RESET WHEN THE VM REBOOTS.")) {
        ready = false;
        return false;
    }
    if (!vfs_create_file(home, "NOTES.TXT", &file) ||
        !vfs_write_text(file, "MY NOTES\nPRESS N TO CREATE A FILE.\nPRESS D TO CREATE A FOLDER.\nPRESS X TO DELETE THE SELECTED ITEM.")) {
        ready = false;
        return false;
    }
    return true;
}

extern "C" u32 vfs_root() { return ready ? 0u : VFS_INVALID_NODE; }

extern "C" u32 vfs_parent(u32 node) {
    if (!ready || node >= MAX_NODES || !nodes[node].used) return VFS_INVALID_NODE;
    return node == 0 ? 0 : nodes[node].parent;
}

extern "C" u32 vfs_find(u32 parent, const char* name) {
    if (!ready || parent >= MAX_NODES || !nodes[parent].used ||
        !nodes[parent].directory || name == nullptr) return VFS_INVALID_NODE;
    for (u32 i = 1; i < MAX_NODES; ++i) {
        if (nodes[i].used && nodes[i].parent == parent && text_equal(nodes[i].name, name))
            return i;
    }
    return VFS_INVALID_NODE;
}

extern "C" u32 vfs_child_count(u32 parent) {
    if (!ready || parent >= MAX_NODES || !nodes[parent].used || !nodes[parent].directory) return 0;
    u32 count = 0;
    for (u32 i = 1; i < MAX_NODES; ++i)
        if (nodes[i].used && nodes[i].parent == parent) ++count;
    return count;
}

extern "C" u32 vfs_child_at(u32 parent, u32 index) {
    if (!ready || parent >= MAX_NODES || !nodes[parent].used || !nodes[parent].directory)
        return VFS_INVALID_NODE;
    for (u32 i = 1; i < MAX_NODES; ++i) {
        if (nodes[i].used && nodes[i].parent == parent) {
            if (index == 0) return i;
            --index;
        }
    }
    return VFS_INVALID_NODE;
}

extern "C" bool vfs_is_directory(u32 node) {
    return ready && node < MAX_NODES && nodes[node].used && nodes[node].directory;
}

extern "C" const char* vfs_name(u32 node) {
    return ready && node < MAX_NODES && nodes[node].used ? nodes[node].name : "";
}

extern "C" const char* vfs_data(u32 node) {
    return ready && node < MAX_NODES && nodes[node].used && !nodes[node].directory
        ? nodes[node].data : "";
}

extern "C" u32 vfs_size(u32 node) {
    return ready && node < MAX_NODES && nodes[node].used && !nodes[node].directory
        ? nodes[node].size : 0;
}

extern "C" bool vfs_create_directory(u32 parent, const char* name, u32* created_node) {
    if (!ready) return false;
    const u32 node = allocate_node(parent, name, true);
    if (node == VFS_INVALID_NODE) return false;
    if (created_node) *created_node = node;
    return true;
}

extern "C" bool vfs_create_file(u32 parent, const char* name, u32* created_node) {
    if (!ready) return false;
    const u32 node = allocate_node(parent, name, false);
    if (node == VFS_INVALID_NODE) return false;
    if (created_node) *created_node = node;
    return true;
}

extern "C" bool vfs_write_text(u32 node, const char* text) {
    if (!ready || node >= MAX_NODES || !nodes[node].used ||
        nodes[node].directory || text == nullptr) return false;
    u32 length = 0;
    while (text[length] && length + 1 < DATA_CAPACITY) ++length;
    for (u32 i = 0; i <= length; ++i) nodes[node].data[i] = text[i];
    nodes[node].size = length;
    return true;
}

extern "C" bool vfs_read_text(u32 node, char* output, u32 capacity) {
    if (!ready || node >= MAX_NODES || !nodes[node].used ||
        nodes[node].directory || output == nullptr || capacity == 0) return false;
    copy_text(output, capacity, nodes[node].data);
    return true;
}

extern "C" bool vfs_remove(u32 node) {
    if (!ready || node == 0 || node >= MAX_NODES || !nodes[node].used) return false;
    if (nodes[node].directory && vfs_child_count(node) != 0) return false;
    nodes[node].used = false;
    nodes[node].size = 0;
    nodes[node].name[0] = '\0';
    nodes[node].data[0] = '\0';
    return true;
}

extern "C" u32 vfs_used_bytes() {
    if (!ready) return 0;
    u32 total = 0;
    for (u32 i = 1; i < MAX_NODES; ++i)
        if (nodes[i].used && !nodes[i].directory) total += nodes[i].size;
    return total;
}

extern "C" bool vfs_self_test() {
    if (!ready) return false;
    u32 directory = VFS_INVALID_NODE, file = VFS_INVALID_NODE;
    if (!vfs_create_directory(0, "SELFTEST", &directory)) return false;
    if (!vfs_create_file(directory, "CHECK.TXT", &file)) {
        vfs_remove(directory);
        return false;
    }
    if (!vfs_write_text(file, "VVFITT RAMFS PASS")) return false;
    char buffer[32] = {};
    const bool read_ok = vfs_read_text(file, buffer, sizeof(buffer)) &&
                         text_equal(buffer, "VVFITT RAMFS PASS");
    const bool file_removed = vfs_remove(file);
    const bool directory_removed = vfs_remove(directory);
    return read_ok && file_removed && directory_removed;
}
