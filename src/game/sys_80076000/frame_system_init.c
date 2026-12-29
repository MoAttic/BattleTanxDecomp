#include "ultra64.h"
#include "game/sys_80076000.h"
#include "game/mapped_calls.h"
#include "game/mapped_data.h"
#include "game/frame_lists.h"
#include "include_asm.h"

#include "game/video_fade.h"

#include "game/cart_boot.h"
#include "shared/bt_span_1000_code_8007c700.h"
#include "shared/bt_span_1000_code_80114520.h"

/**
 * Set up the task and the buffers of both frames and load the frame setup list.
 */
void frameSystemInit(void) {
    u16 index;
    u32 size;
    SchedulerTask *task;
    OSTask *work;
    FrameSlot *slot;
    FrameLists *frames = (FrameLists *)&D_auto_801B4AF0;

    bzero(D_auto_80000400, 0x70800);
    D_auto_801B4BF9 = 1;
    D_801257C8 = frames;
    frameSetLists(frames);
    for (index = 0; index < 2; index++) {
        task = &frames->tasks[index];
        work = &task->task;
        work->t.type = M_GFXTASK;
        work->t.flags = 0;
        work->t.ucode_boot = D_8010E160;
        work->t.ucode_boot_size = (u32)D_8010E230 - (u32)D_8010E160;
        work->t.ucode = D_8010E230;
        work->t.ucode_size = 0x1000;
        work->t.ucode_data = (u64 *)&D_auto_801452A0;
        work->t.ucode_data_size = 0x800;
        work->t.dram_stack = (u64 *)&D_auto_802E17F0;
        work->t.dram_stack_size = 0x400;
        work->t.output_buff = (u64 *)&D_auto_802E27F0;
        work->t.output_buff_size = (u64 *)&D_auto_802F27F0;
        work->t.yield_data_ptr = (u64 *)&D_auto_802E1BF0;
        work->t.yield_data_size = 0xC00;
        slot = &frames->slots[index];
        slot->heap.vertices = (u32)&D_auto_803271F0 + index * 0x200;
        slot->commands = (u32)&D_auto_8031AFF0 + index * 0x100;
        slot->main = (u32)&D_auto_8030AFF0 + index * 0x8000;
        slot->overlay = (u32)&D_auto_8031B1F0 + index * 0x6000;
        slot->auxiliary = (u32)&D_auto_8030A7F0 + index * 0x400;
        slot->heap.matrices = (u32)&D_auto_802F27F0 + index * 0xC000;
        matrixBuildPacked((void *)slot->heap.matrices);
    }
    frames->pixels = D_auto_80000400;
    frames->stride = 0x12C00;
    frames->available = -1;
    frames->rendering = -1;
    frames->queued = -1;
    frames->displayed = -1;
    frames->index = 0;
    frames->task = NULL;
    size = (u32)&D_auto_B00D7360 - (u32)&D_auto_B00D7040;
    if (size >= (u32)&D_auto_803EF980 - (u32)&D_auto_803C8880) {
    }
    D_auto_801257C0 = &D_auto_803C8880;
    cartDmaRead((s32)&D_auto_B00D7040, (s32)D_auto_801257C0, size);
}
