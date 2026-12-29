#include "sdk/controller_io.h"
#include "shared/bt_records.h"

s32 pakCountFreePages(OSPfs *storage, s32 *freeBytes) {
    s32 i, pages = 0;
    u16 inode[128];
    s32 result = 0;
    u8 bank;
    s32 first;

    if (!(((OSPfs *)storage)->status & 1)) {
        return 5;
    }
    if (pakVerifyId((OSPfs *)storage) == 2) {
        return 2;
    }
    for (bank = 0; bank < ((OSPfs *)storage)->banks; bank++) {
        result = pakTransferInode((OSPfs *)storage, inode, 0, bank);
        if (result != 0) {
            return result;
        }
        first = bank > 0 ? 1 : ((OSPfs *)storage)->inode_start_page;
        for (i = first; i < 128; i++) {
            if (inode[i] == 3) {
                pages++;
            }
        }
    }
    *freeBytes = pages * 8 * 32;
    return 0;
}
