#include "sdk/pak_directory.h"

/**
 * Read or write part of a controller pak file.
 *
 * @behavior Refuse a range that is not whole 32 byte blocks, follow the page chain of the file to the offset, transfer
 * each block and mark a written file.
 */
s32 pakTransferFileRange(OSPfs *pak, s32 index, u8 direction, s32 offset, s32 length, u8 *buffer) {
    s32 result;
    PakEntry entry;
    u16 inode[128];
    PakPage page;
    s32 block;
    s32 blocks;
    u8 *cursor;
    u8 bank;
    u16 address;

    if (index >= pak->dir_size || index < 0) {
        return PFS_ERR_INVALID;
    }
    if (length <= 0 || (length % 32) != 0) {
        return PFS_ERR_INVALID;
    }
    if (offset < 0 || (offset % 32) != 0) {
        return PFS_ERR_INVALID;
    }
    if (!(pak->status & PFS_INITIALIZED)) {
        return PFS_ERR_INVALID;
    }
    if (pakVerifyId(pak) == PFS_ERR_NEW_PACK) {
        return PFS_ERR_NEW_PACK;
    }
    if (pak->activebank != 0) {
        pak->activebank = 0;
        result = pakSelectBank(pak);
        if (result != 0) {
            return result;
        }
    }
    result = pakReadPage(pak->queue, pak->channel, pak->dir_table + index, &entry);
    if (result != 0) {
        return result;
    }
    if (entry.first.value < pak->inode_start_page || entry.first.parts.bank >= pak->banks ||
        entry.first.parts.index <= 0 || entry.first.parts.index >= 128) {
        if (entry.first.value == PFS_EOF) {
            return PFS_ERR_INVALID;
        }
        return PFS_ERR_INCONSISTENT;
    }
    if (direction == OS_READ && !(entry.status & PFS_WRITTEN)) {
        return PFS_ERR_BAD_DATA;
    }
    bank = 0xFF;
    block = offset / 32;
    page = entry.first;
    while (block >= 8) {
        result = pakFollowPage(pak, &bank, inode, &page.value);
        if (result != 0) {
            return result;
        }
        block -= 8;
    }
    blocks = length / 32;
    cursor = buffer;
    while (blocks > 0) {
        if (block == 8) {
            result = pakFollowPage(pak, &bank, inode, &page.value);
            if (result != 0) {
                return result;
            }
            block = 0;
        }
        if (pak->activebank != page.parts.bank) {
            pak->activebank = page.parts.bank;
            result = pakSelectBank(pak);
            if (result != 0) {
                return result;
            }
        }
        address = page.parts.index * 8 + block;
        if (direction == OS_READ) {
            result = pakReadPage(pak->queue, pak->channel, address, cursor);
        } else {
            result = pakWritePage(pak->queue, pak->channel, address, cursor, 0);
        }
        if (result != 0) {
            return result;
        }
        cursor += 32;
        block++;
        blocks--;
    }
    if (direction == OS_WRITE && !(entry.status & PFS_WRITTEN)) {
        entry.status |= PFS_WRITTEN;
        pak->activebank = 0;
        result = pakSelectBank(pak);
        if (result != 0) {
            return result;
        }
        result = pakWritePage(pak->queue, pak->channel, pak->dir_table + index, &entry, 0);
        if (result != 0) {
            return result;
        }
    }
    return 0;
}
