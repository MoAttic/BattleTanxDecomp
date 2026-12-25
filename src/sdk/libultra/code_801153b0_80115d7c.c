#include "sdk/pak_directory.h"

/**
 * Read or write the inode table of a controller pak bank.
 *
 * @behavior Writing stores the checksum in the first byte pair and writes the table and its mirror. Reading checks
 * the checksum: a bad table is read again from the mirror and written back, a good one refreshes the mirror.
 */
s32 pakTransferInode(OSPfs *pak, u16 *inode, u8 direction, u8 bank) {
    u8 sum;
    s32 i;
    s32 result;
    s32 offset;
    u8 *address;

    if (pak->activebank != 0) {
        pak->activebank = 0;
        result = pakSelectBank(pak);
        if (result != 0) {
            return result;
        }
    }
    offset = bank > 0 ? 1 : pak->inode_start_page;
    if (direction == OS_WRITE) {
        ((PakInode *)inode)->page[0].parts.index = pakSumBytes((u8 *)(((PakInode *)inode)->page + offset), (128 - offset) * 2);
    }
    for (i = 0; i < 8; i++) {
        address = (u8 *)((PakInode *)inode)->page + i * 32;
        if (direction == OS_WRITE) {
            result = pakWritePage(pak->queue, pak->channel, pak->inode_table + bank * 8 + i, address, 0);
            result = pakWritePage(pak->queue, pak->channel, pak->minode_table + bank * 8 + i, address, 0);
        } else {
            result = pakReadPage(pak->queue, pak->channel, pak->inode_table + bank * 8 + i, address);
        }
        if (result != 0) {
            return result;
        }
    }
    if (direction == OS_READ) {
        sum = pakSumBytes((u8 *)(((PakInode *)inode)->page + offset), (128 - offset) * 2);
        if (((PakInode *)inode)->page[0].parts.index != sum) {
            for (i = 0; i < 8; i++) {
                address = (u8 *)((PakInode *)inode)->page + i * 32;
                result = pakReadPage(pak->queue, pak->channel, pak->minode_table + bank * 8 + i, address);
            }
            if (((PakInode *)inode)->page[0].parts.index != sum) {
                return PFS_ERR_INCONSISTENT;
            }
            for (i = 0; i < 8; i++) {
                address = (u8 *)((PakInode *)inode)->page + i * 32;
                result = pakWritePage(pak->queue, pak->channel, pak->inode_table + bank * 8 + i, address, 0);
            }
        } else {
            for (i = 0; i < 8; i++) {
                address = (u8 *)((PakInode *)inode)->page + i * 32;
                result = pakWritePage(pak->queue, pak->channel, pak->minode_table + bank * 8 + i, address, 0);
            }
        }
    }
    return 0;
}
