#include "sdk/pak_directory.h"

s32 pakGetFileState(OSPfs *pak, s32 index, OsPfsState *state) {
    s32 result, pages;
    PakPage inode[128];
    PakEntry entry;
    PakPage link;
    s32 i;
    u8 bank, page;

    if (index >= pak->dir_size || index < 0) {
        return PFS_ERR_INVALID;
    }
    if (!(pak->status & 1)) {
        return 5;
    }
    if (pakVerifyId(pak) == 2) {
        return 2;
    }
    if (pak->activebank) {
        pak->activebank = 0;
        result = pakSelectBank(pak);
        if (result) {
            return result;
        }
    }
    result = pakReadPage(pak->queue, pak->channel, pak->dir_table + index, &entry);
    if (result) {
        return result;
    }
    if (!entry.company || !entry.game) {
        return 5;
    }
    if (entry.first.value < pak->inode_start_page) {
        return PFS_ERR_INCONSISTENT;
    }
    pages = 0;
    page = entry.first.parts.index;
    bank = entry.first.parts.bank;
    while (bank < pak->banks) {
        result = pakTransferInode(pak, (u16 *)inode, OS_READ, bank);
        if (result) {
            return result;
        }
        link = inode[page];
        pages++;
        while (link.value >= pak->inode_start_page) {
            pages++;
            link = inode[link.parts.index];
            if (link.parts.bank != bank) {
                bank = link.parts.bank;
                page = link.parts.index;
                break;
            }
        }
        if (link.value == 1) {
            break;
        }
    }
    if (link.value != 1) {
        return PFS_ERR_INCONSISTENT;
    }
    state->file_size = pages << 8;
    state->company_code = entry.company;
    state->game_code = entry.game;
    for (i = 0; i < 16; i++) {
        state->game_name[i] = entry.name[i];
    }
    for (i = 0; i < 4; i++) {
        state->ext_name[i] = entry.extension[i];
    }
    return 0;
}
