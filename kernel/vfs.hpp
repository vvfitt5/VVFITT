#pragma once

using u32 = unsigned int;

constexpr u32 VFS_INVALID_NODE = 0xFFFFFFFFu;

// Persistent filesystem backed by the VVFITT primary IDE disk.
// Fixed 128-entry directory table; each text file occupies one 512-byte sector.
extern "C" bool vfs_init();
extern "C" bool vfs_is_persistent();
extern "C" u32 vfs_disk_capacity_mb();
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
extern "C" bool vfs_was_formatted_this_boot();
extern "C" bool vfs_persistence_test();
