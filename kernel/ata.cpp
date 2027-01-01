// VVFITT OS - polled ATA PIO driver for the primary IDE master.
#include "ata.hpp"

using u16 = unsigned short;

namespace {
constexpr u16 DATA = 0x1F0;
constexpr u16 SECTOR_COUNT = 0x1F2;
constexpr u16 LBA_LOW = 0x1F3;
constexpr u16 LBA_MID = 0x1F4;
constexpr u16 LBA_HIGH = 0x1F5;
constexpr u16 DRIVE_HEAD = 0x1F6;
constexpr u16 STATUS_COMMAND = 0x1F7;
constexpr u16 ALT_STATUS_CONTROL = 0x3F6;

constexpr u8 STATUS_ERR = 0x01;
constexpr u8 STATUS_DRQ = 0x08;
constexpr u8 STATUS_DF = 0x20;
constexpr u8 STATUS_BSY = 0x80;
constexpr u32 POLL_LIMIT = 2000000u;

bool ready = false;
u32 sectors = 0;

inline void outb(u16 port, u8 value) {
    __asm__ volatile ("outb %0, %1" : : "a"(value), "Nd"(port));
}
inline u8 inb(u16 port) {
    u8 value;
    __asm__ volatile ("inb %1, %0" : "=a"(value) : "Nd"(port));
    return value;
}
inline void outw(u16 port, u16 value) {
    __asm__ volatile ("outw %0, %1" : : "a"(value), "Nd"(port));
}
inline u16 inw(u16 port) {
    u16 value;
    __asm__ volatile ("inw %1, %0" : "=a"(value) : "Nd"(port));
    return value;
}
void io_delay() {
    (void)inb(ALT_STATUS_CONTROL);
    (void)inb(ALT_STATUS_CONTROL);
    (void)inb(ALT_STATUS_CONTROL);
    (void)inb(ALT_STATUS_CONTROL);
}

bool wait_not_busy() {
    for (u32 i = 0; i < POLL_LIMIT; ++i) {
        const u8 status = inb(STATUS_COMMAND);
        if (status == 0 || status == 0xFF) return false;
        if ((status & STATUS_BSY) == 0) {
            if ((status & (STATUS_ERR | STATUS_DF)) != 0) return false;
            return true;
        }
    }
    return false;
}

bool wait_data_request() {
    for (u32 i = 0; i < POLL_LIMIT; ++i) {
        const u8 status = inb(STATUS_COMMAND);
        if (status == 0 || status == 0xFF) return false;
        if ((status & (STATUS_ERR | STATUS_DF)) != 0) return false;
        if ((status & STATUS_BSY) == 0 && (status & STATUS_DRQ) != 0) return true;
    }
    return false;
}

bool wait_command_complete() {
    for (u32 i = 0; i < POLL_LIMIT; ++i) {
        const u8 status = inb(STATUS_COMMAND);
        if (status == 0 || status == 0xFF) return false;
        if ((status & STATUS_BSY) == 0) {
            if ((status & (STATUS_ERR | STATUS_DF)) != 0) return false;
            return true;
        }
    }
    return false;
}

void select_lba(u32 lba) {
    outb(DRIVE_HEAD, static_cast<u8>(0xE0u | ((lba >> 24) & 0x0Fu)));
    io_delay();
}
} // namespace

extern "C" bool ata_init() {
    ready = false;
    sectors = 0;

    // Disable ATA device interrupts; commands are completed by polling.
    outb(ALT_STATUS_CONTROL, 0x02);
    outb(DRIVE_HEAD, 0xA0); // Primary master for IDENTIFY DEVICE.
    io_delay();
    outb(SECTOR_COUNT, 0);
    outb(LBA_LOW, 0);
    outb(LBA_MID, 0);
    outb(LBA_HIGH, 0);
    outb(STATUS_COMMAND, 0xEC); // IDENTIFY DEVICE

    const u8 initial_status = inb(STATUS_COMMAND);
    if (initial_status == 0 || initial_status == 0xFF) return false;
    if (!wait_not_busy()) return false;
    if (inb(LBA_MID) != 0 || inb(LBA_HIGH) != 0) return false; // Not ATA.

    if (!wait_data_request()) return false;
    u16 identify[256];
    for (u32 i = 0; i < 256; ++i) identify[i] = inw(DATA);
    if (!wait_command_complete()) return false;

    if ((identify[49] & 0x0200u) == 0) return false; // Require LBA support.
    sectors = static_cast<u32>(identify[60]) |
              (static_cast<u32>(identify[61]) << 16);
    // This driver uses LBA28 commands.
    if (sectors == 0 || sectors > 0x10000000u) {
        if (sectors == 0) return false;
        sectors = 0x10000000u;
    }

    ready = true;
    return true;
}

extern "C" bool ata_is_ready() { return ready; }
extern "C" u32 ata_sector_count() { return ready ? sectors : 0; }

extern "C" bool ata_read_sector(u32 lba, u8* buffer) {
    if (!ready || buffer == nullptr || lba >= sectors || lba >= 0x10000000u)
        return false;
    if (!wait_not_busy()) return false;
    select_lba(lba);
    outb(SECTOR_COUNT, 1);
    outb(LBA_LOW, static_cast<u8>(lba));
    outb(LBA_MID, static_cast<u8>(lba >> 8));
    outb(LBA_HIGH, static_cast<u8>(lba >> 16));
    outb(STATUS_COMMAND, 0x20); // READ SECTORS
    if (!wait_data_request()) return false;

    for (u32 i = 0; i < 256; ++i) {
        const u16 word = inw(DATA);
        buffer[i * 2] = static_cast<u8>(word & 0xFFu);
        buffer[i * 2 + 1] = static_cast<u8>(word >> 8);
    }
    return wait_command_complete();
}

extern "C" bool ata_write_sector(u32 lba, const u8* buffer) {
    if (!ready || buffer == nullptr || lba >= sectors || lba >= 0x10000000u)
        return false;
    if (!wait_not_busy()) return false;
    select_lba(lba);
    outb(SECTOR_COUNT, 1);
    outb(LBA_LOW, static_cast<u8>(lba));
    outb(LBA_MID, static_cast<u8>(lba >> 8));
    outb(LBA_HIGH, static_cast<u8>(lba >> 16));
    outb(STATUS_COMMAND, 0x30); // WRITE SECTORS
    if (!wait_data_request()) return false;

    for (u32 i = 0; i < 256; ++i) {
        const u16 word = static_cast<u16>(buffer[i * 2]) |
                         (static_cast<u16>(buffer[i * 2 + 1]) << 8);
        outw(DATA, word);
    }
    if (!wait_command_complete()) return false;

    outb(STATUS_COMMAND, 0xE7); // FLUSH CACHE
    return wait_command_complete();
}

extern "C" bool ata_self_test() {
    if (!ready || sectors < 128u) return false;
    u8 sector[ATA_SECTOR_SIZE];
    return ata_read_sector(0, sector);
}
