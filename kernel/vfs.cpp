// VVFITT OS - persistent fixed-table filesystem on the primary IDE disk.
// Disk layout: sector 0 superblock, sectors 1-16 allocation bitmap,
// sectors 17-32 directory table, remaining sectors hold one-sector text files.
// This is a small teaching filesystem, not FAT/NTFS/ext4 and has no journal.

#include "vfs.hpp"
#include "ata.hpp"

using u8 = unsigned char;
using u16 = unsigned short;

namespace {
constexpr u32 MAX_NODES = 128;
constexpr u32 NAME_CAPACITY = 24;
constexpr u32 DATA_CAPACITY = 4096;
constexpr u32 BITMAP_START = 1;
constexpr u32 BITMAP_SECTORS = 16;
constexpr u32 DIRECTORY_START = 17;
constexpr u32 DIRECTORY_SECTORS = 16;
constexpr u32 DATA_START = 33;
constexpr u32 MAX_MANAGED_SECTORS = 65536;

struct __attribute__((packed)) Superblock {
    u8 magic[8];
    u32 version;
    u32 total_sectors;
    u32 bitmap_start;
    u32 bitmap_sectors;
    u32 directory_start;
    u32 directory_sectors;
    u32 data_start;
    u8 reserved[476];
};

struct __attribute__((packed)) DiskNode {
    u8 used;
    u8 type;
    u16 parent;
    char name[NAME_CAPACITY];
    u32 size;
    u32 data_lba;
    u32 sector_count;
    u8 reserved[24];
};

struct Node {
    bool used;
    bool directory;
    u32 parent;
    u32 size;
    u32 data_lba;
    u32 sector_count;
    char name[NAME_CAPACITY];
    char data[DATA_CAPACITY];
};

static_assert(sizeof(Superblock) == ATA_SECTOR_SIZE, "Superblock must be one sector");
static_assert(sizeof(DiskNode) == 64, "Directory entries must be 64 bytes");
static_assert(sizeof(DiskNode) * MAX_NODES == DIRECTORY_SECTORS * ATA_SECTOR_SIZE,
              "Directory table must fill its reserved sectors");

Node nodes[MAX_NODES];
DiskNode disk_nodes[MAX_NODES];
u8 allocation_bitmap[BITMAP_SECTORS * ATA_SECTOR_SIZE];
u32 total_sectors = 0;
bool ready = false;
bool formatted_this_boot = false;

const u8 DISK_MAGIC[8] = {'V','V','F','I','T','T','D','K'};

void copy_text(char* destination, u32 capacity, const char* source) {
    if (capacity == 0) return;
    u32 i = 0;
    if (source) while (source[i] && i + 1 < capacity) {
        destination[i] = source[i];
        ++i;
    }
    destination[i] = '\0';
}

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

bool bitmap_get(u32 lba) {
    return (allocation_bitmap[lba / 8u] & (1u << (lba % 8u))) != 0;
}

void bitmap_set(u32 lba, bool used) {
    const u8 mask = static_cast<u8>(1u << (lba % 8u));
    u8& byte = allocation_bitmap[lba / 8u];
    if (used) byte = static_cast<u8>(byte | mask);
    else byte = static_cast<u8>(byte & static_cast<u8>(~mask));
}

bool save_bitmap() {
    for (u32 i = 0; i < BITMAP_SECTORS; ++i) {
        if (!ata_write_sector(BITMAP_START + i,
                              allocation_bitmap + i * ATA_SECTOR_SIZE)) return false;
    }
    return true;
}

bool save_directory() {
    for (u32 i = 0; i < MAX_NODES; ++i) {
        DiskNode& disk = disk_nodes[i];
        const Node& node = nodes[i];
        disk.used = node.used ? 1 : 0;
        disk.type = node.directory ? 1 : 0;
        disk.parent = static_cast<u16>(node.parent);
        copy_text(disk.name, NAME_CAPACITY, node.name);
        disk.size = node.size;
        disk.data_lba = node.data_lba;
        disk.sector_count = node.sector_count;
    }
    const u8* bytes = reinterpret_cast<const u8*>(disk_nodes);
    for (u32 i = 0; i < DIRECTORY_SECTORS; ++i) {
        if (!ata_write_sector(DIRECTORY_START + i, bytes + i * ATA_SECTOR_SIZE))
            return false;
    }
    return true;
}

bool blank_sector(const u8* bytes) {
    for (u32 i = 0; i < ATA_SECTOR_SIZE; ++i)
        if (bytes[i] != 0) return false;
    return true;
}

bool write_superblock() {
    Superblock block = {};
    for (u32 i = 0; i < 8; ++i) block.magic[i] = DISK_MAGIC[i];
    block.version = 1;
    block.total_sectors = total_sectors;
    block.bitmap_start = BITMAP_START;
    block.bitmap_sectors = BITMAP_SECTORS;
    block.directory_start = DIRECTORY_START;
    block.directory_sectors = DIRECTORY_SECTORS;
    block.data_start = DATA_START;
    return ata_write_sector(0, reinterpret_cast<const u8*>(&block));
}

bool read_superblock_or_format() {
    u8 sector[ATA_SECTOR_SIZE];
    if (!ata_read_sector(0, sector)) return false;

    if (blank_sector(sector)) {
        total_sectors = ata_sector_count();
        if (total_sectors > MAX_MANAGED_SECTORS) total_sectors = MAX_MANAGED_SECTORS;
        if (total_sectors <= DATA_START + 1) return false;

        for (u32 i = 0; i < sizeof(allocation_bitmap); ++i) allocation_bitmap[i] = 0;
        for (u32 lba = 0; lba < DATA_START; ++lba) bitmap_set(lba, true);
        for (u32 i = 0; i < MAX_NODES; ++i) {
            nodes[i] = {};
            disk_nodes[i] = {};
        }
        nodes[0].used = true;
        nodes[0].directory = true;
        nodes[0].parent = 0;
        copy_text(nodes[0].name, NAME_CAPACITY, "ROOT");

        if (!save_bitmap() || !save_directory() || !write_superblock()) return false;
        formatted_this_boot = true;
        return true;
    }

    const Superblock* block = reinterpret_cast<const Superblock*>(sector);
    for (u32 i = 0; i < 8; ++i)
        if (block->magic[i] != DISK_MAGIC[i]) return false;
    if (block->version != 1 ||
        block->bitmap_start != BITMAP_START ||
        block->bitmap_sectors != BITMAP_SECTORS ||
        block->directory_start != DIRECTORY_START ||
        block->directory_sectors != DIRECTORY_SECTORS ||
        block->data_start != DATA_START ||
        block->total_sectors <= DATA_START ||
        block->total_sectors > MAX_MANAGED_SECTORS ||
        block->total_sectors > ata_sector_count()) return false;

    total_sectors = block->total_sectors;
    formatted_this_boot = false;
    return true;
}

bool load_disk_tables() {
    for (u32 i = 0; i < BITMAP_SECTORS; ++i) {
        if (!ata_read_sector(BITMAP_START + i,
                             allocation_bitmap + i * ATA_SECTOR_SIZE)) return false;
    }
    u8* bytes = reinterpret_cast<u8*>(disk_nodes);
    for (u32 i = 0; i < DIRECTORY_SECTORS; ++i) {
        if (!ata_read_sector(DIRECTORY_START + i, bytes + i * ATA_SECTOR_SIZE))
            return false;
    }

    for (u32 i = 0; i < MAX_NODES; ++i) {
        const DiskNode& disk = disk_nodes[i];
        Node& node = nodes[i];
        node = {};
        if (disk.used == 0) continue;
        if (disk.used != 1 || disk.type > 1 || disk.parent >= MAX_NODES ||
            disk.size >= DATA_CAPACITY) return false;

        bool terminated = false;
        for (u32 n = 0; n < NAME_CAPACITY; ++n)
            if (disk.name[n] == '\0') { terminated = true; break; }
        if (!terminated) return false;

        node.used = true;
        node.directory = disk.type == 1;
        node.parent = disk.parent;
        node.size = disk.size;
        node.data_lba = disk.data_lba;
        node.sector_count = disk.sector_count;
        copy_text(node.name, NAME_CAPACITY, disk.name);
        node.data[0] = '\0';

        if (node.directory) {
            if (node.size != 0 || node.data_lba != 0 || node.sector_count != 0) return false;
        } else if (node.size != 0) {
            const u32 needed = (node.size + ATA_SECTOR_SIZE - 1u) / ATA_SECTOR_SIZE;
            if (node.size >= DATA_CAPACITY || node.sector_count < needed ||
                node.data_lba < DATA_START ||
                node.data_lba + node.sector_count > total_sectors) return false;
            u32 copied = 0;
            for (u32 part = 0; part < node.sector_count && copied < node.size; ++part) {
                if (!bitmap_get(node.data_lba + part)) return false;
                u8 sector[ATA_SECTOR_SIZE];
                if (!ata_read_sector(node.data_lba + part, sector)) return false;
                for (u32 n = 0; n < ATA_SECTOR_SIZE && copied < node.size; ++n)
                    node.data[copied++] = static_cast<char>(sector[n]);
            }
            node.data[node.size] = '\0';
        } else if (node.data_lba != 0 || node.sector_count != 0) {
            return false;
        }
    }

    if (!nodes[0].used || !nodes[0].directory || nodes[0].parent != 0)
        return false;
    for (u32 i = 1; i < MAX_NODES; ++i) {
        if (nodes[i].used &&
            (!nodes[nodes[i].parent].used || !nodes[nodes[i].parent].directory))
            return false;
    }
    return true;
}

u32 allocate_data_run(u32 required) {
    if (required == 0 || required > total_sectors - DATA_START) return 0;
    u32 run_start = 0;
    u32 run_length = 0;
    for (u32 lba = DATA_START; lba < total_sectors; ++lba) {
        if (!bitmap_get(lba)) {
            if (run_length == 0) run_start = lba;
            ++run_length;
            if (run_length == required) return run_start;
        } else {
            run_length = 0;
        }
    }
    return 0;
}

u32 allocate_node(u32 parent, const char* name, bool directory) {
    if (!ready || parent >= MAX_NODES || !nodes[parent].used ||
        !nodes[parent].directory || !valid_name(name) ||
        vfs_find(parent, name) != VFS_INVALID_NODE) return VFS_INVALID_NODE;

    u32 slot = VFS_INVALID_NODE;
    for (u32 i = 1; i < MAX_NODES; ++i)
        if (!nodes[i].used) { slot = i; break; }
    if (slot == VFS_INVALID_NODE) return slot;

    Node saved = nodes[slot];
    nodes[slot] = {};
    nodes[slot].used = true;
    nodes[slot].directory = directory;
    nodes[slot].parent = parent;
    nodes[slot].data_lba = 0;
    nodes[slot].sector_count = 0;
    copy_text(nodes[slot].name, NAME_CAPACITY, name);
    if (!save_directory()) {
        nodes[slot] = saved;
        return VFS_INVALID_NODE;
    }
    return slot;
}

bool add_default_items() {
    u32 home = VFS_INVALID_NODE, docs = VFS_INVALID_NODE, system = VFS_INVALID_NODE;
    u32 file = VFS_INVALID_NODE;
    if (!vfs_create_directory(0, "HOME", &home) ||
        !vfs_create_directory(0, "DOCS", &docs) ||
        !vfs_create_directory(0, "SYSTEM", &system)) return false;
    if (!vfs_create_file(home, "WELCOME.TXT", &file) ||
        !vfs_write_text(file, "WELCOME TO VVFITT OS.\nYOUR FILES ARE SAVED ON THE VIRTUAL DISK.")) return false;
    if (!vfs_create_file(docs, "README.TXT", &file) ||
        !vfs_write_text(file, "VVFITT OS DISK FILE SYSTEM\nFILES ARE STORED IN VVFITT-DATA.IMG.")) return false;
    if (!vfs_create_file(system, "PERSIST.OK", &file) ||
        !vfs_write_text(file, "VVFITT PERSISTENCE TEST")) return false;
    if (!vfs_create_file(home, "NOTES.TXT", &file) ||
        !vfs_write_text(file, "MY NOTES\nPRESS N TO CREATE A FILE.\nPRESS D TO CREATE A FOLDER.\nPRESS E TO EDIT.")) return false;
    return true;
}
} // namespace

extern "C" bool vfs_init() {
    ready = false;
    formatted_this_boot = false;
    for (u32 i = 0; i < MAX_NODES; ++i) nodes[i] = {};
    if (!ata_is_ready() || !read_superblock_or_format()) return false;
    if (!load_disk_tables()) return false;
    ready = true;
    if (formatted_this_boot && !add_default_items()) {
        ready = false;
        return false;
    }
    return true;
}

extern "C" bool vfs_is_persistent() { return ready; }
extern "C" u32 vfs_disk_capacity_mb() {
    return ready ? (total_sectors / 2048u) : 0;
}
extern "C" u32 vfs_root() { return ready ? 0u : VFS_INVALID_NODE; }

extern "C" u32 vfs_parent(u32 node) {
    if (!ready || node >= MAX_NODES || !nodes[node].used) return VFS_INVALID_NODE;
    return node == 0 ? 0 : nodes[node].parent;
}

extern "C" u32 vfs_find(u32 parent, const char* name) {
    if (!ready || parent >= MAX_NODES || !nodes[parent].used ||
        !nodes[parent].directory || name == nullptr) return VFS_INVALID_NODE;
    for (u32 i = 1; i < MAX_NODES; ++i)
        if (nodes[i].used && nodes[i].parent == parent && text_equal(nodes[i].name, name))
            return i;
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
    if (text[length] != '\0') return false;

    const u32 old_lba = nodes[node].data_lba;
    const u32 old_sectors = nodes[node].sector_count;
    if (length == 0) {
        const u32 old_size = nodes[node].size;
        char old_data[DATA_CAPACITY];
        copy_text(old_data, sizeof(old_data), nodes[node].data);
        nodes[node].data_lba = 0;
        nodes[node].sector_count = 0;
        nodes[node].size = 0;
        nodes[node].data[0] = '\0';
        if (!save_directory()) {
            nodes[node].data_lba = old_lba;
            nodes[node].sector_count = old_sectors;
            nodes[node].size = old_size;
            copy_text(nodes[node].data, DATA_CAPACITY, old_data);
            return false;
        }
        for (u32 i = 0; i < old_sectors; ++i) bitmap_set(old_lba + i, false);
        return old_sectors == 0 || save_bitmap();
    }

    const u32 needed = (length + ATA_SECTOR_SIZE - 1u) / ATA_SECTOR_SIZE;
    const u32 new_lba = allocate_data_run(needed);
    if (new_lba == 0) return false;
    for (u32 i = 0; i < needed; ++i) bitmap_set(new_lba + i, true);
    if (!save_bitmap()) {
        for (u32 i = 0; i < needed; ++i) bitmap_set(new_lba + i, false);
        return false;
    }

    u32 copied = 0;
    bool data_ok = true;
    for (u32 part = 0; part < needed; ++part) {
        u8 sector[ATA_SECTOR_SIZE] = {};
        for (u32 i = 0; i < ATA_SECTOR_SIZE && copied < length; ++i)
            sector[i] = static_cast<u8>(text[copied++]);
        if (!ata_write_sector(new_lba + part, sector)) {
            data_ok = false;
            break;
        }
    }
    if (!data_ok) {
        for (u32 i = 0; i < needed; ++i) bitmap_set(new_lba + i, false);
        save_bitmap();
        return false;
    }

    const u32 old_size = nodes[node].size;
    char old_data[DATA_CAPACITY];
    copy_text(old_data, sizeof(old_data), nodes[node].data);

    nodes[node].data_lba = new_lba;
    nodes[node].sector_count = needed;
    nodes[node].size = length;
    copy_text(nodes[node].data, DATA_CAPACITY, text);
    if (!save_directory()) {
        nodes[node].data_lba = old_lba;
        nodes[node].sector_count = old_sectors;
        nodes[node].size = old_size;
        copy_text(nodes[node].data, DATA_CAPACITY, old_data);
        for (u32 i = 0; i < needed; ++i) bitmap_set(new_lba + i, false);
        save_bitmap();
        return false;
    }

    for (u32 i = 0; i < old_sectors; ++i) bitmap_set(old_lba + i, false);
    if (old_sectors != 0 && !save_bitmap()) return false;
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

    const u32 old_lba = nodes[node].data_lba;
    const u32 old_sectors = nodes[node].sector_count;
    Node old = nodes[node];
    nodes[node] = {};
    if (!save_directory()) {
        nodes[node] = old;
        return false;
    }
    for (u32 i = 0; i < old_sectors; ++i) bitmap_set(old_lba + i, false);
    if (old_sectors != 0 && !save_bitmap()) return false;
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
    const bool write_ok = vfs_write_text(file, "VVFITT DISKFS PASS");
    char buffer[32] = {};
    const bool read_ok = write_ok && vfs_read_text(file, buffer, sizeof(buffer)) &&
                         text_equal(buffer, "VVFITT DISKFS PASS");
    const bool file_removed = vfs_remove(file);
    const bool directory_removed = vfs_remove(directory);
    return read_ok && file_removed && directory_removed;
}

extern "C" bool vfs_was_formatted_this_boot() {
    return ready && formatted_this_boot;
}

extern "C" bool vfs_persistence_test() {
    if (!ready) return false;
    const u32 system_dir = vfs_find(vfs_root(), "SYSTEM");
    if (system_dir == VFS_INVALID_NODE) return false;
    const u32 marker = vfs_find(system_dir, "PERSIST.OK");
    if (marker == VFS_INVALID_NODE || vfs_is_directory(marker)) return false;
    return text_equal(vfs_data(marker), "VVFITT PERSISTENCE TEST");
}
