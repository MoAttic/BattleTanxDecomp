#include "ultra64.h"
#include "game/sys_80076000.h"
#include "game/mapped_calls.h"
#include "game/mapped_data.h"
#include "game/frame_lists.h"
#include "include_asm.h"

#include "game/video_fade.h"

/**
 * Close the display lists of the frame and hand it to the scheduler.
 * @return TODO
 */
u16 *frameSubmitFramebuffer(void) {
    FrameSlot *slot;
    FrameCursors *cursors;
    Gfx *commands;
    u16 *framebuffer;

    frameAcquireBuffer();
    framebuffer = frameBufferPixels(((FrameLists *)D_801257C8)->available);
    slot = &((FrameLists *)D_801257C8)->slots[((FrameLists *)D_801257C8)->index];
    cursors = (FrameCursors *)((FrameLists *)D_801257C8)->lists;
    commands = (Gfx *)slot->commands;
    commands = frameBuildFillCommands(slot, commands);
    gSPEndDisplayList(cursors->main++);
    gSPEndDisplayList(cursors->overlay++);
    gSPEndDisplayList(cursors->auxiliary++);
    if ((u32)cursors->main > slot->main + 0x8000) {
    }
    if ((u32)cursors->overlay > slot->overlay + 0x6000) {
    }
    if ((u32)cursors->auxiliary > slot->auxiliary + 0x400) {
    }
    gSPDisplayList(commands++, slot->main);
    gSPDisplayList(commands++, slot->overlay);
    gSPDisplayList(commands++, slot->auxiliary);
    commands = frameFinishAndSendTask((s32 *)slot, commands);
    return framebuffer;
}
