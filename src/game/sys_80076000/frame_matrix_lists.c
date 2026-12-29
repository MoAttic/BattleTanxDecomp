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
#ifdef NON_MATCHING
void *controllerReadMirrored(u16);
s32 timeBonusCompute(s32 *);
s32 effectUpdateAllLists(s32);
s32 menuRepeatUpdate(s32, s32);
s32 unitsStopAllSounds();
s32 playerUpdateCameraControl(PlayerRecord *);
s32 callbackWordValueGet(PlayerRecord *);
s32 callbackWordFlagGet(PlayerRecord *);
s32 cameraUpdateEffectMode(PlayerRecord *);
s32 noopStub800A66C0();
s32 teamFindWinner();
s32 forwardCallEC644();
s32 timerReset8033B628();
#include "game/scene_resources.h"

s32 gameUpdateByScreenState(void) {
    u8 sp10[8];
    s8 sp18[32];
    s8 sp38[32];
    s8 sp58[32];
    s8 sp78[32];
    s32 sp98;
    s32 var_a1;
    s32 var_a1_2;
    PlayerRecord *temp_a0_2;
    PlayerRecord *temp_s0;
    PlayerRecord *temp_s0_2;
    PlayerRecord *temp_v0_3;
    PlayerRecord *temp_v0_4;
    s32 temp_s0_3;
    s32 temp_s2;
    s32 temp_v0;
    s32 temp_v0_2;
    s32 temp_v0_5;
    s32 temp_v0_6;
    s32 temp_v0_7;
    s32 temp_v0_8;
    s32 temp_v1;
    s32 var_a0;
    s32 var_a0_2;
    s32 var_a0_3;
    s32 var_s0;
    s32 var_s1;
    s32 var_s1_10;
    s32 var_s1_11;
    s32 var_s1_12;
    s32 var_s1_13;
    s32 var_s1_14;
    s32 var_s1_15;
    s32 var_s1_16;
    s32 var_s1_17;
    s32 var_s1_18;
    s32 var_s1_19;
    s32 var_s1_2;
    s32 var_s1_3;
    s32 var_s1_4;
    s32 var_s1_5;
    s32 var_s1_6;
    s32 var_s1_7;
    s32 var_s1_8;
    s32 var_s1_9;
    s32 var_s3;
    s32 var_s4;
    s32 var_v0;
    s32 var_v0_2;
    s32 var_v0_3;
    s32 var_v0_4;
    s8 *var_a1_3;
    u32 temp_v1_2;
    u8 *temp_a0;

    temp_s2 = playerGetCount();
    switch (D_8012578C) {
    case 0:
        return 1;
    case 9:
        var_s1 = 0;
        noopStub800A66C0();
        if (temp_s2 > 0) {
            do {
                playerUpdateCameraControl(playerGetRecord(var_s1 & 0xFFFF));
                var_s1 += 1;
            } while ((var_s1 & 0xFFFF) < temp_s2);
        }
        if (D_auto_801B4AD4 != 0) {
            if (controllerCheckAllStillPresent() != 0) {
                D_8012578C = 3;
                D_auto_801B4AD4 = 0xFF;
                return 0;
            }
block_17:
            D_auto_801B4AD4 = 0;
            return 0;
        }
        var_s1_2 = 0;
        if (D_auto_801B4AD4 < D_80126714) {
            var_a0 = 0 & 0xFFFF;
loop_10:
            var_s1_2 += 1;
            if (!(menuRepeatUpdate(var_a0, 0) & 0x10)) {
                var_a0 = var_s1_2 & 0xFFFF;
                if ((var_s1_2 & 0xFFFF) >= D_80126714) {
                    return 0;
                }
                goto loop_10;
            }
            D_8012578C = 3;
            var_v0 = 0xFF;
block_132:
            D_auto_801B4AD4 = var_v0;
            controllerRefreshPresence();
            return 0;
        }
    default:
block_163:
        return 0;
    case 10:
        var_s1_3 = 0;
        noopStub800A66C0();
        if (temp_s2 > 0) {
            do {
                playerUpdateCameraControl(playerGetRecord(var_s1_3 & 0xFFFF));
                var_s1_3 += 1;
            } while ((var_s1_3 & 0xFFFF) < temp_s2);
        }
        if (D_auto_801B4AD4 != 0) {
            if (controllerCheckAllStillPresent() == 0) {
                goto block_17;
            }
block_28:
            D_8012578C = 4;
            D_auto_801B4AD4 = D_auto_801B4AC0 * 5;
            return 0;
        }
        var_s1_4 = 0;
        if (D_auto_801B4AD4 < D_80126714) {
            var_a0_2 = 0 & 0xFFFF;
loop_20:
            var_s1_4 += 1;
            if (!(menuRepeatUpdate(var_a0_2, 0) & 0x10)) {
                var_a0_2 = var_s1_4 & 0xFFFF;
                if ((var_s1_4 & 0xFFFF) >= D_80126714) {
                    return 0;
                }
                goto loop_20;
            }
            D_8012578C = 4;
            var_v0 = D_auto_801B4AC0 * 5;
            goto block_132;
        }
        goto block_163;
    case 3:
        var_s1_5 = 0;
        noopStub800A66C0();
        if (temp_s2 > 0) {
            do {
                playerUpdateCameraControl(playerGetRecord(var_s1_5 & 0xFFFF));
                var_s1_5 += 1;
            } while ((var_s1_5 & 0xFFFF) < temp_s2);
        }
        temp_v0 = menuRepeatUpdate(0, 0);
        temp_v1 = D_auto_801B4AD4 - 4;
        D_auto_801B4AD4 = temp_v1;
        if (temp_v1 < 0) {
            D_auto_801B4AD4 = 0;
        }
        if (temp_v0 != 0) {
            goto block_28;
        }

        return 0;
    case 4:
        var_s1_6 = 0;
        noopStub800A66C0();
        if (temp_s2 > 0) {
            do {
                playerUpdateCameraControl(playerGetRecord(var_s1_6 & 0xFFFF));
                var_s1_6 += 1;
            } while ((var_s1_6 & 0xFFFF) < temp_s2);
        }
        temp_v0_2 = D_auto_801B4AD4 - 1;
        D_auto_801B4AD4 = temp_v0_2;
        if (temp_v0_2 <= 0) {
            if (gameGetCurrentState()->mode == 7U) {
                formatString(&sp18[0], &D_800713D0, (*(s32 *)((u8 *)(gameGetCurrentState()) + 0x208)));
                formatString(&sp38[0], &D_800713E0, (((*(s32 *)((u8 *)(gameGetCurrentState()) + 0x208)) - 5) / 3) + 1);
                playerSetTwoLineMessage(playerGetRecord(0U), &sp18[0], &sp38[0], 0x40400000);
            }
            if (value80137900Get() == 0) {
                musicSelectForScreen(gameGetCurrentState()->id);
            }
            D_8012578C = 1;
            D_auto_801B4ADC = D_801B4AA8;
            return 0;
        }

        return 0;
    case 8:
        var_s0 = 0;
        noopStub800A66C0();
        effectUpdateAllLists(0);
        do {
            var_s0 += 1;
            if ((*(s32 *)((u8 *)(controllerReadMirrored(playerGetRecord(var_s0 & 0xFFFF)->type)) + 4)) & 0x9000) {
                timerReset8033B628();
                D_80327B44 = 1;
            }
        } while ((u32) (var_s0 & 0xFFFF) < 4U);
        cameraRebuildViewMatrix(playerGetRecord(0U) + 0x48);
        if (demoPlaybackTick() < 0) {
block_134:
            D_8012578C = 0;
            return 0;
        }

        return 0;
    case 1:
        var_s1_7 = 0;
        forwardCallEC644();
        noopStub800A66C0();
        effectUpdateAllLists(0);
        do {
            (&sp10[0])[var_s1_7 & 0xFFFF] = 0;
            var_s1_7 += 1;
        } while ((u32) (var_s1_7 & 0xFFFF) < 4U);
        var_s4 = 0;
        var_s1_8 = 0;
        var_s3 = 0;
        if (temp_s2 > 0) {
            do {
                temp_v0_3 = playerGetRecord(var_s1_8 & 0xFFFF);
                if (playerUpdateCameraControl(temp_v0_3) != 0) {
                    temp_a0 = &(&sp10[0])[temp_v0_3->team];
                    var_s4 += temp_v0_3->isAi == 0;
                    if (*temp_a0 == 0) {
                        *temp_a0 = 1;
                        var_s3 += 1;
                    }
                }
                var_s1_8 += 1;
            } while ((var_s1_8 & 0xFFFF) < temp_s2);
        }
        var_s1_9 = 0;
        if (temp_s2 > 0) {
            do {
                var_s1_9 += 1;
                if (callbackWordFlagGet(playerGetRecord(var_s1_9 & 0xFFFF)) != 0) {
                    D_801416EC = 0;
                    D_8012578C = 2;
                    controllerPakRefreshAll();
                }
            } while ((var_s1_9 & 0xFFFF) < temp_s2);
        }
        temp_v1_2 = gameGetCurrentState()->mode;
        switch (temp_v1_2) {
        case 0:
            if (teamFindWinner() >= 0) {
                var_s1_10 = 0;
                if (temp_s2 > 0) {
loop_60:
                    temp_a0_2 = playerGetRecord(var_s1_10 & 0xFFFF);
                    var_s1_10 += 1;
                    if (temp_a0_2->isAi == 0) {
                        cameraUpdateEffectMode(temp_a0_2);
                    }
                    if ((var_s1_10 & 0xFFFF) < temp_s2) {
                        goto loop_60;
                    }
                }
block_119:
                controllerPakRefreshAll();
                var_v0_2 = 6;
block_120:
                D_8012578C = var_v0_2;
                D_auto_801B4AD4 = 0x5A;
                return 0;
            }
            goto block_163;
        case 9:
            var_s1_11 = 0;
            if (temp_s2 > 0) {
                do {
                    var_s1_11 += 1;
                    if (playerGetRecord(var_s1_11 & 0xFFFF)->state == 2) {
                        D_8012578C = 5;
                        D_auto_801B4AD4 = 0x5A;
                    }
                } while ((var_s1_11 & 0xFFFF) < temp_s2);
                return 0;
            }
            goto block_163;
        case 4:
            temp_v0_4 = playerGetRecord(0U);
            if (temp_v0_4->state == 2) {
                controllerPakRefreshAll();
                D_8012578C = 6;
                D_auto_801B4AD4 = 0x5A;
            }
            if (sp10[0] == 0) {
                D_8012578C = 5;
                temp_v0_4->state = 0;
                D_auto_801B4AD4 = 0x5A;
                return 0;
            }

            return 0;
        case 2:
        case 5:
        case 7:
            var_v0_2 = 5;
            if (((var_s3 < 2) | (var_s4 == 0)) != 0) {
                goto block_120;
            }
            goto block_163;
        case 3:
        case 6:
            if ((teamFindWinner() >= 0) || (playerGetRecord(0U)->active == 0)) {
                var_s1_12 = 0;
                if (temp_s2 > 0) {
loop_80:
                    temp_s0 = playerGetRecord(var_s1_12 & 0xFFFF);
                    if (var_s3 == 1) {
                        if (temp_s0->active != 0) {
                            var_a1 = 2;
                        } else {
                            var_a1 = 0;
                        }
                        valueSetter800A42BC(temp_s0, var_a1);
                    }
                    if (temp_s0->isAi == 0) {
                        cameraUpdateEffectMode(temp_s0);
                    }
                    var_s1_12 += 1;
                    if ((var_s1_12 & 0xFFFF) < temp_s2) {
                        goto loop_80;
                    }
                }
                goto block_119;
            }

            return 0;
        }
        break;
    case 2:
        var_s1_13 = 0;
        unitsStopAllSounds();
        noopStub800A66C0();
        effectUpdateAllLists(1);
        if (temp_s2 > 0) {
            do {
                playerUpdateCameraControl(playerGetRecord(var_s1_13 & 0xFFFF));
                var_s1_13 += 1;
            } while ((var_s1_13 & 0xFFFF) < temp_s2);
        }
        D_8012578C = 1;
        var_s1_14 = 0;
        if (temp_s2 > 0) {
            do {
                var_s1_14 += 1;
                if (callbackWordFlagGet(playerGetRecord(var_s1_14 & 0xFFFF)) != 0) {
                    D_8012578C = 2;
                }
            } while ((var_s1_14 & 0xFFFF) < temp_s2);
            return 0;
        }
        goto block_163;
    case 5:
        var_s1_15 = 0;
        noopStub800A66C0();
        effectUpdateAllLists(0);
        if (temp_s2 > 0) {
            do {
                playerUpdateCameraControl(playerGetRecord(var_s1_15 & 0xFFFF));
                var_s1_15 += 1;
            } while ((var_s1_15 & 0xFFFF) < temp_s2);
        }
        temp_v0_5 = D_auto_801B4AD4 - 1;
        D_auto_801B4AD4 = temp_v0_5;
        if (temp_v0_5 <= 0) {
            var_s1_16 = 0;
            if (temp_s2 > 0) {
                do {
                    temp_s0_2 = playerGetRecord(var_s1_16 & 0xFFFF);
                    if (gameGetCurrentState()->mode == 9U) {
                        if (callbackWordValueGet(temp_s0_2) == 1) {
                            var_a1_2 = 0;
                            goto block_107;
                        }
                    } else if (callbackWordValueGet(temp_s0_2) == 1) {
                        var_a1_2 = 2;
block_107:
                        valueSetter800A42BC(temp_s0_2, var_a1_2);
                    }
                    var_v0_3 = var_s1_16 & 0xFFFF;
                    if (temp_s0_2->isAi == 0) {
                        cameraUpdateEffectMode(temp_s0_2);
                        var_v0_3 = var_s1_16 & 0xFFFF;
                    }
                    if ((var_v0_3 == 0) && (gameGetCurrentState()->mode == 7U)) {
                        temp_v0_6 = callbackWordValueGet(temp_s0_2);
                        if ((temp_v0_6 != 0) && (temp_v0_6 == 2)) {
                            if ((*(s32 *)((u8 *)(gameGetCurrentState()) + 0x208)) >= 0xB) {
                                formatString(&sp58[0], &D_auto_800713EC);
                                var_a1_3 = &D_auto_800713F8;
                            } else {
                                formatString(&sp58[0], &D_80071404, (*(s32 *)((u8 *)(gameGetCurrentState()) + 0x208)));
                                var_a1_3 = &D_auto_80071418;
                            }
                            formatString(&sp78[0], var_a1_3);
                            playerSetTwoLineMessage(playerGetRecord(0U), &sp58[0], &sp78[0], 0x40400000);
                        }
                    }
                    var_s1_16 += 1;
                } while ((var_s1_16 & 0xFFFF) < temp_s2);
            }
            goto block_119;
        }
        goto block_163;
    case 6:
        var_s1_17 = 0;
        noopStub800A66C0();
        effectUpdateAllLists(2);
        if (temp_s2 > 0) {
            do {
                playerUpdateCameraControl(playerGetRecord(var_s1_17 & 0xFFFF));
                var_s1_17 += 1;
            } while ((var_s1_17 & 0xFFFF) < temp_s2);
        }
        temp_v0_7 = D_auto_801B4AD4 - 1;
        D_auto_801B4AD4 = temp_v0_7;
        if (temp_v0_7 <= 0) {
            D_auto_801B4AAC = D_801B4AA8 - D_auto_801B4ADC;
            if ((gameGetCurrentState()->mode != 7U) || (playerGetRecord(0U)->state != 2)) {
                if ((gameStateModeIs3To6() != 0) && (playerGetRecord(0U)->state == 2)) {
                    playerAddScoreById(0, timeBonusCompute(&sp98));
                }
                D_8012578C = 7;
                D_auto_801B4AD4 = 0x7D0;
                return 0;
            }
            goto block_134;
        }

        return 0;
    case 7:
        temp_v0_8 = D_auto_801B4AD4 - 1;
        D_auto_801B4AD4 = temp_v0_8;
        if (temp_v0_8 < 0) {
            D_auto_801B4AD4 = 0;
        }
        var_s1_18 = 0;
        noopStub800A66C0();
        effectUpdateAllLists(2);
        if (temp_s2 > 0) {
            do {
                playerUpdateCameraControl(playerGetRecord(var_s1_18 & 0xFFFF));
                var_s1_18 += 1;
            } while ((var_s1_18 & 0xFFFF) < temp_s2);
        }
        var_s1_19 = 0;
        if (D_80126714 > 0) {
            var_a0_3 = 0;
loop_142:
            temp_s0_3 = menuRepeatUpdate(var_a0_3, 0);
            if (D_80134E5C == 0) {
                if (gameGetCurrentState()->mode == 7U) {
                    var_v0_4 = temp_s0_3 & 0x30;
                    if (callbackWordValueGet(playerGetRecord(0U)) != 2) {
                        if (callbackWordValueGet(playerGetRecord(0U)) == 0) {
                            var_v0_4 = temp_s0_3 & 0x10;
                            if (temp_s0_3 & 0x20) {
                                D_auto_8012579B = 1;
                                D_8012578C = 0;
                            }
                            goto block_158;
                        }
                    } else {
                        goto block_158;
                    }
                } else {
                    if (callbackWordValueGet(playerGetRecord(0U)) == 2) {
                        if (gameGetCurrentState()->id != 0x10) {
                            var_v0_4 = temp_s0_3 & 0x10;
                            if (temp_s0_3 & 0x20) {
                                D_auto_8012579B = 1;
                                D_8012578C = 0;
                                goto block_152;
                            }
                        } else {
block_152:
                            var_v0_4 = temp_s0_3 & 0x10;
                        }
                        goto block_158;
                    }
                    if (callbackWordValueGet(playerGetRecord(0U)) == 0) {
                        var_v0_4 = temp_s0_3 & 0x20;
                        if (temp_s0_3 & 0x10) {
                            D_auto_8012579B = 0;
                            D_auto_80125799 = 1;
                            if (D_80134E64 == 0) {
                                counter803C4D70Increment();
                            }
                            D_8012578C = 0;
                            var_v0_4 = temp_s0_3 & 0x20;
                        }
block_158:
                        if (var_v0_4 != 0) {
                            D_auto_8012579B = 0;
                            D_8012578C = 0;
                        }
                    }
                }
                goto block_162;
            }
            if (!(temp_s0_3 & 0x20)) {
                if (!(temp_s0_3 & 0x10)) {
block_162:
                    var_s1_19 += 1;
                    var_a0_3 = var_s1_19;
                    if (var_s1_19 >= D_80126714) {
                        goto block_163;
                    }
                    goto loop_142;
                }
                D_auto_80125799 = 1;
                goto block_134;
            }
            D_auto_80125799 = 0;
            goto block_134;
        }
        goto block_163;
    }
}
#else
INCLUDE_ASM("span_1000", gameUpdateByScreenState);
#endif
#include "shared/bt_span_1000_code_8007eba0.h"












#include "shared/bt_span_1000_code_8007a470.h"
#include "shared/bt_span_1000_code_8008011c.h"
#include "span_1000/code_8007eba0.h"


                                /* extern */
                                /* extern */
                                /* extern */
                         /* extern */
                         /* extern */
                         /* extern */
                        /* extern */
                           /* extern */

/* Initialize resources and game objects. */
void sceneRenderFrame(void) {
    s32 temp_v0;
    s32 temp_v0_4;
    s32 var_s1;
    PlayerRecord *player;
    AttachedCamera *camera;
    temp_v0 = gameModeGet();
    var_s1 = 0;
    if (temp_v0 > 0) {
        do {
            player = playerGetRecord(var_s1 & 0xFFFF);
            camera = playerGetCamera(player);
            var_s1 += 1;
            camera->view.fixed = 0;
            player->matrix.fixed = 0;
        } while ((var_s1 & 0xFFFF) < temp_v0);
    }
    temp_v0_4 = sceneGet();
    if (temp_v0_4 != 0) {
        sceneUpdateViewCones(temp_v0_4);
        if (value80125854Get() & 0xFF) {
            sceneSweepVisibleBounds(temp_v0_4);
            return;
        }
        sceneDispatchViewZones(temp_v0_4);
    }
}

#include "shared/bt_common_types_d507c48987bb.h"
#include "shared/bt_span_1000_code_8007eba0.h"
#include "shared/bt_span_1000_code_800f45c8.h"
#include "shared/bt_gfx.h"
#undef F3DEX_GBI_2

#include "span_1000/code_8007eba0.h"
#include "game/sys_80076000.h"




s32 frameFillScreen(s32 arg0, s32 arg1, s32 arg2, s32 arg3, u8 arg4) {
    u32 next;
    D_801B6C00 = (void *)(D_801B4C00 + (D_801257F5 << 10));
    if (arg4) {
        gfxAppendFilledRect(&D_801B6C00, 0x22, 0x13, 0xFC, 0x72,
                      arg0 & 0xFF, arg1 & 0xFF, arg2 & 0xFF, arg3 & 0xFF);
    } else {
        gfxAppendFilledRect(&D_801B6C00, 0, 0, 0x140, 0xF0,
                      arg0 & 0xFF, arg1 & 0xFF, arg2 & 0xFF, arg3 & 0xFF);
    }
    gSPEndDisplayList(D_801B6C00++);
    frameCallList2((s32)(D_801B4C00 + (D_801257F5 << 10)));
    next = (D_801257F5 + 1) & 7;
    D_801257F5 = next;
    return next;
}

void viewportFillColor(u8 red, u8 green, u8 blue, u8 alpha, s32 viewport)
{
    Gfx *command;

    D_801B6C00 = (Gfx *)(D_801B4C00 + D_801257F5 * 0x400);
    switch (gameModeGet()) {
    case 1:
        gfxAppendFilledRect(&D_801B6C00, 0, 0, 320, 240, red, green, blue, alpha);
        break;
    case 2:
        switch (viewport) {
        case 0:
            gfxAppendFilledRect(&D_801B6C00, 0, 0, 320, 119, red, green, blue, alpha);
            break;
        case 1:
            gfxAppendFilledRect(&D_801B6C00, 0, 121, 320, 240, red, green, blue, alpha);
            break;
        }
        break;
    case 3:
        switch (viewport) {
        case 0:
            gfxAppendFilledRect(&D_801B6C00, 0, 0, 320, 119, red, green, blue, alpha);
            break;
        case 1:
            gfxAppendFilledRect(&D_801B6C00, 0, 121, 159, 240, red, green, blue, alpha);
            break;
        case 2:
            gfxAppendFilledRect(&D_801B6C00, 161, 121, 320, 240, red, green, blue, alpha);
            break;
        }
        break;
    case 4:
        switch (viewport) {
        case 0:
            gfxAppendFilledRect(&D_801B6C00, 0, 0, 159, 119, red, green, blue, alpha);
            break;
        case 1:
            gfxAppendFilledRect(&D_801B6C00, 161, 0, 320, 119, red, green, blue, alpha);
            break;
        case 2:
            gfxAppendFilledRect(&D_801B6C00, 0, 121, 159, 240, red, green, blue, alpha);
            break;
        case 3:
            gfxAppendFilledRect(&D_801B6C00, 161, 121, 320, 240, red, green, blue, alpha);
            break;
        }
        break;
    }
    command = D_801B6C00++;
    gSPEndDisplayList(command);
    frameCallList2(D_801B4C00 + D_801257F5 * 0x400);
    D_801257F5 = (D_801257F5 + 1) & 7;
}

void frameDrawSceneLayers(void) {
    s32 i;
    s32 off;
    u32 next;
    s32 r, g, b, a;
    u8 mode;

    effectDrawAllLists();
    frameBuildViewMatrices();
    frameStoreCameraMatrices();
    frameDrawLayer4();
    hudDrawAll();
    if (D_801257F3 != 0) {
        r = D_801257F0;
        g = D_801257F1;
        b = D_801257F2;
        a = D_801257F3;
        mode = D_801257F4;
        D_801B6C00 = (void *)(D_801B4C00 + (D_801257F5 << 10));
        if (mode) {
            gfxAppendFilledRect(&D_801B6C00, 0x22, 0x13, 0xFC, 0x72, r, g, b, a);
        } else {
            gfxAppendFilledRect(&D_801B6C00, 0, 0, 0x140, 0xF0, r, g, b, a);
        }
        gSPEndDisplayList(D_801B6C00++);
        frameCallList2((s32)(D_801B4C00 + (D_801257F5 << 10)));
        next = (D_801257F5 + 1) & 7;
        D_801257F5 = next;
    }
    i = 0;
    off = 0;
    while (i < gameModeGet()) {
        if (D_801257E3[off] != 0) {
            viewportFillColor(D_801257E0[off], D_801257E1[off], D_801257E2[off], D_801257E3[off], i);
        }
        off += 4;
        i++;
    }
}
#include "game/sys_80076000.h"
#include <PR/abi.h>
#include "shared/bt_span_1000_code_8008011c.h"
#include "span_1000/code_8008011c.h"

void colorSet801257F0(u8 arg0, u8 arg1, u8 arg2, u8 arg3, u8 arg4) {
    D_801257F0 = arg0;
    D_801257F1 = arg1;
    D_801257F2 = arg2;
    D_801257F3 = arg3;
    D_801257F4 = arg4;
}

void colorTableSetRgba(u8 arg0, u8 arg1, u8 arg2, u8 arg3, s32 arg4) {
    s32 temp_v0;

    temp_v0 = arg4 * 4;
    D_801257E0[temp_v0] = arg0;
    D_801257E1[temp_v0] = arg1;
    D_801257E2[temp_v0] = arg2;
    D_801257E3[temp_v0] = arg3;
}

unsigned char *bufferD801B6C20Get(void) {
    return (unsigned char *)&D_801B6C20;
}

/*
 * Returns the constant 0x12320.  The value is built with lui plus ori into
 * $v0, which is how a 32-bit integer constant too large for one immediate is
 * loaded, so the return type is int rather than anything narrower.
 */

int returnConst12320(void) {
    return 0x12320;
}

/**
 * Clear the scratch counters and draw group tables for a new frame.
 *
 * @behavior Zero the four scratch counters and the draw group rows that the frame used, reset the list counter and
 * advance the three frame rotation index.
 */
void frameResetScratchBuffers(void) {
    D_801B6C10 = 0;
    D_801B6C14 = 0;
    D_801B6C18 = 0;
    D_801B6C1C = 0;
    bzero(D_801B6C20.heads, sizeof(D_801B6C20.heads));
    bzero(D_801B6C20.billboardHeads, sizeof(D_801B6C20.billboardHeads));
    D_80125800 = 0;
    D_80125802 = (D_80125802 + 1) % 3;
}
#include "shared/bt_gfx.h"
#include "game/sys_80076000.h"
Gfx *gfxCopyListWithBranch(Gfx *src, s32 count, Gfx *next) {
    Gfx *dst;
    if (D_80125800 + count + 1 > 0x400) {
        return next;
    } else {
        s16 used = D_80125800;
        D_80125800 += count + 1;
        dst = &D_801C2F40[D_80125802][used];
        bcopy(src, dst, count * sizeof(Gfx));
        {
            Gfx *g = dst + count;
            gSPBranchList(g, next);
        }
        return dst;
    }
}

/**
 * Queue one draw of a display list, grouped with the other draws of that list.
 * @param key the display list that sets the picture up
 * @param list the display list to draw
 * @param matrix the matrix, packed on its first use, or NULL
 * @param fixed the packed matrix when matrix is NULL
 * @param commands commands to run first, or NULL
 * @param player which view
 * @param layer the draw layer
 * @return 0, or -1 when a table is full
 */
s32 drawGroupAddItem(Gfx *key, Gfx *list, ViewMatrix *matrix, void *fixed, Gfx *commands,
                     s32 player, s32 layer) {
    FrameSlot *slot = frameCurrentSlot();
    FrameState *state = frameListsOffsetD8Get();
    DrawGroup *group;
    DrawItem *item;
    u32 bucket;

    if (matrix != NULL) {
        if (matrix->fixed == NULL) {
            if ((u32)state->matrices >= slot->heap.matrices + 0xC000) {
                return -1;
            }
            matrixPackFixed(matrix, state->matrices);
            matrix->fixed = state->matrices;
            state->matrices++;
        }
        fixed = matrix->fixed;
    }
    bucket = (((u32)key >> 2) * 17) & 31;
    for (group = D_801B6C20.heads[layer][bucket]; group != NULL; group = group->next) {
        if (group->displayList == key) {
            break;
        }
    }
    if (group == NULL) {
        if (D_801B6C14 == 300) {
            return -1;
        }
        group = &D_801B6C20.groups[D_801B6C14++];
        group->next = D_801B6C20.heads[layer][bucket];
        D_801B6C20.heads[layer][bucket] = group;
        group->displayList = key;
        group->perPlayer[0] = NULL;
        group->perPlayer[1] = NULL;
        group->perPlayer[2] = NULL;
        group->perPlayer[3] = NULL;
    }
    if (D_801B6C10 == 2048) {
        return -1;
    }
    item = &D_801B6C20.items[D_801B6C10++];
    item->next = group->perPlayer[player];
    group->perPlayer[player] = item;
    item->displayList = list;
    item->matrixAddress = (u32)fixed;
    item->commands = commands;
    return 0;
}

/**
 * Queue one billboard, grouped with the others of its picture.
 * @param key the display list that sets the picture up
 * @param commands the display list to draw
 * @param position where it stands
 * @param scaleX the width scale
 * @param scaleY the height scale
 * @param angle the angle around the line of sight
 * @param player which view
 * @param layer the draw layer
 * @return 0, or -1 when a table is full
 */
s32 billboardGroupAddItem(u32 key, s32 commands, void *position, f32 scaleX, f32 scaleY,
                          u16 angle, s32 player, s32 layer) {
    u32 bucket = ((key >> 2) * 17) & 31;
    BillboardGroup *group;
    BillboardItem *item;

    for (group = D_801B6C20.billboardHeads[layer][bucket]; group != NULL; group = group->next) {
        if (group->key == key) {
            break;
        }
    }
    if (group == NULL) {
        if (D_801B6C1C == 32) {
            return -1;
        }
        group = &D_801B6C20.billboardGroups[D_801B6C1C++];
        group->next = D_801B6C20.billboardHeads[layer][bucket];
        D_801B6C20.billboardHeads[layer][bucket] = group;
        group->key = key;
        bzero(group->perPlayer, sizeof(group->perPlayer));
    }
    if (D_801B6C18 == 256) {
        return -1;
    }
    item = &D_801B6C20.billboardItems[D_801B6C18++];
    item->next = group->perPlayer[player];
    group->perPlayer[player] = item;
    *(Vec3f *)item->position = *(Vec3f *)position;
    item->scaleX = scaleX;
    item->scaleY = scaleY;
    item->angle = angle;
    item->commands = commands;
    return 0;
}

#include "game/sys_80076000.h"
#include "span_1000/code_8007eba0.h"
#include "span_1000/code_800a27d0.h"
inline void drawLayerRenderGroups(s32 layer, ViewMatrix *views, u16 *perspNorms)
{
    s32 lastPlayer;
    u32 lastMatrix;
    s32 playerCount;
    s32 bucketIndex;
    DrawGroup *group;
    DrawItem *item;
    Gfx *lastCommands;
    s32 player;

    lastPlayer = -1;
    lastMatrix = 0;
    playerCount = gameModeGet();
    for (bucketIndex = 0; bucketIndex < 32; bucketIndex++) {
        for (group = D_801B6C20.heads[layer][bucketIndex]; group != 0; group = group->next) {
            lastCommands = 0;
            frameCallList0(group->displayList);
            for (player = 0; player < playerCount; player++) {
                for (item = group->perPlayer[player]; item != 0; item = item->next) {
                    if (player != lastPlayer) {
                        frameCallList0(playerGetValue0F4(playerGetRecord((u16)player)));
                        lastPlayer = player;
                        frameLoadProjectionMain(&views[player], perspNorms[player]);
                    }
                    if (item->matrixAddress != lastMatrix) {
                        gfxAppendMatrixAddressList0(item->matrixAddress, 2);
                        lastMatrix = item->matrixAddress;
                    }
                    if (item->commands != lastCommands && item->commands != 0) {
                        frameCopyCommands(1, item->commands);
                        lastCommands = item->commands;
                    }
                    frameCallList0(item->displayList);
                }
            }
        }
    }
}

#ifdef NON_MATCHING
void billboardGroupsRender(s32 bucket, void *matrices, u16 *indices) {
    FrameSlot *slot = frameCurrentSlot();
    FrameState *state = frameListsOffsetD8Get();
    AttachedCamera *camera = NULL;
    ViewMatrix *views = matrices;
    EffectMatrix16 scale, model;
    BillboardGroup *group;
    BillboardItem *item;
    PlayerRecord *record;
    Vec3f position;
    s32 count = gameModeGet();
    s32 last = -1;
    s32 i, player;

    for (i = 0; i < 32; i++) {
        for (group = D_801B6C20.billboardHeads[bucket][i]; group; group = group->next) {
            frameCallList0((Gfx *)group->key);
            for (player = 0; player < count; player++) {
                for (item = group->perPlayer[player]; item; item = item->next) {
                    if (player != last) {
                        record = playerGetRecord(player);
                        camera = playerGetCamera(record);
                        frameCallList0((Gfx *)playerGetValue0F4(record));
                        last = player;
                        frameLoadProjectionMain(&views[player], indices[player]);
                    }
                    matrixIdentity(scale.m);
                    scale.m[0][0] = item->scaleX;
                    scale.m[1][1] = item->scaleY;
                    if (item->angle) {
                        matrixRotateZByAngle(&scale, &model, item->angle);
                    } else {
                        model = scale;
                    }
                    matrixTransformPoint((f32 (*)[4])&camera->view, (Vec3f *)item->position, &position);
                    vec3CopyToUnk30(&model, &position);
                    if ((u32)state->matrices >= slot->heap.matrices + 0xC000) {
                        return;
                    }
                    matrixPackFixed(&model, state->matrices);
                    gfxAppendMatrixAddressList0((u32)state->matrices++, 2);
                    frameCallList0((Gfx *)item->commands);
                }
            }
        }
    }
}

#include "game/scene_resources.h"

s32 frameBuildViewMatrices(void) {
    s32 sp14;
    u32 sp1C;
    s32 sp24;
    s32 sp2C;
    s32 sp34;
    u32 sp3C;
    s32 sp44;
    s32 sp4C;
    s32 sp54;
    u32 sp5C;
    s32 sp64;
    s32 sp6C;
    s32 sp74;
    u32 sp7C;
    s32 sp84;
    s32 sp8C;
    s32 sp94;
    u32 sp9C;
    s32 spA4;
    s32 spAC;
    s32 spB4;
    u32 spBC;
    s32 spC4;
    s32 spCC;
    void **sp10C;
    void **sp114;
    void **sp11C;
    void **sp124;
    void **sp12C;
    DrawGroup *(*sp134)[0x20];
    DrawGroup **var_v1;
    DrawGroup *var_s2_2;
    DrawGroup *var_s3_2;
    DrawItem *var_s0;
    Gfx *temp_a1;
    Gfx *temp_a1_2;
    Gfx *temp_a1_3;
    Gfx *temp_a1_4;
    Gfx *temp_a1_5;
    Gfx *temp_a1_6;
    Gfx *var_s7;
    Gfx *var_s7_2;
    Gfx *var_s7_3;
    Gfx *var_s7_4;
    Gfx *var_s7_5;
    Gfx *var_s7_6;
    PlayerRecord *temp_v0_3;
    f32 *var_s3;
    s32 temp_v0;
    s32 temp_v0_2;
    s32 temp_v1;
    s32 temp_v1_2;
    s32 temp_v1_3;
    s32 temp_v1_4;
    s32 temp_v1_5;
    s32 temp_v1_6;
    s32 var_s1;
    s32 var_s1_2;
    s32 var_s1_3;
    s32 var_s1_4;
    s32 var_s1_5;
    s32 var_s1_6;
    s32 var_s1_7;
    s32 var_s2;
    s32 var_s4_2;
    s32 var_s4_3;
    s32 var_s4_4;
    s32 var_s4_5;
    s32 var_s4_6;
    s32 var_s4_7;
    u16 *var_s4;
    u16 *var_s5;
    u16 *var_s5_2;
    u16 *var_s5_3;
    u16 *var_s5_4;
    u16 *var_s5_5;
    u16 *var_s5_6;
    u32 temp_a0;
    u32 temp_a0_2;
    u32 temp_a0_3;
    u32 temp_a0_4;
    u32 temp_a0_5;
    u32 temp_a0_6;
    void **var_v1_2;
    void **var_v1_3;
    void **var_v1_4;
    void **var_v1_5;
    void **var_v1_6;
    void *var_s0_2;
    void *var_s0_3;
    void *var_s0_4;
    void *var_s0_5;
    void *var_s0_6;
    void *var_s2_3;
    void *var_s2_4;
    void *var_s2_5;
    void *var_s2_6;
    void *var_s2_7;
    void *var_s3_3;
    void *var_s3_4;
    void *var_s3_5;
    void *var_s3_6;
    void *var_s3_7;

    temp_v0_2 = gameModeGet();
    var_s1 = 0;
    if (temp_v0_2 > 0) {
        var_s4 = D_801C9050;
        var_s3 = D_auto_801C8F40;
        var_s2 = 0;
        do {
            temp_v0_3 = playerGetRecord(var_s1 & 0xFFFF);
            matrixMultiply4x4(playerGetCamera(temp_v0_3) + 0x48, (f32 (*)[4]) &temp_v0_3->matrix, (f32 (*)[4]) var_s3);
            var_s3 += 0x44;
            *(&D_auto_801C8F80 + var_s2) = 0;
            var_s2 += 0x44;
            var_s1 += 1;
            *var_s4 = (*(u16 *)((u8 *)(temp_v0_3) + 0xFC));
            var_s4 += 2;
        } while (var_s1 < temp_v0_2);
    }
    sp14 = -1;
    sp1C = 0;
    sp24 = gameModeGet();
    sp2C = 0;
    sp134 = D_801B6C20.heads;
    do {
        var_s2_2 = sp134[0][0];
        var_v1 = &sp134[0][1];
        if (var_s2_2 != NULL) {
            do {
                var_s7 = NULL;
                frameCallList0(var_s2_2->displayList);
                var_s1_2 = 0;
                if (sp24 > 0) {
                    var_s5 = D_801C9050;
                    var_s4_2 = 0;
                    var_s3_2 = var_s2_2;
                    do {
                        var_s0 = var_s3_2->perPlayer[0];
                        if (var_s0 != NULL) {
                            do {
                                if (var_s1_2 != sp14) {
                                    frameCallList0(playerGetValue0F4(playerGetRecord(var_s1_2 & 0xFFFF)));
                                    sp14 = var_s1_2;
                                    frameLoadProjectionMain(D_auto_801C8F40 + var_s4_2, (s32) *var_s5);
                                }
                                temp_a0 = var_s0->matrixAddress;
                                if (temp_a0 != sp1C) {
                                    gfxAppendMatrixAddressList0(temp_a0, 2);
                                    sp1C = var_s0->matrixAddress;
                                }
                                temp_a1 = var_s0->commands;
                                if ((temp_a1 != var_s7) && (temp_a1 != NULL)) {
                                    frameCopyCommands(1U, temp_a1);
                                    var_s7 = var_s0->commands;
                                }
                                frameCallList0(var_s0->displayList);
                                var_s0 = var_s0->next;
                            } while (var_s0 != NULL);
                        }
                        var_s5 += 2;
                        var_s4_2 += 0x44;
                        var_s1_2 += 1;
                        var_s3_2 += 4;
                    } while (var_s1_2 < sp24);
                }
                var_s2_2 = var_s2_2->next;
            } while (var_s2_2 != NULL);
            var_v1 = &sp134[0][1];
        }
        sp134 = var_v1;
        temp_v1 = sp2C + 1;
        sp2C = temp_v1;
    } while (temp_v1 < 0x20);
    sp34 = -1;
    sp3C = 0;
    sp44 = gameModeGet();
    sp4C = 0;
    sp12C = &D_auto_801C0B40;
    do {
        var_s2_3 = *sp12C;
        var_v1_2 = sp12C + 4;
        if (var_s2_3 != NULL) {
            do {
                var_s7_2 = NULL;
                frameCallList0((*(Gfx **)((u8 *)(var_s2_3) + 0)));
                var_s1_3 = 0;
                if (sp44 > 0) {
                    var_s5_2 = D_801C9050;
                    var_s4_3 = 0;
                    var_s3_3 = var_s2_3;
                    do {
                        var_s0_2 = (*(void **)((u8 *)(var_s3_3) + 4));
                        if (var_s0_2 != NULL) {
                            do {
                                if (var_s1_3 != sp34) {
                                    frameCallList0(playerGetValue0F4(playerGetRecord(var_s1_3 & 0xFFFF)));
                                    sp34 = var_s1_3;
                                    frameLoadProjectionMain(D_auto_801C8F40 + var_s4_3, (s32) *var_s5_2);
                                }
                                temp_a0_2 = (*(u32 *)((u8 *)(var_s0_2) + 4));
                                if (temp_a0_2 != sp3C) {
                                    gfxAppendMatrixAddressList0(temp_a0_2, 2);
                                    sp3C = (*(u32 *)((u8 *)(var_s0_2) + 4));
                                }
                                temp_a1_2 = (*(Gfx **)((u8 *)(var_s0_2) + 8));
                                if ((temp_a1_2 != var_s7_2) && (temp_a1_2 != NULL)) {
                                    frameCopyCommands(1U, temp_a1_2);
                                    var_s7_2 = (*(Gfx **)((u8 *)(var_s0_2) + 8));
                                }
                                frameCallList0((*(Gfx **)((u8 *)(var_s0_2) + 0)));
                                var_s0_2 = (*(void **)((u8 *)(var_s0_2) + 0xC));
                            } while (var_s0_2 != NULL);
                        }
                        var_s5_2 += 2;
                        var_s4_3 += 0x44;
                        var_s1_3 += 1;
                        var_s3_3 += 4;
                    } while (var_s1_3 < sp44);
                }
                var_s2_3 = (*(void **)((u8 *)(var_s2_3) + 0x14));
            } while (var_s2_3 != NULL);
            var_v1_2 = sp12C + 4;
        }
        sp12C = var_v1_2;
        temp_v1_2 = sp4C + 1;
        sp4C = temp_v1_2;
    } while (temp_v1_2 < 0x20);
    sp54 = -1;
    sp5C = 0;
    sp64 = gameModeGet();
    sp6C = 0;
    sp124 = &D_auto_801C0AC0;
    do {
        var_s2_4 = *sp124;
        var_v1_3 = sp124 + 4;
        if (var_s2_4 != NULL) {
            do {
                var_s7_3 = NULL;
                frameCallList0((*(Gfx **)((u8 *)(var_s2_4) + 0)));
                var_s1_4 = 0;
                if (sp64 > 0) {
                    var_s5_3 = D_801C9050;
                    var_s4_4 = 0;
                    var_s3_4 = var_s2_4;
                    do {
                        var_s0_3 = (*(void **)((u8 *)(var_s3_4) + 4));
                        if (var_s0_3 != NULL) {
                            do {
                                if (var_s1_4 != sp54) {
                                    frameCallList0(playerGetValue0F4(playerGetRecord(var_s1_4 & 0xFFFF)));
                                    sp54 = var_s1_4;
                                    frameLoadProjectionMain(D_auto_801C8F40 + var_s4_4, (s32) *var_s5_3);
                                }
                                temp_a0_3 = (*(u32 *)((u8 *)(var_s0_3) + 4));
                                if (temp_a0_3 != sp5C) {
                                    gfxAppendMatrixAddressList0(temp_a0_3, 2);
                                    sp5C = (*(u32 *)((u8 *)(var_s0_3) + 4));
                                }
                                temp_a1_3 = (*(Gfx **)((u8 *)(var_s0_3) + 8));
                                if ((temp_a1_3 != var_s7_3) && (temp_a1_3 != NULL)) {
                                    frameCopyCommands(1U, temp_a1_3);
                                    var_s7_3 = (*(Gfx **)((u8 *)(var_s0_3) + 8));
                                }
                                frameCallList0((*(Gfx **)((u8 *)(var_s0_3) + 0)));
                                var_s0_3 = (*(void **)((u8 *)(var_s0_3) + 0xC));
                            } while (var_s0_3 != NULL);
                        }
                        var_s5_3 += 2;
                        var_s4_4 += 0x44;
                        var_s1_4 += 1;
                        var_s3_4 += 4;
                    } while (var_s1_4 < sp64);
                }
                var_s2_4 = (*(void **)((u8 *)(var_s2_4) + 0x14));
            } while (var_s2_4 != NULL);
            var_v1_3 = sp124 + 4;
        }
        sp124 = var_v1_3;
        temp_v1_3 = sp6C + 1;
        sp6C = temp_v1_3;
    } while (temp_v1_3 < 0x20);
    sp74 = -1;
    sp7C = 0;
    sp84 = gameModeGet();
    sp8C = 0;
    sp11C = &D_auto_801C08C0;
    do {
        var_s2_5 = *sp11C;
        var_v1_4 = sp11C + 4;
        if (var_s2_5 != NULL) {
            do {
                var_s7_4 = NULL;
                frameCallList0((*(Gfx **)((u8 *)(var_s2_5) + 0)));
                var_s1_5 = 0;
                if (sp84 > 0) {
                    var_s5_4 = D_801C9050;
                    var_s4_5 = 0;
                    var_s3_5 = var_s2_5;
                    do {
                        var_s0_4 = (*(void **)((u8 *)(var_s3_5) + 4));
                        if (var_s0_4 != NULL) {
                            do {
                                if (var_s1_5 != sp74) {
                                    frameCallList0(playerGetValue0F4(playerGetRecord(var_s1_5 & 0xFFFF)));
                                    sp74 = var_s1_5;
                                    frameLoadProjectionMain(D_auto_801C8F40 + var_s4_5, (s32) *var_s5_4);
                                }
                                temp_a0_4 = (*(u32 *)((u8 *)(var_s0_4) + 4));
                                if (temp_a0_4 != sp7C) {
                                    gfxAppendMatrixAddressList0(temp_a0_4, 2);
                                    sp7C = (*(u32 *)((u8 *)(var_s0_4) + 4));
                                }
                                temp_a1_4 = (*(Gfx **)((u8 *)(var_s0_4) + 8));
                                if ((temp_a1_4 != var_s7_4) && (temp_a1_4 != NULL)) {
                                    frameCopyCommands(1U, temp_a1_4);
                                    var_s7_4 = (*(Gfx **)((u8 *)(var_s0_4) + 8));
                                }
                                frameCallList0((*(Gfx **)((u8 *)(var_s0_4) + 0)));
                                var_s0_4 = (*(void **)((u8 *)(var_s0_4) + 0xC));
                            } while (var_s0_4 != NULL);
                        }
                        var_s5_4 += 2;
                        var_s4_5 += 0x44;
                        var_s1_5 += 1;
                        var_s3_5 += 4;
                    } while (var_s1_5 < sp84);
                }
                var_s2_5 = (*(void **)((u8 *)(var_s2_5) + 0x14));
            } while (var_s2_5 != NULL);
            var_v1_4 = sp11C + 4;
        }
        sp11C = var_v1_4;
        temp_v1_4 = sp8C + 1;
        sp8C = temp_v1_4;
    } while (temp_v1_4 < 0x20);
    sp94 = -1;
    sp9C = 0;
    spA4 = gameModeGet();
    spAC = 0;
    sp114 = &D_auto_801C0940;
    do {
        var_s2_6 = *sp114;
        var_v1_5 = sp114 + 4;
        if (var_s2_6 != NULL) {
            do {
                var_s7_5 = NULL;
                frameCallList0((*(Gfx **)((u8 *)(var_s2_6) + 0)));
                var_s1_6 = 0;
                if (spA4 > 0) {
                    var_s5_5 = D_801C9050;
                    var_s4_6 = 0;
                    var_s3_6 = var_s2_6;
                    do {
                        var_s0_5 = (*(void **)((u8 *)(var_s3_6) + 4));
                        if (var_s0_5 != NULL) {
                            do {
                                if (var_s1_6 != sp94) {
                                    frameCallList0(playerGetValue0F4(playerGetRecord(var_s1_6 & 0xFFFF)));
                                    sp94 = var_s1_6;
                                    frameLoadProjectionMain(D_auto_801C8F40 + var_s4_6, (s32) *var_s5_5);
                                }
                                temp_a0_5 = (*(u32 *)((u8 *)(var_s0_5) + 4));
                                if (temp_a0_5 != sp9C) {
                                    gfxAppendMatrixAddressList0(temp_a0_5, 2);
                                    sp9C = (*(u32 *)((u8 *)(var_s0_5) + 4));
                                }
                                temp_a1_5 = (*(Gfx **)((u8 *)(var_s0_5) + 8));
                                if ((temp_a1_5 != var_s7_5) && (temp_a1_5 != NULL)) {
                                    frameCopyCommands(1U, temp_a1_5);
                                    var_s7_5 = (*(Gfx **)((u8 *)(var_s0_5) + 8));
                                }
                                frameCallList0((*(Gfx **)((u8 *)(var_s0_5) + 0)));
                                var_s0_5 = (*(void **)((u8 *)(var_s0_5) + 0xC));
                            } while (var_s0_5 != NULL);
                        }
                        var_s5_5 += 2;
                        var_s4_6 += 0x44;
                        var_s1_6 += 1;
                        var_s3_6 += 4;
                    } while (var_s1_6 < spA4);
                }
                var_s2_6 = (*(void **)((u8 *)(var_s2_6) + 0x14));
            } while (var_s2_6 != NULL);
            var_v1_5 = sp114 + 4;
        }
        sp114 = var_v1_5;
        temp_v1_5 = spAC + 1;
        spAC = temp_v1_5;
    } while (temp_v1_5 < 0x20);
    spB4 = -1;
    spBC = 0;
    spC4 = gameModeGet();
    spCC = 0;
    sp10C = &D_auto_801C09C0;
    do {
        var_s2_7 = *sp10C;
        var_v1_6 = sp10C + 4;
        if (var_s2_7 != NULL) {
            do {
                var_s7_6 = NULL;
                frameCallList0((*(Gfx **)((u8 *)(var_s2_7) + 0)));
                var_s1_7 = 0;
                if (spC4 > 0) {
                    var_s5_6 = D_801C9050;
                    var_s4_7 = 0;
                    var_s3_7 = var_s2_7;
                    do {
                        var_s0_6 = (*(void **)((u8 *)(var_s3_7) + 4));
                        if (var_s0_6 != NULL) {
                            do {
                                if (var_s1_7 != spB4) {
                                    frameCallList0(playerGetValue0F4(playerGetRecord(var_s1_7 & 0xFFFF)));
                                    spB4 = var_s1_7;
                                    frameLoadProjectionMain(D_auto_801C8F40 + var_s4_7, (s32) *var_s5_6);
                                }
                                temp_a0_6 = (*(u32 *)((u8 *)(var_s0_6) + 4));
                                if (temp_a0_6 != spBC) {
                                    gfxAppendMatrixAddressList0(temp_a0_6, 2);
                                    spBC = (*(u32 *)((u8 *)(var_s0_6) + 4));
                                }
                                temp_a1_6 = (*(Gfx **)((u8 *)(var_s0_6) + 8));
                                if ((temp_a1_6 != var_s7_6) && (temp_a1_6 != NULL)) {
                                    frameCopyCommands(1U, temp_a1_6);
                                    var_s7_6 = (*(Gfx **)((u8 *)(var_s0_6) + 8));
                                }
                                frameCallList0((*(Gfx **)((u8 *)(var_s0_6) + 0)));
                                var_s0_6 = (*(void **)((u8 *)(var_s0_6) + 0xC));
                            } while (var_s0_6 != NULL);
                        }
                        var_s5_6 += 2;
                        var_s4_7 += 0x44;
                        var_s1_7 += 1;
                        var_s3_7 += 4;
                    } while (var_s1_7 < spC4);
                }
                var_s2_7 = (*(void **)((u8 *)(var_s2_7) + 0x14));
            } while (var_s2_7 != NULL);
            var_v1_6 = sp10C + 4;
        }
        sp10C = var_v1_6;
        temp_v1_6 = spCC + 1;
        temp_v0 = temp_v1_6 < 0x20;
        spCC = temp_v1_6;
    } while (temp_v0 != 0);
    return temp_v0;
}

#else
INCLUDE_ASM("span_1000", billboardGroupsRender);
INCLUDE_ASM("span_1000", frameBuildViewMatrices);
#endif
s32 frameDrawLayer4(void) {
    drawLayerRenderGroups(4, D_auto_801C8F40, D_801C9050);
}
#include "game/sys_80076000.h"
#include "shared/bt_player.h"
#include "span_1000/code_8007eba0.h"
void frameStoreCameraMatrices(void)
{
    s32 count = gameModeGet();
    u16 i;
    for (i = 0; i < count; i++) {
        PlayerRecord *player = playerGetRecord(i);
        playerGetCamera(player);
        memcpy(D_801C9058[i].matrix, player->matrix.matrix, sizeof(player->matrix.matrix));
        D_801C9058[i].fixed = 0;
    }
    billboardGroupsRender(0, D_801C9058, D_801C9050);
}

#include "shared/bt_span_1000_code_8008011c.h"
#include <PR/abi.h>
#include "game/sys_80076000.h"

s32 value80125854Get(void) {
    return (s32) D_80125854;
}

              /* size 0x0 */

void value80125854Set(s32 arg0) {
    D_80125854 = (u8) arg0;
}

int scratchPoolReset(void) {
    D_801C918C = D_801C9190;
    D_801C9188 = 0xF8240;
}

u8 *scratchPoolAlloc(s32 size)
{
    u8 *result;
    size = (size + 7) & ~7;
    if (D_801C9188 < size) {
        return 0;
    }
    result = D_801C918C;
    D_801C9188 -= size;
    D_801C918C = result + size;
    return result;
}

#include "shared/bt_span_1000_code_8008011c.h"
#include <PR/abi.h>
#include "span_1000/code_8008011c.h"



              /* size 0x0 */


s32 value80125850Get(void) {
    return D_80125850;
}

#ifdef NON_MATCHING
s32 levelLoadAndInit(s32, u8 *, s32, u8 *, s32, u8 *, s32, s32 *);
s32 effectWalkLists();
s32 effectSpawnKind01(s32, s32, u8, s32);
s32 gameModeIsActive();
s32 noopStub8010BC08();
#include "game/scene_resources.h"

void levelSetupForMode(s32 arg0, s32 *arg1) {
    s32 *sp24;
    f32 var_f0;
    s16 *var_v0;
    s16 temp_v0_6;
    s32 *var_s1;
    s32 temp_v0;
    s32 temp_v0_5;
    s32 var_s0;
    s32 var_s0_2;
    u8 *temp_s0;
    u8 *var_a1;
    u8 temp_v0_2;
    u8 temp_v0_4;
    void *temp_v0_3;
    void *temp_v1;

    sp24 = arg1;
    D_80125850 = arg0;
    temp_v0 = gameModeGet();
    switch (temp_v0) {
    default:
        var_f0 = D_80071490;
block_11:
        D_auto_8012585C = var_f0;
        break;
    case 2:
        var_f0 = D_auto_80071494;
        goto block_11;
    case 1:
        if ((value80137900Get() != 0) && (gameModeIsActive() != 0)) {
            var_f0 = D_auto_80071498;
        } else {
            var_f0 = D_auto_8007149C;
        }
        goto block_11;
    }
    var_a1 = NULL;
    if (D_801C9188 >= 0x9C40) {
        D_801C9188 -= 0x9C40;
        var_a1 = D_801C918C;
        D_801C918C = var_a1 + 0x9C40;
    }
    if (var_a1 != NULL) {
        meshLoadForLevel(0x9C40, var_a1, arg0);
        var_s0 = 0xB5;
        var_v0 = &D_auto_802D5B9A;
        do {
            *var_v0 = -1;
            var_s0 -= 1;
            var_v0 -= 2;
        } while (var_s0 >= 0);
        *D_auto_802D5A30 = -1;
        D_auto_802D5A32 = 0;
        D_auto_802D5A34 = 0;
        D_802D5A36 = 0;
        D_auto_802D5A38 = -1;
        D_auto_802D5A3A = -1;
        D_auto_802D5A3C = -1;
        D_auto_802D5A3E = -1;
        D_auto_802D5A42 = 0;
        D_auto_802D5A44 = 0;
        D_auto_802D5A40 = -1;
        D_auto_802D5A46[0] = 0;
        D_auto_802D5A48 = 0;
        D_auto_802D5A4A = 0;
        D_auto_802D5A4C = 0;
        D_auto_802D5A4E = 0;
        D_auto_802D5A50 = 0;
        D_auto_802D5A52 = 0;
        D_auto_802D5A54 = 0;
        D_auto_802D5A56 = 0;
        D_auto_802D5A58 = 0;
        D_802D5A5A = 0;
        D_auto_802D5A5C = 0;
        D_auto_802D5A5E = 0;
        D_auto_802D5A62 = 0;
        D_auto_802D5A64 = 0;
        D_auto_802D5A66 = 0;
        D_auto_802D5A68 = 0;
        D_auto_802D5A6A = 0;
        D_auto_802D5A6C = 0;
        D_auto_802D5A6E = 0;
        D_auto_802D5A70 = 0;
        D_auto_802D5A72 = 0;
        D_auto_802D5A74 = 0;
        D_802D5A76 = 0;
        D_auto_802D5A78 = 0;
        D_auto_802D5A7A = 0;
        D_auto_802D5A7C = 0;
        D_auto_802D5A7E = 0;
        D_auto_802D5A80 = 0;
        D_auto_802D5A82 = 0;
        D_auto_802D5A84 = 0;
        D_auto_802D5A86 = 0;
        D_auto_802D5A88 = 0;
        D_auto_802D5A8A = 0;
        D_auto_802D5A8C = 0;
        D_802D5A8E = 0;
        D_auto_802D5AE8 = 0;
        D_auto_802D5AEA = 0;
        D_auto_802D5AEC = 0;
        D_auto_802D5AEE = 0;
        D_auto_802D5AAC = 0;
        D_auto_802D5AAE = 0;
        D_auto_802D5AB0 = 0;
        D_auto_802D5AB4 = 0;
        D_auto_802D5AB8 = 0;
        D_auto_802D5A5E = 0;
        D_auto_802D5AB2 = 0;
        D_auto_802D5AB6 = 0;
        (*(s16 *)((u8 *)(&D_802D5AC0) + 0)) = 0;
        D_auto_802D5ABA = 0;
        D_auto_802D5ABC = 0;
        D_auto_802D5ABE = 0;
        (*(s16 *)((u8 *)(&D_802D5AC0) + 2)) = 0;
        D_auto_802D5ACE = 0;
        D_auto_802D5AD0 = 0;
        D_auto_802D5AC8 = 0;
        D_auto_802D5ACA = 0;
        D_auto_802D5ACC = 0;
        D_auto_802D5AD4 = 0;
        D_auto_802D5AD6 = 0;
        D_auto_802D5AD8 = 0;
        D_auto_802D5ADA = 0;
        D_auto_802D5ADC = 0;
        D_auto_802D5ADE = 0;
        D_auto_802D5AE0 = 0;
        D_auto_802D5AE2 = 0;
        D_auto_802D5AE4 = 0;
        D_auto_802D5AF2 = 0;
        D_auto_802D5AF4 = 0;
        if ((D_auto_80135775 != 0) || (D_auto_80135776 != 0)) {
            D_auto_802D5A60 = 0;
        }
        if (arg0 == 0x10) {
            D_auto_802D5B96 = 0;
        }
        var_s0_2 = 0;
        if (value80137900Get() != 0) {
            D_auto_802D5B98 = 0;
            D_auto_802D5B9A = 0;
loop_24:
            temp_v1 = tableEntry72Get(tableEntryOrNull8033B610(var_s0_2));
            temp_v0_2 = (*(u8 *)((u8 *)(temp_v1) + 0x3D));
            var_s0_2 += 1;
            if (temp_v0_2 != 0xFF) {
                (&D_auto_802D5B98 - 0x66)[temp_v0_2] = 0;
                (&D_auto_802D5B98 - 0x7A)[(*(u8 *)((u8 *)(temp_v1) + 0x3D))] = 0;
                (&D_auto_802D5B98 - 0xA2)[(*(u8 *)((u8 *)(temp_v1) + 0x3D))] = 0;
                (&D_auto_802D5B98 - 0x8E)[(*(u8 *)((u8 *)(temp_v1) + 0x3D))] = 0;
                (&D_auto_802D5B98 - 0x16)[(*(u8 *)((u8 *)(temp_v1) + 0x3D))] = 0;
                (&D_auto_802D5B98 - 0x52)[(*(u8 *)((u8 *)(temp_v1) + 0x3D))] = 0;
                (&D_auto_802D5B98 - 0x3E)[(*(u8 *)((u8 *)(temp_v1) + 0x3D))] = 0;
            }
            if (var_s0_2 < 2) {
                goto loop_24;
            }
        } else {
            var_s1 = sp24;
            do {
                temp_v0_3 = tableEntry72Get(*var_s1);
                temp_v0_4 = (*(u8 *)((u8 *)(temp_v0_3) + 0x3D));
                var_s0_2 += 1;
                if (temp_v0_4 != 0xFF) {
                    *((temp_v0_4 * 2) + &D_auto_802D5B32) = 0;
                    *(((*(u8 *)((u8 *)(temp_v0_3) + 0x3D)) * 2) + &D_auto_802D5B1E) = 0;
                    *(((*(u8 *)((u8 *)(temp_v0_3) + 0x3D)) * 2) + (&D_auto_802D5B32 - 0x3C)) = 0;
                    *(((*(u8 *)((u8 *)(temp_v0_3) + 0x3D)) * 2) + (&D_auto_802D5B32 - 0x28)) = 0;
                    *(((*(u8 *)((u8 *)(temp_v0_3) + 0x3D)) * 2) + (&D_auto_802D5B32 + 0x50)) = 0;
                    *(((*(u8 *)((u8 *)(temp_v0_3) + 0x3D)) * 2) + (&D_auto_802D5B32 + 0x14)) = 0;
                    *(((*(u8 *)((u8 *)(temp_v0_3) + 0x3D)) * 2) + (&D_auto_802D5B32 + 0x28)) = 0;
                }
                var_s1 += 4;
            } while (var_s0_2 < 4);
        }
        D_801C9170 = (Scene *) D_801C918C;
        temp_s0 = bufferD801B6C20Get();
        temp_v0_5 = levelLoadAndInit(arg0, D_801C918C, D_801C9188, D_803DA800, 0x25800, temp_s0, returnConst12320(), sp24);
        if (temp_v0_5 >= 0) {
            noopStub8010BC08();
            if (D_80125854 != 0) {
                noopStub80085460();
            } else {
                noopStub80085468();
            }
            D_801C918C = &D_801C918C[temp_v0_5];
            D_801C9188 -= temp_v0_5;
            temp_v0_6 = viewDistanceLimit();
            viewDistance = (s32) temp_v0_6;
            D_801C9178 = (s32) temp_v0_6;
            D_801C9174 = temp_v0_6 * temp_v0_6;
            if (D_auto_80135775 != 0) {
                effectSpawnKind01(0, 0, D_auto_80135775, 0);
            }
            effectWalkLists();
        }
    }
}
#else
INCLUDE_ASM("span_1000", levelSetupForMode);
#endif
#include "game/sys_80076000.h"
#include <PR/abi.h>
#include "shared/bt_span_1000_code_8008011c.h"
#include "shared/bt_span_1000_code_80091a60.h"
#include "span_1000/code_8008011c.h"



                 /* size 0x0 */


Scene *sceneGet(void) {
    return D_801C9170;
}

s32 polygonPointDistanceClass(struct PolygonPoint *a, struct PolygonPoint *b, s32 mode)
{
    f32 dy;
    f32 dx;
    switch (mode) {
    case 2:
        dy = a->x - b->x;
        dx = a->y - b->y;
        if (D_800714A0 < dy * dy + dx * dx) {
            return 1;
        }
        return 0;
    case 3:
        dy = a->x - b->x;
        dx = a->y - b->y;
        if (D_800714A4 < dy * dy + dx * dx) {
            return 2;
        }
        if (D_800714A8 < dy * dy + dx * dx) {
            return 1;
        }
        return 0;
    default:
        return 0;
    }
}

/**
 * Move the view cone of each player to its camera, or switch culling off when the camera looks straight down.
 * @param scene the scene |
 */
void sceneUpdateViewCones(Scene *scene) {
    s32 count = gameModeGet();
    s32 i;
    AttachedCamera *camera;
    f32 dx, dy, dz, distance;

    for (i = 0; i < count; i++) {
        camera = playerGetCamera(playerGetRecord(i));
        scene->views[i].x = camera->eye.x;
        scene->views[i].z = camera->eye.z;
        dx = camera->at.x - camera->eye.x;
        dz = camera->at.z - camera->eye.z;
        dy = camera->at.y - camera->eye.y;
        distance = sqrtf(dx * dx + dz * dz);
        if (dy < 0.0f ? distance < -dy : distance < dy) {
            scene->views[i].disableCulling = 1;
        } else {
            viewConeSet((ViewCone *)&scene->views[i], camera->eye.x, camera->eye.z, dz / distance, dx / distance,
                        count != 3 || i != 0 ? D_auto_8012585C : D_800714AC, i);
        }
        scene->views[i].mode = camera->eye.y > D_auto_800714B0;
    }
}

#include "game/sys_80076000.h"
s32 sceneModelPartFrameIndex(SceneModelPart *owner, s32 index) {
    if (index >= 0) {
        return (owner->animation & 0x7FF) + index;
    }
    if (index == -1) {
        return (owner->animation & 0x7FF) + D_801B4AA0 % (owner->animation >> 11);
    }
    return (owner->animation & 0x7FF) + (D_801B4AA0 >> 1) % (owner->animation >> 11);
}

#ifdef NON_MATCHING
void sceneAddModelPartDrawItem(Scene *level, s32 arg1, void *arg2, void *arg3, s32 arg4, s32 arg5, s32 index) {
    f32 sp20;
    f32 sp24;
    Gfx *commands;
    u32 frame;
    SceneModelPart *temp_a2;
    f32 temp_f0;
    f32 temp_f0_2;
    f32 temp_f4;
    f32 temp_f6;
    f32 temp_f6_2;
    s32 var_a0;
    s32 var_condition_bit;
    s32 var_s0;
    u8 temp_a1;
    void *temp_s2;
    void *temp_v1;
    void *var_a0_2;
    void *var_a1;

    if (arg1 != -1) {
        temp_v1 = (void *)level->modelRefs + (arg1 * 0xC);
        if (arg2 != NULL) {
            sp24 = (*(f32 *)((u8 *)(arg2) + 0x30));
            sp20 = (*(f32 *)((u8 *)(arg2) + 0x38));
        } else {
            sp24 = (f32) (*(s32 *)((u8 *)(arg3) + 0x18)) / 65536.0f;
            sp20 = (f32) (*(s32 *)((u8 *)(arg3) + 0x1C)) / 65536.0f;
        }
        temp_a1 = (*(u8 *)((u8 *)(temp_v1) + 0));
        if (temp_a1 != 2) {
            if (temp_a1 != 3) {
                var_a0 = 0;
            } else {
                temp_f6 = level->views[index].x - sp24;
                temp_f0 = level->views[index].z - sp20;
                temp_f4 = (temp_f6 * temp_f6) + (temp_f0 * temp_f0);
                if (2890000.0f < temp_f4) {
                    var_a0 = 2;
                } else {
                    var_condition_bit = 1000000.0f < temp_f4;
                    goto block_11;
                }
            }
        } else {
            temp_f6_2 = level->views[index].x - sp24;
            temp_f0_2 = level->views[index].z - sp20;
            var_condition_bit = 90000.0f < ((temp_f6_2 * temp_f6_2) + (temp_f0_2 * temp_f0_2));
block_11:
            var_a0 = 0;
            if (var_condition_bit) {
                var_a0 = 1;
            }
        }
        temp_s2 = (void *)level->modelGroups + (((*(u16 *)((u8 *)(temp_v1) + 2)) + var_a0) * 4);
        var_s0 = 0;
        if ((s32) (*(u8 *)((u8 *)(temp_s2) + 0)) > 0) {
            do {
                temp_a2 = &level->modelParts[(*(u16 *)((u8 *)(temp_s2) + 2)) + var_s0];
                var_a0_2 = level->frames + (temp_a2->frame * 8);
                var_a1 = level->parts + (temp_a2->part * 8);
                commands = 0;
                if (temp_a2->animation != 0) {
                    frame = arg5;
                    if (arg5 < 0) {
                        frame = D_801B4AA0;
                        if (arg5 != -1) {
                            frame >>= 1;
                        }
                        frame %= (u32)temp_a2->animation >> 11;
                    }
                    commands = (Gfx *)var_a0_2 + (temp_a2->animation & 0x7FF) + frame;
                }
                drawGroupAddItem(var_a0_2, var_a1, arg2, arg3, commands, index,
                              arg4);
                var_s0 += 1;
            } while (var_s0 < (s32) (*(u8 *)((u8 *)(temp_s2) + 0)));
        }
    }
}

void sceneAddBillboardPartDrawItem(Scene *arg0, s32 arg1, void *arg2, void *arg3, s32 arg4, s32 arg5, s32 arg6, s32 arg7) {
    f32 sp20;
    f32 sp24;
    Gfx *commands;
    u32 frame;
    SceneModelPart *temp_a2;
    f32 temp_f0;
    f32 temp_f0_2;
    f32 temp_f4;
    f32 temp_f6;
    f32 temp_f6_2;
    s32 var_a0;
    s32 var_condition_bit;
    s32 var_s0;
    u8 temp_a1;
    void *temp_s1;
    void *temp_v1;
    void *var_a0_2;
    void *var_a1;

    if (arg1 != -1) {
        temp_v1 = (void *)arg0->modelRefs + (arg1 * 0xC);
        if (arg2 != NULL) {
            sp24 = (*(f32 *)((u8 *)(arg2) + 0x30));
            sp20 = (*(f32 *)((u8 *)(arg2) + 0x38));
        } else {
            sp24 = (f32) (*(s32 *)((u8 *)(arg3) + 0x18)) / 65536.0f;
            sp20 = (f32) (*(s32 *)((u8 *)(arg3) + 0x1C)) / 65536.0f;
        }
        temp_a1 = (*(u8 *)((u8 *)(temp_v1) + 0));
        if (temp_a1 != 2) {
            if (temp_a1 != 3) {
                var_a0 = 0;
            } else {
                temp_f6 = arg0->views[arg7].x - sp24;
                temp_f0 = arg0->views[arg7].z - sp20;
                temp_f4 = (temp_f6 * temp_f6) + (temp_f0 * temp_f0);
                if (2890000.0f < temp_f4) {
                    var_a0 = 2;
                } else {
                    var_condition_bit = 1000000.0f < temp_f4;
                    goto block_11;
                }
            }
        } else {
            temp_f6_2 = arg0->views[arg7].x - sp24;
            temp_f0_2 = arg0->views[arg7].z - sp20;
            var_condition_bit = 90000.0f < ((temp_f6_2 * temp_f6_2) + (temp_f0_2 * temp_f0_2));
block_11:
            var_a0 = 0;
            if (var_condition_bit) {
                var_a0 = 1;
            }
        }
        temp_s1 = (void *)arg0->modelGroups + (((*(u16 *)((u8 *)(temp_v1) + 2)) + var_a0) * 4);
        var_s0 = 0;
        if ((s32) (*(u8 *)((u8 *)(temp_s1) + 0)) > 0) {
            do {
                temp_a2 = &arg0->modelParts[(*(u16 *)((u8 *)(temp_s1) + 2)) + var_s0];
                var_a0_2 = arg0->frames + (temp_a2->frame * 8);
                var_a1 = arg0->parts + (temp_a2->part * 8);
                commands = 0;
                if (temp_a2->animation != 0) {
                    frame = arg6;
                    if (arg6 < 0) {
                        frame = D_801B4AA0;
                        if (arg6 != -1) {
                            frame >>= 1;
                        }
                        frame %= (u32)temp_a2->animation >> 11;
                    }
                    commands = (Gfx *)var_a0_2 + (temp_a2->animation & 0x7FF) + frame;
                }
                drawGroupAddItem(var_a0_2, var_a1, arg2, arg3, commands, arg7,
                              var_s0 == (*(u8 *)temp_s1) - 1 ? arg5 : arg4);
                var_s0 += 1;
            } while (var_s0 < (s32) (*(u8 *)((u8 *)(temp_s1) + 0)));
        }
    }
}

static Gfx *sceneFrameCommands(Gfx *key, SceneModelPart *part, s32 frame) {
    if (!part->animation) {
        return NULL;
    }
    if (frame < 0) {
        u32 tick = D_801B4AA0;
        if (frame != -1) {
            tick >>= 1;
        }
        frame = tick % ((u32)part->animation >> 11);
    }
    return key + (part->animation & 0x7FF) + frame;
}

void sceneQueueModelPartsMasked(Scene *scene, s32 model, void *view, s32 layer, s32 frame,
                   u8 mask, Gfx *source, s32 count, Gfx *override) {
    s32 players = gameModeGet();
    s32 i, player;
    u8 *group;
    SceneModelPart *part;
    Gfx *list;
    Gfx *key;

    if (model == -1 || !mask) {
        return;
    }
    if (!source) {
        for (player = 0; player < players; player++) {
            if (mask & (1 << player)) {
                sceneAddModelPartDrawItem(scene, model, view, NULL, layer, frame, player);
            }
        }
        return;
    }
    group = (void *)scene->modelGroups + *(u16 *)((void *)scene->modelRefs + model * 12 + 2) * 4;
    for (i = 0; i < *group; i++) {
        part = &scene->modelParts[*(u16 *)(group + 2) + i];
        list = (Gfx *)(scene->parts + part->part * 8);
        if (count) {
            list = gfxCopyListWithBranch(source, count, list);
        }
        key = override ? override : (Gfx *)(scene->frames + part->frame * 8);
        for (player = 0; player < players; player++) {
            if (mask & (1 << player)) {
                drawGroupAddItem(key, list, view, NULL,
                              override ? NULL : sceneFrameCommands(key, part, frame), player, layer);
            }
        }
    }
}

void sceneQueueModelPartsForViews(void *table, s32 model, s32 view, s32 fixed, s32 layer,
                   s32 frame, s32 source, s32 count, s32 mask) {
    Scene *scene = table;
    u8 *group;
    SceneModelPart *part;
    Gfx *key;
    Gfx *list;
    s32 i, player;

    if (model == -1) {
        return;
    }
    group = (void *)scene->modelGroups + *(u16 *)((void *)scene->modelRefs + model * 12 + 2) * 4;
    for (i = 0; i < (count > 0 ? *group : 1); i++) {
        part = &scene->modelParts[*(u16 *)(group + 2) + i];
        list = (Gfx *)(scene->parts + part->part * 8);
        if (count > 0) {
            list = gfxCopyListWithBranch((Gfx *)source, count, list);
        }
        key = (Gfx *)(scene->frames + part->frame * 8);
        for (player = 0; player < 4; player++) {
            if (mask & (1 << player)) {
                drawGroupAddItem(key, list, (void *)view, (void *)fixed,
                              sceneFrameCommands(key, part, frame), player, layer);
            }
        }
    }
}

void sceneQueueBillboardParts(void *arg0, s32 arg1, void *arg2, f32 arg3, f32 arg4, u16 arg5, Gfx *arg6, s32 arg7, s32 arg8, u8 arg9) {
    Gfx *temp_s4;
    s32 temp_s6;
    s32 temp_s7;
    s32 var_s0;
    s32 var_s0_2;
    s32 var_s1;
    s32 var_s1_2;
    s32 var_v0;
    s32 var_v0_2;
    void *temp_a2;
    void *temp_s3;

    if (arg1 != -1) {
        temp_s3 = (*(s32 *)((u8 *)(arg0) + 0x574)) + ((*(u16 *)((u8 *)(((*(s32 *)((u8 *)(arg0) + 0x570)) + (arg1 * 0xC))) + 2)) * 4);
        if (arg7 > 0) {
            var_s1 = 0;
            if ((s32) (*(u8 *)((u8 *)(temp_s3) + 0)) > 0) {
                temp_s7 = arg9 & 0xFF;
loop_4:
                var_s0 = 0;
                temp_s4 = gfxCopyListWithBranch(arg6, arg7, (*(s32 *)((u8 *)(arg0) + 0x580)) + ((*(s32 *)((u8 *)(((*(s32 *)((u8 *)(arg0) + 0x578)) + (((*(u16 *)((u8 *)(temp_s3) + 2)) + var_s1) * 0xC))) + 4)) * 8));
                var_v0 = temp_s7 >> 0;
                do {
                    if (var_v0 & 1) {
                        billboardGroupAddItem((*(s32 *)((u8 *)(arg0) + 0x57C)) + (*(s32 *)((*(s32 *)((u8 *)(arg0) + 0x578)) + (((*(u16 *)((u8 *)(temp_s3) + 2)) + var_s1) * 0xC)) * 8), temp_s4, arg2, arg3, arg4, arg5 & 0xFFFF, var_s0, arg8);
                    }
                    var_s0 += 1;
                    var_v0 = temp_s7 >> var_s0;
                } while (var_s0 < 4);
                var_s1 += 1;
                if (var_s1 < (s32) (*(u8 *)((u8 *)(temp_s3) + 0))) {
                    goto loop_4;
                }
            }
        } else {
            var_s0_2 = 0;
            temp_s6 = arg9 & 0xFF;
            var_v0_2 = temp_s6 >> 0;
            do {
                if (var_v0_2 & 1) {
                    var_s1_2 = 0;
                    if ((s32) (*(u8 *)((u8 *)(temp_s3) + 0)) > 0) {
                        do {
                            temp_a2 = (*(s32 *)((u8 *)(arg0) + 0x578)) + (((*(u16 *)((u8 *)(temp_s3) + 2)) + var_s1_2) * 0xC);
                            billboardGroupAddItem((*(s32 *)((u8 *)(arg0) + 0x57C)) + ((*(s32 *)((u8 *)(temp_a2) + 0)) * 8), (*(s32 *)((u8 *)(arg0) + 0x580)) + ((*(s32 *)((u8 *)(temp_a2) + 4)) * 8), arg2, arg3, arg4, arg5 & 0xFFFF, var_s0_2, arg8);
                            var_s1_2 += 1;
                        } while (var_s1_2 < (s32) (*(u8 *)((u8 *)(temp_s3) + 0)));
                    }
                }
                var_s0_2 += 1;
                var_v0_2 = temp_s6 >> var_s0_2;
            } while (var_s0_2 < 4);
        }
    }
}
#else
INCLUDE_ASM("span_1000", sceneAddModelPartDrawItem);
INCLUDE_ASM("span_1000", sceneAddBillboardPartDrawItem);
INCLUDE_ASM("span_1000", sceneQueueModelPartsMasked);
INCLUDE_ASM("span_1000", sceneQueueModelPartsForViews);
INCLUDE_ASM("span_1000", sceneQueueBillboardParts);
#endif

s32 pointInsideRadius(s32 base, s32 index, f32 x, f32 z) {
    f32 dz;
    f32 dx;
    s32 inside;
    SceneCamera *point;
    s32 offset = index * 0x2C + 0x584;

    point = (SceneCamera *)(base + offset);
    dx = point->x - x;
    dz = point->z - z;
    inside = 1;
    if (!(((dx * dx) + (dz * dz)) < (f32) D_801C9174)) {
        inside = 0;
    }
    return inside;
}
