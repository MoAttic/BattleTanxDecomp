#include "game/scene_visibility.h"
#include "game/billboard.h"
#include "game/unit_actions.h"
#include "game/scene_records.h"
#include "game/model_calls.h"
#include "ultra64.h"
#include "game/sys_80076000.h"
#include "game/mapped_calls.h"
#include "game/mapped_data.h"
#include "shared/bt_externs.h"
#include "game/frame_lists.h"
#include "shared/bt_span_1000_code_8008011c.h"
#include "shared/bt_span_1000_code_80078e30.h"
#include "include_asm.h"

#include <PR/abi.h>
#include "shared/bt_common_types_d507c48987bb.h"
#include "shared/bt_span_1000_code_8007c700.h"

void *frameFinishAndSendTask(s32 *arg0, void *arg1) {
    FrameLists *lists = activeFrameLists;
    Gfx *cmd;
    Gfx *cmd2;
    SchedulerTask *task;
    s32 value;

    task = &lists->tasks[lists->index];
    cmd = arg1;
    arg1 += 8;
    cmd->words.w0 = 0xE9000000;
    cmd->words.w1 = 0;
    cmd2 = arg1;
    arg1 += 8;
    cmd2->words.w0 = 0xB8000000;
    cmd2->words.w1 = 0;
    osWritebackDCacheAll();
    task->task.t.data_ptr = (u64 *)*arg0;
    task->task.t.data_size = (((s32)arg1 - *arg0) >> 3) * 8;
    ((FrameLists *)activeFrameLists)->task = task;
    if (((FrameLists *)activeFrameLists)->available != -1) {
        value = (s32)(((FrameLists *)activeFrameLists)->pixels + ((FrameLists *)activeFrameLists)->available * ((FrameLists *)activeFrameLists)->stride);
    } else {
        value = 0;
    }
    ((FrameLists *)activeFrameLists)->task->framebuffer = value;
    osSendMesg(scratchBufferGet(), (void *)0x29D, 1);
    return arg1;
}
#include <ultra64.h>
#include "game/sys_80076000.h"
#include "shared/bt_records.h"
#include "shared/bt_externs.h"

u32 frameLoadMatrixMain(s32 source, u8 flags, u16 perspNorm) {
    FrameLists *state = activeFrameLists;
    u32 matrix;

    matrix = 0;
    if (state->matrixCursor < ((FrameHeap *)(state->index * sizeof(FrameSlot) + (u8 *)&state->slots[0].heap))->matrices + 0xC000) {
        u32 *cmd;
        u32 *normCmd;

        normCmd = state->lists[0];
        state->lists[0] = normCmd + 2;
        normCmd[0] = 0xBC00000E;
        normCmd[1] = perspNorm;
        matrixPackFixed(source, state->matrixCursor);
        cmd = state->lists[0];
        state->lists[0] = cmd + 2;
        cmd[0] = (flags << 16) | 0x01000040;
        cmd[1] = state->matrixCursor - 0x80000000;
        matrix = state->matrixCursor;
        state->matrixCursor = matrix + 0x40;
    }
    return matrix;
}
u32 frameLoadMatrixOverlay(u32 source, u8 flags, u16 perspNorm)
{
    FrameLists *state = activeFrameLists;
    u32 matrix = 0;

    if (state->matrixCursor < ((FrameHeap *)(state->index * sizeof(FrameSlot) + (u8 *)&state->slots[0].heap))->matrices + 0xC000) {
        u32 *cmd;
        u32 *persp;

        persp = state->lists[1];
        state->lists[1] = persp + 2;
        persp[0] = 0xBC00000E;
        persp[1] = perspNorm;
        matrixPackFixed(source, state->matrixCursor);
        cmd = state->lists[1];
        state->lists[1] = cmd + 2;
        cmd[0] = (flags << 16) | 0x01000040;
        cmd[1] = state->matrixCursor - 0x80000000;
        matrix = state->matrixCursor;
        state->matrixCursor = matrix + 0x40;
    }
    return matrix;
}
void matrixAppendCachedList0(ViewMatrix *source, u8 flags) {
    FrameLists *state = activeFrameLists;
    FrameSlot *bank = &state->slots[state->index];
    u32 matrix = source->fixed;
    u32 *cmd;

    if (matrix == 0) {
        if (state->matrixCursor >= bank->heap.matrices + 0xC000) {
            return;
        }
        matrixPackFixed(source->matrix, (s32 *)state->matrixCursor);
        matrix = state->matrixCursor;
        source->fixed = matrix;
        state->matrixCursor += 0x40;
    }
    cmd = state->lists[0];
    state->lists[0] = cmd + 2;
    cmd[0] = (flags << 16) | 0x01000040;
    cmd[1] = matrix - 0x80000000;
}
void matrixAppendCachedList1(ViewMatrix *matrix, u8 params) {
    FrameLists *ctx = activeFrameLists;
    FrameSlot *bank = &ctx->slots[ctx->index];
    u32 addr = matrix->fixed;
    u32 *cmd;

    if (addr == 0) {
        if (ctx->matrixCursor >= bank->heap.matrices + 0xC000) {
            return;
        }
        matrixPackFixed(matrix, ctx->matrixCursor);
        addr = ctx->matrixCursor;
        matrix->fixed = addr;
        ctx->matrixCursor += 0x40;
    }
    cmd = ctx->lists[1];
    ctx->lists[1] = cmd + 2;
    cmd[0] = (params << 16) | 0x01000040;
    cmd[1] = addr - 0x80000000;
}
void matrixAppendCachedList0Alt(ViewMatrix *source, u8 flags) {
    FrameLists *state = activeFrameLists;
    FrameSlot *bank = &state->slots[state->index];
    u32 matrix = source->fixed;
    u32 *cmd;

    if (matrix == 0) {
        if (state->matrixCursor >= bank->heap.matrices + 0xC000) {
            return;
        }
        matrixPackFixed(source->matrix, (s32 *)state->matrixCursor);
        matrix = state->matrixCursor;
        source->fixed = matrix;
        state->matrixCursor += 0x40;
    }
    cmd = state->lists[0];
    state->lists[0] = cmd + 2;
    cmd[0] = (flags << 16) | 0x01000040;
    cmd[1] = matrix - 0x80000000;
}
void matrixAppendCachedList1Alt(ViewMatrix *matrix, u8 params) {
    u32 addr = matrix->fixed;
    FrameLists *ctx = activeFrameLists;
    FrameSlot *bank = &ctx->slots[ctx->index];
    u32 *cmd;

    if (addr == 0) {
        if (ctx->matrixCursor >= bank->heap.matrices + 0xC000) {
            return;
        }
        matrixPackFixed(matrix, ctx->matrixCursor);
        addr = ctx->matrixCursor;
        matrix->fixed = addr;
        ctx->matrixCursor += 0x40;
    }
    cmd = ctx->lists[1];
    ctx->lists[1] = cmd + 2;
    cmd[0] = (params << 16) | 0x01000040;
    cmd[1] = addr - 0x80000000;
}
void frameLoadProjectionMain(void *view, u16 perspNorm) {
    ViewMatrix *proj = view;
    FrameLists *state = activeFrameLists;
    FrameSlot *bank = &state->slots[state->index];
    u32 matrix = proj->fixed;
    u32 *cmd;
    u32 *cmd2;

    if (matrix == 0) {
        if (state->matrixCursor >= bank->heap.matrices + 0xC000) {
            return;
        }
        matrixPackFixed(proj->matrix, (s32 *)state->matrixCursor);
        matrix = state->matrixCursor;
        proj->fixed = matrix;
        state->matrixCursor += 0x40;
    }
    cmd = state->lists[0];
    state->lists[0] = cmd + 2;
    cmd[0] = 0xBC00000E;
    cmd[1] = perspNorm;
    cmd2 = state->lists[0];
    state->lists[0] = cmd2 + 2;
    cmd2[0] = 0x01030040;
    cmd2[1] = matrix - 0x80000000;
}
void frameLoadProjectionOverlay(ViewMatrix *proj, u16 perspNorm) {
    FrameLists *state = activeFrameLists;
    FrameSlot *bank = &state->slots[state->index];
    u32 matrix = proj->fixed;
    u32 *cmd;
    u32 *cmd2;

    if (matrix == 0) {
        if (state->matrixCursor >= bank->heap.matrices + 0xC000) {
            return;
        }
        matrixPackFixed(proj, state->matrixCursor);
        matrix = state->matrixCursor;
        proj->fixed = matrix;
        state->matrixCursor += 0x40;
    }
    cmd = state->lists[1];
    state->lists[1] = cmd + 2;
    cmd[0] = 0xBC00000E;
    cmd[1] = perspNorm;
    cmd2 = state->lists[1];
    state->lists[1] = cmd2 + 2;
    cmd2[0] = 0x01030040;
    cmd2[1] = matrix - 0x80000000;
}

s32 gfxAppendSlotMatrixList0(s32 params) {
    FrameLists *frame = activeFrameLists;
    Gfx *command = frame->lists[0]++;
    FrameSlot *slot = &frame->slots[frame->index];

    command->words.w0 = ((u32)(u8)params << 16) | 0x01000040U;
    command->words.w1 = slot->heap.matrices - 0x80000000U;
    return slot->heap.matrices;
}

s32 gfxAppendSlotMatrixList1(s32 params) {
    FrameLists *frame = activeFrameLists;
    Gfx *command = frame->lists[1]++;
    FrameSlot *slot = &frame->slots[frame->index];

    command->words.w0 = ((u32)(u8)params << 16) | 0x01000040U;
    command->words.w1 = slot->heap.matrices - 0x80000000U;
    return slot->heap.matrices;
}

void gfxAppendMatrixAddressList0(u32 address, s32 params) {
    FrameLists *frame = activeFrameLists;
    Gfx *command = frame->lists[0]++;

    command->words.w0 = 0x01000040U | ((u32)(u8)params << 16);
    command->words.w1 = address - 0x80000000U;
}
void gfxAppendMatrixAddressList0Alt(u32 address, s32 params) {
    FrameLists *frame = activeFrameLists;
    Gfx *command = frame->lists[0]++;

    command->words.w0 = 0x01000040U | ((u32)(u8)params << 16);
    command->words.w1 = address - 0x80000000U;
}
void gfxAppendPerspNormMatrix(u32 matrix, u8 flags, u16 perspNorm)
{
    FrameLists *state = activeFrameLists;
    u32 *cmd;
    u32 *cmd2;

    cmd = state->lists[0];
    state->lists[0] = cmd + 2;
    cmd[0] = 0xBC00000E;
    cmd[1] = perspNorm;
    cmd2 = state->lists[0];
    state->lists[0] = cmd2 + 2;
    cmd2[0] = (flags << 16) | 0x01000040;
    cmd2[1] = matrix - 0x80000000;
}
u32 matrixPackAppendList0(u32 source, u8 flags) {
    FrameLists *state = activeFrameLists;
    u32 matrix;
    u32 cursor;

    cursor = state->matrixCursor;
    matrix = 0;
    if (((FrameHeap *)(state->index * sizeof(FrameSlot) + (u8 *)&state->slots[0].heap))->matrices + 0xC000 > cursor) {
        u32 *cmd;

        matrixPackFixed(source, cursor);
        cmd = state->lists[0];
        state->lists[0] = cmd + 2;
        cmd[0] = (flags << 16) | 0x01000040;
        cmd[1] = state->matrixCursor - 0x80000000;
        matrix = state->matrixCursor;
        state->matrixCursor = matrix + 0x40;
    }
    return matrix;
}
u32 matrixPackAppendList1(s32 source, s32 flags)
{
    u32 matrix = 0;
    u32 cursor;
    u32 *command;
    FrameLists *state;

    state = activeFrameLists;
    do {
        cursor = state->matrixCursor;
        if (cursor >= (state->index + state->slots)->heap.matrices + 0xC000) {
            break;
        }
        matrixPackFixed(source, cursor);
        command = state->lists[1];
        state->lists[1] = command + 2;
        command[0] = ((flags & 0xFF) << 16) | 0x01000040;
        command[1] = state->matrixCursor - 0x80000000U;
        matrix = state->matrixCursor;
        state->matrixCursor = matrix + 0x40;
    } while (0);
    return matrix;
}
u32 matrixPackAppendList0Alt(s32 source, s32 flags)
{
    u32 matrix = 0;
    u32 cursor;
    u32 *command;
    FrameLists *state;

    state = activeFrameLists;
    do {
        cursor = state->matrixCursor;
        if (cursor >= (state->index + state->slots)->heap.matrices + 0xC000) {
            break;
        }
        matrixPackFixed(source, cursor);
        command = state->lists[0];
        state->lists[0] = command + 2;
        command[0] = ((flags & 0xFF) << 16) | 0x01000040;
        command[1] = state->matrixCursor - 0x80000000U;
        matrix = state->matrixCursor;
        state->matrixCursor = matrix + 0x40;
    } while (0);
    return matrix;
}
u32 matrixPackAppendList1Alt(u32 source, u8 flags) {
    FrameLists *state = activeFrameLists;
    u32 matrix;
    u32 cursor;

    cursor = state->matrixCursor;
    matrix = 0;
    if (((FrameHeap *)(state->index * sizeof(FrameSlot) + (u8 *)&state->slots[0].heap))->matrices + 0xC000 > cursor) {
        u32 *cmd;

        matrixPackFixed(source, cursor);
        cmd = state->lists[1];
        state->lists[1] = cmd + 2;
        cmd[0] = (flags << 16) | 0x01000040;
        cmd[1] = state->matrixCursor - 0x80000000;
        matrix = state->matrixCursor;
        state->matrixCursor = matrix + 0x40;
    }
    return matrix;
}
void frameCallList0(Gfx *displayList) {
    FrameLists *frame = activeFrameLists;
    Gfx *command = frame->lists[0]++;

    command->words.w0 = 0x06000000U;
    command->words.w1 = (u32)displayList;
}
void frameCallList1(void *displayList) {
    FrameLists *frame = activeFrameLists;
    Gfx *command = frame->lists[1]++;

    command->words.w0 = 0x06000000U;
    command->words.w1 = (u32)displayList;
}
void frameCallList2(void *displayList) {
    FrameLists *frame = activeFrameLists;
    Gfx *command = frame->lists[2]++;

    command->words.w0 = 0x06000000U;
    command->words.w1 = (u32)displayList;
}
#include "game/frame_lists.h"

void frameCopyCommands(u32 count, const Gfx *commands) {
    FrameLists *frame = activeFrameLists;
    Gfx **lists = frame->lists;

    while ((s32)count-- != 0) {
        *lists[0]++ = *commands++;
    }
}

void frameAppendCommands(s32 count, Gfx *commands) {
    FrameLists *frame = activeFrameLists;
    Gfx **lists = frame->lists;

    while (count-- != 0) {
        *lists[1]++ = *commands++;
    }
}

FrameSlot *frameCurrentSlot(void) {
    FrameLists *frame = activeFrameLists;

    return &frame->slots[frame->index];
}
#include <PR/abi.h>
#include "shared/bt_common_types_d507c48987bb.h"
#include "shared/bt_span_1000_code_8007eba0.h"



              /* size 0x0 */

void *frameListsOffsetD8Get(void) {
    return activeFrameLists + 0xD8;
}

s32 frameFlipLists(void) {
    FrameLists *frame = activeFrameLists;
    s32 count = (s32)frame->task;

    frame->task = 0;
    frame->index ^= 1;
    return count;
}
#include <PR/abi.h>
#include "shared/bt_common_types_d507c48987bb.h"
#include "shared/bt_span_1000_code_8007eba0.h"

void *frameGetState(void) {
    return activeFrameLists + 0xD8;
}

static __inline__ s16 frameFindPixelBufferInline(u16 *pixels) {
    FrameLists *frame;
    u16 *current;
    s16 i;

    if (pixels == NULL) {
        return -1;
    }
    frame = activeFrameLists;
    current = frame->pixels;
    for (i = 0; i < 3; i++) {
        if (current == pixels) {
            break;
        }
        current += ((FrameLists *)activeFrameLists)->stride;
    }
    return i;
}

void frameSetBuffer(s32 slot, void *pixels) {
    if (slot == 0) {
        ((FrameLists *)activeFrameLists)->displayed = frameFindPixelBufferInline(pixels);
    } else if (slot == 1) {
        ((FrameLists *)activeFrameLists)->queued = frameFindPixelBufferInline(pixels);
    } else if (slot == 2) {
        ((FrameLists *)activeFrameLists)->rendering = frameFindPixelBufferInline(pixels);
    } else if (slot == 3) {
        ((FrameLists *)activeFrameLists)->available = frameFindPixelBufferInline(pixels);
    }
}

void *frameGetBuffer(s32 slot) {
    FrameLists *frame;
    u16 *buffer = NULL;
    s32 index;

    if (slot == 0) {
        frame = activeFrameLists;
        index = *(s16 *)&frame->displayed;
    } else if (slot == 1) {
        frame = activeFrameLists;
        index = *(s16 *)&frame->queued;
    } else if (slot == 2) {
        frame = activeFrameLists;
        index = *(s16 *)&frame->rendering;
    } else if (slot == 3) {
        frame = activeFrameLists;
        index = *(s16 *)&frame->available;
    } else {
        goto done;
    }
    if (index != -1) {
        buffer = frame->pixels + index * frame->stride;
    }
done:
    return buffer;
}

INCLUDE_ASM("span_1000", func_8007F29C);
