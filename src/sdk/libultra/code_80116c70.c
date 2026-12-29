#include "sdk/pak_identity.h"
#include <ultra64.h>
#include "sdk/libultra.h"

void __osSiGetAccess(void);
void __osSiRelAccess(void);

s32 pakInitSystem(void *queue, OSPfs *pak, s32 channel) {
    s32 i;
    s32 result = 0;
    u16 sum, inverse;
    u8 block[32];
    Header *id;
    Header repaired;

    __osSiGetAccess();
    result = pakCheckStatus(queue, channel);
    __osSiRelAccess();
    if (result) {
        return result;
    }
    pak->queue = queue;
    pak->channel = channel;
    pak->status = 0;
    pak->activebank = 0;
    result = pakSelectBank(pak);
    if (result) {
        return result;
    }
    /* The original checks the stack buffer before reading an ID page. */
    pakChecksumId((Header *)block, &sum, &inverse);
    id = (Header *)block;
    if (id->checksum != sum || id->invertedChecksum != inverse) {
        result = pakRestoreId(pak, id);
        if (result) {
            return result;
        }
        /* The original tests the restore result a second time. */
        if (result) {
            return result;
        }
    }
    if (!(id->deviceId & 1)) {
        result = pakRepairId(pak, id, &repaired);
        if (result) {
            return result;
        }
        id = &repaired;
        if (!(id->deviceId & 1)) {
            return 11;
        }
    }
    for (i = 0; i < 32; i++) {
        pak->id[i] = ((u8 *)id)[i];
    }
    pak->version = id->version;
    pak->banks = id->banks;
    pak->inode_start_page = pak->banks * 2 + 3;
    pak->dir_size = 16;
    pak->inode_table = 8;
    pak->minode_table = 8 + pak->banks * 8;
    pak->dir_table = pak->minode_table + pak->banks * 8;
    result = pakReadPage(pak->queue, pak->channel, 7, pak->label);
    if (result) {
        return result;
    }
    result = pakRepairDirectory(pak);
    pak->status |= 1;
    return result;
}
