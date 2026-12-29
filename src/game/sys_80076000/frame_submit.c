#include "ultra64.h"
#include "game/sys_80076000.h"
#include "game/mapped_calls.h"
#include "game/mapped_data.h"
#include "game/frame_lists.h"
#include "include_asm.h"

#include "game/video_fade.h"

#ifdef NON_MATCHING
u16 *frameSubmitFramebuffer(void) {
    void *sp10;
    void *sp14;
    void *sp18;
    u16 *framebuffer;
    void *sp20;
    void *temp_v0;
    void *temp_v0_2;
    void *temp_v0_3;
    void *temp_v1;
    void *temp_v1_2;
    void *temp_v1_3;
    void *temp_v1_4;

    frameAcquireBuffer();
    framebuffer = frameBufferPixels(((FrameLists *)D_801257C8)->available);
    temp_v1 = D_801257C8 + (((*(u16 *)((u8 *)(D_801257C8) + 0xD0)) * 0x18) + 0x90);
    sp10 = temp_v1;
    sp14 = D_801257C8 + 0xD8;
    sp18 = (*(void **)((u8 *)(sp10) + 0));
    sp18 = frameBuildFillCommands(sp10, sp18);
    temp_v1_2 = (*(void **)((u8 *)(sp14) + 0));
    (*(void **)((u8 *)(sp14) + 0)) = (void *) (temp_v1_2 + 8);
    sp20 = temp_v1_2;
    (*(s32 *)((u8 *)(sp20) + 0)) = 0xB8000000;
    (*(s32 *)((u8 *)(sp20) + 4)) = 0;
    temp_v1_3 = (*(void **)((u8 *)(sp14) + 4));
    (*(void **)((u8 *)(sp14) + 4)) = (void *) (temp_v1_3 + 8);
    sp20 = temp_v1_3;
    (*(s32 *)((u8 *)(sp20) + 0)) = 0xB8000000;
    (*(s32 *)((u8 *)(sp20) + 4)) = 0;
    temp_v1_4 = (*(void **)((u8 *)(sp14) + 8));
    (*(void **)((u8 *)(sp14) + 8)) = (void *) (temp_v1_4 + 8);
    sp20 = temp_v1_4;
    (*(s32 *)((u8 *)(sp20) + 0)) = 0xB8000000;
    (*(s32 *)((u8 *)(sp20) + 4)) = 0;
    if ((u32) ((*(s32 *)((u8 *)(temp_v1) + 4)) + 0x8000) < (u32) (*(void **)((u8 *)(sp14) + 0))) {

    }
    if ((u32) ((*(s32 *)((u8 *)(sp10) + 8)) + 0x6000) < (u32) (*(void **)((u8 *)(sp14) + 4))) {

    }
    if ((u32) ((*(s32 *)((u8 *)(sp10) + 0xC)) + 0x400) < (u32) (*(void **)((u8 *)(sp14) + 8))) {

    }
    temp_v0 = sp18;
    sp18 = temp_v0 + 8;
    sp20 = temp_v0;
    (*(s32 *)((u8 *)(temp_v0) + 0)) = 0x06000000;
    (*(s32 *)((u8 *)(temp_v0) + 4)) = (s32) (*(s32 *)((u8 *)(sp10) + 4));
    temp_v0_2 = sp18;
    sp18 = temp_v0_2 + 8;
    sp20 = temp_v0_2;
    (*(s32 *)((u8 *)(temp_v0_2) + 0)) = 0x06000000;
    (*(s32 *)((u8 *)(temp_v0_2) + 4)) = (s32) (*(s32 *)((u8 *)(sp10) + 8));
    temp_v0_3 = sp18;
    sp18 = temp_v0_3 + 8;
    sp20 = temp_v0_3;
    (*(s32 *)((u8 *)(temp_v0_3) + 0)) = 0x06000000;
    (*(s32 *)((u8 *)(temp_v0_3) + 4)) = (s32) (*(s32 *)((u8 *)(sp10) + 0xC));
    sp18 = frameFinishAndSendTask(sp10, sp18);
    return framebuffer;
}
#else
INCLUDE_ASM("span_1000", frameSubmitFramebuffer);
#endif
