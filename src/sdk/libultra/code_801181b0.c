#include "sdk/pak_identity.h"
#include <ultra64.h>
#include "sdk/libultra.h"


s32 pakCheckIdPageB(OSPfs *pak) {
    s32 i;
    u16 sum, inverse;
    Header original, repaired;
    s32 result;
    Header *id;

    if (pak->activebank) {
        pak->activebank = 0;
        result = pakSelectBank(pak);
        if (result) {
            return result;
        }
    }
    result = pakReadPage(pak->queue, pak->channel, 1, &original);
    if (result) {
        return result;
    }
    pakChecksumId(&original, &sum, &inverse);
    id = &original;
    if (id->checksum != sum || id->invertedChecksum != inverse) {
        result = pakRestoreId(pak, id);
        if (result == 10) {
            result = pakRepairId(pak, id, &repaired);
            if (result) {
                return result;
            }
            id = &repaired;
        } else if (result) {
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
    return 0;
}
