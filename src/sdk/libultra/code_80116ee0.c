#include "sdk/pak_directory.h"

/**
 * Check a controller pak and repair its directory and inode tables.
 *
 * @behavior Clear each directory entry that is half written or whose page chain is broken or shared, then rebuild
 * the inode table of every bank from the chains of the remaining files and record whether an entry was cleared.
 */
s32 pakRepairDirectory(OSPfs *pak) {
    s32 i;
    s32 result;
    PakPage next;
    PakPage rebuilt[128];
    PakPage inode[128];
    PakEntry entry;
    PakPage heads[16];
    PakReferenceMap refs;
    s32 repairs = 0;
    u8 bank;
    s32 invalid;
    s32 expected;
    s32 offset;
    u8 page;
    PakPage link;

    result = pakVerifyId(pak);
    if (result == PFS_ERR_NEW_PACK) {
        result = pakCheckIdPageA(pak);
    }
    if (result != 0) {
        return result;
    }
    result = pakMapInodeReferences(pak, &refs);
    if (result != 0) {
        return result;
    }
    for (i = 0; i < pak->dir_size; i++) {
        result = pakReadPage(pak->queue, pak->channel, pak->dir_table + i, &entry);
        if (result != 0) {
            return result;
        }
        if (entry.company != 0 && entry.game != 0) {
            next = entry.first;
            invalid = 0;
            expected = 0;
            bank = 0xFF;
            while (next.value >= pak->inode_start_page && next.parts.bank < pak->banks && next.parts.index > 0 &&
                   next.parts.index < 128) {
                if (bank != next.parts.bank) {
                    bank = next.parts.bank;
                    result = pakTransferInode(pak, (u16 *)inode, OS_READ, bank);
                    if (result != 0 && result != PFS_ERR_INCONSISTENT) {
                        return result;
                    }
                }
                invalid = pakCountInodeReferences(pak, next, &refs) - expected;
                if (invalid != 0) {
                    break;
                }
                expected = 1;
                next = inode[next.parts.index];
            }
            if (invalid != 0 || next.value != PFS_EOF) {
                entry.company = 0;
                entry.game = 0;
                entry.first.value = 0;
                entry.status = 0;
                entry.checksum = 0;
                if (pak->activebank != 0) {
                    pak->activebank = 0;
                    result = pakSelectBank(pak);
                    if (result != 0) {
                        return result;
                    }
                }
                result = pakWritePage(pak->queue, pak->channel, pak->dir_table + i, &entry, 0);
                if (result != 0) {
                    return result;
                }
                repairs++;
            }
        } else if (entry.company != 0 || entry.game != 0) {
            entry.company = 0;
            entry.game = 0;
            entry.first.value = 0;
            entry.status = 0;
            entry.checksum = 0;
            if (pak->activebank != 0) {
                pak->activebank = 0;
                result = pakSelectBank(pak);
                if (result != 0) {
                    return result;
                }
            }
            result = pakWritePage(pak->queue, pak->channel, pak->dir_table + i, &entry, 0);
            if (result != 0) {
                return result;
            }
            repairs++;
        }
    }
    for (i = 0; i < pak->dir_size; i++) {
        result = pakReadPage(pak->queue, pak->channel, pak->dir_table + i, &entry);
        if (result != 0) {
            return result;
        }
        if (entry.company != 0 && entry.game != 0 && entry.first.value >= (u16)pak->inode_start_page) {
            heads[i].value = entry.first.value;
        } else {
            heads[i].value = 0;
        }
    }
    for (bank = 0; bank < pak->banks; bank++) {
        result = pakTransferInode(pak, (u16 *)inode, OS_READ, bank);
        if (result != 0 && result != PFS_ERR_INCONSISTENT) {
            return result;
        }
        offset = bank > 0 ? 1 : pak->inode_start_page;
        for (i = 0; i < offset; i++) {
            rebuilt[i].value = inode[i].value;
        }
        for (; i < 128; i++) {
            rebuilt[i].value = PFS_PAGE_NOT_USED;
        }
        for (i = 0; i < pak->dir_size; i++) {
            while (heads[i].parts.bank == bank && heads[i].value >= (u16)pak->inode_start_page) {
                page = heads[i].parts.index;
                link = inode[page];
                rebuilt[page] = link;
                heads[i] = link;
            }
        }
        result = pakTransferInode(pak, (u16 *)rebuilt, OS_WRITE, bank);
        if (result != 0) {
            return result;
        }
    }
    if (repairs != 0) {
        pak->status |= PFS_CORRUPTED;
    } else {
        pak->status &= ~PFS_CORRUPTED;
    }
    return 0;
}
