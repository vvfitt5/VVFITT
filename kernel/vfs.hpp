#pragma once

using u32 = unsigned int;

constexpr u32 VFS_INVALID_NODE = 0xFFFFFFFFu;

// Small in-memory filesystem for the desktop preview.
// Contents live in RAM and are reset on reboot until a disk driver is added.
extern "C" bool vfs_init();
extern "C" u32 vfs_root();
extern "C" u32 vfs_parent(u32 node);
extern "C" u32 vfs_find(u32 parent, const char* name);
extern "C" u32 vfs_child_count(u32 parent);
extern "C" u32 vfs_child_at(u32 parent, u32 index);
extern "C" bool vfs_is_directory(u32 node);
extern "C" const char* vfs_name(u32 node);
extern "C" const char* vfs_data(u32 node);
extern "C" u32 vfs_size(u32 node);
extern "C" bool vfs_create_directory(u32 parent, const char* name, u32* created_node);
extern "C" bool vfs_create_file(u32 parent, const char* name, u32* created_node);
extern "C" bool vfs_write_text(u32 node, const char* text);
extern "C" bool vfs_read_text(u32 node, char* output, u32 capacity);
extern "C" bool vfs_remove(u32 node);
extern "C" u32 vfs_used_bytes();
extern "C" bool vfs_self_test();
