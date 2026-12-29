#include "ultra64.h"
#include "game/sys_80076000.h"
#include "game/mapped_calls.h"
#include "game/mapped_data.h"
#include "game/frame_lists.h"
#include "include_asm.h"

#include "game/video_fade.h"

s32 value80125854Get(void);

/**
 * Write the first commands of a frame: segments, clear of the depth and color image, and fog.
 * @param slot the buffers of the frame
 * @param commands where the commands go
 * @return the next free command
 */
Gfx *frameBuildFillCommands(void *slot, Gfx *commands) {
    gSPSegment(commands++, 0, 0);
    gSPSegment(commands++, 1, OS_K0_TO_PHYSICAL(D_auto_801257C0));
    gSPSegment(commands++, 2, OS_K0_TO_PHYSICAL(slot));
    gDPSetScissor(commands++, G_SC_NON_INTERLACE, 0, 0, 320, 240);
    gDPSetRenderMode(commands++, G_RM_NOOP, G_RM_NOOP2);
    gDPSetDepthImage(commands++, D_auto_003DA800);
    gDPPipeSync(commands++);
    gDPSetCycleType(commands++, G_CYC_FILL);
    gDPSetColorImage(commands++, G_IM_FMT_RGBA, G_IM_SIZ_16b, 320, D_auto_003DA800);
    gDPSetFillColor(commands++, GPACK_ZDZ(G_MAXFBZ, 0) << 16 | GPACK_ZDZ(G_MAXFBZ, 0));
    if (D_auto_801B4BF9) {
        gDPFillRectangle(commands++, 0, 0, 319, 239);
    }
    gDPPipeSync(commands++);
    gDPSetColorImage(commands++, G_IM_FMT_RGBA, G_IM_SIZ_16b, 320, OS_K0_TO_PHYSICAL(frameBufferPixels(((FrameLists *)D_801257C8)->available)));
    gDPSetFillColor(commands++, GPACK_RGBA5551(D_801257C4, D_801257C5, D_801257C6, 1) << 16 | GPACK_RGBA5551(D_801257C4, D_801257C5, D_801257C6, 1));
    if (!D_auto_801B4BF8) {
        gDPFillRectangle(commands++, 0, 0, 319, 239);
        gDPPipeSync(commands++);
    }
    if ((u8)value80125854Get() && !D_auto_801B4BF8) {
        gSPSetGeometryMode(commands++, G_FOG);
        gDPSetFogColor(commands++, D_801257C4, D_801257C5, D_801257C6, D_auto_801257C7);
        gSPFogPosition(commands++, 995, 1000);
    }
    gDPSetCycleType(commands++, G_CYC_1CYCLE);
    gSPDisplayList(commands++, D_auto_01000080);
    return commands;
}
INCLUDE_DATA("span_1000", D_8007E138);
