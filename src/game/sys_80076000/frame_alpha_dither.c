#include "include_asm.h"

#include "shared/bt_span_1000_code_800a9fc4.h"
#include "game/sys_80076000.h"
#include <ultra64.h>
#include "shared/bt_span_1000_code_8007eba0.h"
/* Does nothing and returns; the body is a bare jr $ra with no frame, so it
   takes no arguments it uses and leaves no value. */
void noopStub800AB200(void) {
}

void frameOverlaySetAlphaDither(s32 value) {
    FrameState *frame;
    Gfx *command;

    frame = frameGetState();
    command = frame->overlay;
    frame->overlay = command + 1;
    gSPSetOtherMode(command, G_SETOTHERMODE_H, G_MDSFT_ALPHADITHER, 2, value);
}

void colorLerpRgba(void *arg0, void *arg1, void *arg2, f32 fraction) {
    u8 *out = arg0;
    u8 *a = arg1, *b = arg2;

    out[0] = a[0] + (u32)(fraction * (b[0] - a[0]));
    out[1] = a[1] + (u32)(fraction * (b[1] - a[1]));
    out[2] = a[2] + (u32)(fraction * (b[2] - a[2]));
    out[3] = a[3] + (u32)(fraction * (b[3] - a[3]));
}

void gfxDrawRectPrimColor(s16 arg0, s16 arg1, s16 arg2, s16 arg3, u8 arg4, u8 arg5, u8 arg6, u8 arg7) {
    void *temp_a0;
    void *temp_a0_2;
    void *temp_a0_3;
    void *temp_a0_4;
    FrameState *temp_v0;

    temp_v0 = frameGetState();
    temp_a0 = temp_v0->overlay;
    temp_v0->overlay = (void *) (temp_a0 + 8);
    ((Gfx *)temp_a0)->words.w0 = 0xFA000101;
    ((Gfx *)temp_a0)->words.w1 = (s32) (arg7 | ((arg4 << 0x18) | (arg5 << 0x10) | (arg6 << 8)));
    temp_a0_2 = temp_v0->overlay;
    temp_v0->overlay = (void *) (temp_a0_2 + 8);
    ((Gfx *)temp_a0_2)->words.w0 = (s32) (0xE4000000 | ((((arg0 + arg2) * 4) & 0xFFF) << 0xC) | (((arg1 + arg3) * 4) & 0xFFF));
    ((Gfx *)temp_a0_2)->words.w1 = (s32) ((((arg0 * 4) & 0xFFF) << 0xC) | ((arg1 * 4) & 0xFFF));
    temp_a0_3 = temp_v0->overlay;
    temp_v0->overlay = (void *) (temp_a0_3 + 8);
    ((Gfx *)temp_a0_3)->words.w0 = 0xB4000000;
    ((Gfx *)temp_a0_3)->words.w1 = 0;
    temp_a0_4 = temp_v0->overlay;
    temp_v0->overlay = (void *) (temp_a0_4 + 8);
    ((Gfx *)temp_a0_4)->words.w0 = 0xB3000000;
    ((Gfx *)temp_a0_4)->words.w1 = 0x04000400;
}
