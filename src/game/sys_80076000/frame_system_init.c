#include "ultra64.h"
#include "game/sys_80076000.h"
#include "game/mapped_calls.h"
#include "game/mapped_data.h"
#include "game/frame_lists.h"
#include "include_asm.h"

#include "game/video_fade.h"

#ifdef NON_MATCHING
#include "game/cart_boot.h"
#include "shared/bt_span_1000_code_8007c700.h"
#include "shared/bt_span_1000_code_80114520.h"

void frameSystemInit(void) {
    u16 index;
    u32 size;
    void *slot;
    u8 *frame;
    void *temp_v0;

    frame = (u8 *)&D_auto_801B4AF0;
    bzero(D_auto_80000400, 0x70800);
    D_auto_801B4BF9 = 1;
    D_801257C8 = &D_auto_801B4AF0;
    frameSetLists(frame);
    index = 0;
loop_1:
    if (index < 2U) {
        temp_v0 = frame + (index * 0x48);
        (*(s32 *)((u8 *)(temp_v0) + 0)) = 1;
        (*(s32 *)((u8 *)(temp_v0) + 4)) = 0;
        (*(s32 **)((u8 *)(temp_v0) + 8)) = &D_8010E160;
        (*(s32 *)((u8 *)(temp_v0) + 0xC)) = (s32) (((u8 *)&D_8010E230) - ((u8 *)&D_8010E160));
        (*(s32 **)((u8 *)(temp_v0) + 0x10)) = &D_8010E230;
        (*(s32 *)((u8 *)(temp_v0) + 0x14)) = 0x1000;
        (*(s32 **)((u8 *)(temp_v0) + 0x18)) = &D_auto_801452A0;
        (*(s32 *)((u8 *)(temp_v0) + 0x1C)) = 0x800;
        (*(s32 **)((u8 *)(temp_v0) + 0x20)) = &D_auto_802E17F0;
        (*(s32 *)((u8 *)(temp_v0) + 0x24)) = 0x400;
        (*(s32 **)((u8 *)(temp_v0) + 0x28)) = &D_auto_802E27F0;
        (*(s32 **)((u8 *)(temp_v0) + 0x2C)) = &D_auto_802F27F0;
        (*(s32 **)((u8 *)(temp_v0) + 0x38)) = &D_auto_802E1BF0;
        (*(s32 *)((u8 *)(temp_v0) + 0x3C)) = 0xC00;
        slot = frame + ((index * 0x18) + 0x90);
        (*(void **)((u8 *)(slot) + 0x10)) = (void *) ((u8 *)&D_auto_803271F0 + ((u32) index << 9));
        (*(void **)((u8 *)(slot) + 0)) = (void *) ((u8 *)&D_auto_8031AFF0 + ((u32) index << 8));
        (*(void **)((u8 *)(slot) + 4)) = (void *) ((u8 *)&D_auto_8030AFF0 + ((u32) index << 0xF));
        (*(void **)((u8 *)(slot) + 8)) = (void *) ((u8 *)&D_auto_8031B1F0 + (index * 0x6000));
        (*(void **)((u8 *)(slot) + 0xC)) = (void *) ((u8 *)&D_auto_8030A7F0 + ((u32) index << 0xA));
        (*(void **)((u8 *)(slot) + 0x14)) = (void *) ((u8 *)&D_auto_802F27F0 + (index * 0xC000));
        matrixBuildPacked((*(void **)((u8 *)(slot) + 0x14)));
        index += 1;
        goto loop_1;
    }
    (*(s32 **)((u8 *)(frame) + 0xCC)) = D_auto_80000400;
    (*(s32 *)((u8 *)(frame) + 0xC8)) = 0x12C00;
    (*(s16 *)((u8 *)(frame) + 0xC0)) = -1;
    (*(s16 *)((u8 *)(frame) + 0xC2)) = -1;
    (*(s16 *)((u8 *)(frame) + 0xC4)) = -1;
    (*(s16 *)((u8 *)(frame) + 0xC6)) = -1;
    (*(s16 *)((u8 *)(frame) + 0xD0)) = 0;
    (*(s32 *)((u8 *)(frame) + 0xD4)) = 0;
    size = (u32)&D_auto_B00D7360 - (u32)&D_auto_B00D7040;
    D_auto_801257C0 = &D_auto_803C8880;
    cartDmaRead((s32)&D_auto_B00D7040, (s32)D_auto_801257C0, size);
}
#else
INCLUDE_ASM("span_1000", frameSystemInit);
#endif
