#pragma once

using u8 = unsigned char;
using u32 = unsigned int;

constexpr u32 ATA_SECTOR_SIZE = 512;

extern "C" bool ata_init();
extern "C" bool ata_is_ready();
extern "C" u32 ata_sector_count();
extern "C" bool ata_read_sector(u32 lba, u8* buffer);
extern "C" bool ata_write_sector(u32 lba, const u8* buffer);
extern "C" bool ata_self_test();
