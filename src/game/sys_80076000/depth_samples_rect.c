#include "include_asm.h"

#ifdef NON_MATCHING
#include <ultra64.h>

#include "game/depth_samples.h"

void depthSamplesWriteRect(s32 left, s32 z0, s32 right, s32 z1, s32 rows, s32 owner, s32 view) {
    s32 owners[2][3];
    s32 width = right - left;
    s32 covered = 1;
    s32 i, x, depth;
    DepthSample *sample;

    if (width == 0) {
        for (i = 0; i < rows; i++) {
            if (z0 < D_802D5BC0[view][i][left].depth) {
                D_802D5BC0[view][i][left].depth = z0;
                D_802D5BC0[view][i][left].owner = owner;
            }
        }
        return;
    }
    for (i = 0; i < rows; i++) {
        sample = &D_802D5BC0[view][i][left];
        if (z0 < sample->depth) {
            covered = 0;
            sample->depth = z0;
            sample->owner = owner;
        } else {
            owners[0][i] = sample->owner;
        }
    }
    for (i = 0; i < rows; i++) {
        sample = &D_802D5BC0[view][i][right];
        if (z1 < sample->depth) {
            covered = 0;
            sample->depth = z1;
            sample->owner = owner;
        } else {
            owners[1][i] = sample->owner;
        }
    }
    if (covered) {
        for (i = 0; i < rows && covered; i++) {
            covered &= -(owners[0][i] == owners[1][i]);
        }
        if (covered) {
            return;
        }
    }
    for (x = left + 1; x <= right - 1; x++) {
        depth = z0 + (x - left) * (z1 - z0) / width;
        for (i = 0; i < rows; i++) {
            if (depth < D_802D5BC0[view][i][x].depth) {
                D_802D5BC0[view][i][x].depth = depth;
                D_802D5BC0[view][i][x].owner = owner;
            }
        }
    }
}
#else
INCLUDE_ASM("span_1000", depthSamplesWriteRect);
#endif
