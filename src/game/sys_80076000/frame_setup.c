#include "ultra64.h"
#include "game/mapped_data.h"
#include "game/frame_lists.h"

void frameInitTarget(void) {
    void *sp0;
    FrameState *sp4;
    FrameSlot *sp8;

    sp0 = D_801257C8;
    sp4 = sp0 + 0xD8;
    while (((FrameLists *)D_801257C8)->task != 0) {
    }
    sp8 = sp0 + ((((FrameLists *)sp0)->index * 0x18) + 0x90);
    sp4->main = (s32) sp8->main;
    sp4->overlay = (s32) sp8->overlay;
    sp4->auxiliary = (s32) sp8->auxiliary;
    sp4->vertices = (s32) sp8->heap.vertices;
    sp4->matrices = (s32) (sp8->heap.matrices + 0x40);
    sp4->overflow = 0;
    sp4->firstVertex = 0;
    sp4->totalVertices = 0;
    sp4->s = 0;
    sp4->t = 0;
    sp4->color[0] = 0xFF;
    sp4->color[1] = 0xFF;
    sp4->color[2] = 0xFF;
    sp4->color[3] = 0xFF;
    sp4->overlayBranch = 0;
    sp4->texture = 0;
    sp4->vertexCount = 0;
}
