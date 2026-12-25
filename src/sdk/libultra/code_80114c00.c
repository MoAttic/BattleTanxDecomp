#include "sdk/pak_directory.h"
#include "shared/bt_records.h"

s32 pakCountFreePages(Unknown800A979CPart1 *storage, s32 *freeBytes);

/**
 * Create a file on a controller pak.
 *
 * @behavior Refuse a missing code, an existing name or a full pak, chain the free pages of each bank to the file and
 * write its directory entry.
 */
s32 pakCreateFile(OSPfs *pak, u16 company, u32 game, u8 *name, u8 *extension, s32 size, s32 *index) {
    s32 start;
    s32 found;
    s32 tail;
    s32 previousTail = 0;
    s32 i;
    s32 result = 0;
    s32 pages;
    u16 inode[128];
    u16 previous[128];
    PakEntry entry;
    u8 bank;
    u8 previousBank = 0;
    s32 chained = 0;
    s32 freeBytes;
    PakPage first;

    if (company == 0 || game == 0) {
        return PFS_ERR_INVALID;
    }
    pages = (size + 255) / 256;
    if (!(pak->status & PFS_INITIALIZED)) {
        return PFS_ERR_INVALID;
    }
    if (pakVerifyId(pak) == PFS_ERR_NEW_PACK) {
        return PFS_ERR_NEW_PACK;
    }
    result = pakFindEntry(pak, company, game, name, extension, index);
    if (result != 0 && result != PFS_ERR_INVALID) {
        return result;
    }
    if (*index != -1) {
        return PFS_ERR_EXIST;
    }
    result = pakCountFreePages((Unknown800A979CPart1 *)pak, &freeBytes);
    if (size > freeBytes) {
        return PFS_DATA_FULL;
    }
    if (pages != 0) {
        result = pakFindEntry(pak, 0, 0, NULL, NULL, index);
        if (result != 0 && result != PFS_ERR_INVALID) {
            return result;
        }
        if (*index == -1) {
            return PFS_DIR_FULL;
        }
        for (bank = 0; bank < pak->banks; bank++) {
            result = pakTransferInode(pak, inode, OS_READ, bank);
            if (result != 0) {
                return result;
            }
            result = pakFindFreePages(pak, inode, pages, &start, bank, &found, &tail);
            if (result != 0) {
                return result;
            }
            if (start != -1) {
                if (chained == 0) {
                    first.parts.index = start;
                    first.parts.bank = bank;
                } else {
                    ((PakPage *)previous)[previousTail].parts.bank = bank;
                    ((PakPage *)previous)[previousTail].parts.index = start;
                    result = pakTransferInode(pak, previous, OS_WRITE, previousBank);
                    if (result != 0) {
                        return result;
                    }
                }
                for (i = 0; i < 128; i++) {
                    previous[i] = inode[i];
                }
                previousTail = tail;
                previousBank = bank;
                chained++;
                if (pages > found) {
                    pages -= found;
                } else {
                    pages = 0;
                    break;
                }
            }
        }
        if (pages > 0 || start == -1) {
            return PFS_ERR_INCONSISTENT;
        }
        ((PakPage *)previous)[previousTail].parts.bank = bank;
        ((PakPage *)previous)[previousTail].parts.index = start;
        result = pakTransferInode(pak, previous, OS_WRITE, previousBank);
        if (result != 0) {
            return result;
        }
        entry.first = first;
        entry.company = company;
        entry.game = game;
        entry.checksum = 0;
        for (i = 0; i < 16; i++) {
            entry.name[i] = *name++;
        }
        for (i = 0; i < 4; i++) {
            entry.extension[i] = *extension++;
        }
        result = pakWritePage(pak->queue, pak->channel, pak->dir_table + *index, &entry, 0);
        if (result != 0) {
            return result;
        }
        return result;
    }
    return PFS_ERR_INVALID;
}

/**
 * Chain free pages of one inode table for a new file.
 *
 * @behavior Link the free pages of the table in order until the wanted count, clearing each page checksum. Report the
 * first page, the pages found and, when the bank ran out, the last page to continue from.
 */
s32 pakFindFreePages(OSPfs *pak, u16 *inode, s32 wanted, s32 *first, u8 bank, s32 *count, s32 *tail) {
    s32 i;
    s32 start;
    s32 last;
    u8 zero[32];
    s32 j;
    s32 result = 0;
    s32 offset = bank > 0 ? 1 : pak->inode_start_page;

    for (i = offset; i < 128; i++) {
        if (inode[i] == PFS_PAGE_NOT_USED) {
            break;
        }
    }
    if (i == 128) {
        *first = -1;
        return result;
    }
    for (j = 0; j < 32; j++) {
        zero[j] = 0;
    }
    start = i;
    *count = 1;
    last = i;
    i++;
    while (wanted > *count && i < 128) {
        if (inode[i] == PFS_PAGE_NOT_USED) {
            ((PakPage *)inode)[last].parts.bank = bank;
            ((PakPage *)inode)[last].parts.index = i;
            result = pakFillPage(pak, last, zero, bank);
            if (result != 0) {
                return result;
            }
            last = i;
            (*count)++;
        }
        i++;
    }
    *first = start;
    if (i == 128 && wanted > *count) {
        *tail = last;
        return result;
    } else {
        inode[last] = PFS_EOF;
        result = pakFillPage(pak, last, zero, bank);
        *tail = 0;
    }
    return result;
}
