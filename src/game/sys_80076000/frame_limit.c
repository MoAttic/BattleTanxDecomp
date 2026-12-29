#include <ultra64.h>
#include "game/mapped_data.h"
#include "game/frame_lists.h"

s32 frameListsIsFull(void) {
    FrameSlot *slot;
    FrameState *lists;
    s32 full;

    full = 0;
    slot = D_801257C8 + ((((FrameLists *)D_801257C8)->index * 0x18) + 0x90);
    lists = D_801257C8 + 0xD8;
    if ((u32) lists->overlay > (u32) (slot->overlay + 0x5C00)) {
        full = 1;
    }
    return full;
}
