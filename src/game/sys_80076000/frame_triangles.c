#include "include_asm.h"

#include "shared/bt_gfx.h"
#include <PR/abi.h>
#include "shared/bt_span_1000_code_800a9fc4.h"
#include <ultra64.h>








/* Original packets use the classic F3DEX command encoding. */
#undef F3DEX_GBI_2

#include "shared/bt_span_1000_code_8007eba0.h"









/* extern */

/* Emits two display-list commands when the display-list state is ready. */
void frameEmitTriangleMain(s32 arg0, s32 arg1, s32 arg2) {
    Gfx *temp_a0;
    FrameState *temp_v0;
    Gfx *temp_v1;

    temp_v0 = frameGetState();
    if (temp_v0->overflow == 0) {
        temp_v1 = temp_v0->main;
        temp_v0->main = temp_v1 + 1;
        gSPClearGeometryMode(temp_v1, G_CULL_BOTH);
        temp_a0 = temp_v0->main;
        temp_v0->main = temp_a0 + 1;
        btSPTriangleCommand(temp_a0);
        btSPTriangleIndices(temp_a0, arg0, arg1, arg2);
    }
}

/* Original packets use the classic F3DEX command encoding. */
#undef F3DEX_GBI_2










/* extern */

/* Emits two display-list commands through the secondary display-list pointer when ready. */
void frameEmitTriangleOverlay(s32 arg0, s32 arg1, s32 arg2) {
    Gfx *temp_a0;
    FrameState *temp_v0;
    Gfx *temp_v1;

    temp_v0 = frameGetState();
    if (temp_v0->overflow == 0) {
        temp_v1 = temp_v0->overlay;
        temp_v0->overlay = temp_v1 + 1;
        gSPClearGeometryMode(temp_v1, G_CULL_BOTH);
        temp_a0 = temp_v0->overlay;
        temp_v0->overlay = temp_a0 + 1;
        btSPTriangleCommand(temp_a0);
        btSPTriangleIndices(temp_a0, arg0, arg1, arg2);
    }
}

#include "game/mapped_data.h"

/**
 * Append one of the seven fixed display lists that set up the overlay for a menu background.
 * @param index which of the seven lists
 */
void menuAppendBackgroundList(u16 index) {
    FrameState *frame = frameGetState();

    switch (index) {
    case 0:
        gSPDisplayList(frame->overlay++, D_auto_80126770);
        break;
    case 1:
        gSPDisplayList(frame->overlay++, D_auto_801267D8);
        break;
    case 2:
        gSPDisplayList(frame->overlay++, D_auto_80126838);
        break;
    case 3:
        gSPDisplayList(frame->overlay++, D_auto_801268A0);
        break;
    case 4:
        gSPDisplayList(frame->overlay++, D_auto_80126900);
        break;
    case 5:
        gSPDisplayList(frame->overlay++, D_auto_80126968);
        break;
    case 6:
        gSPDisplayList(frame->overlay++, D_auto_801269E0);
        break;
    }
}
