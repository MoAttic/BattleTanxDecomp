#include "include_asm.h"

#include <ultra64.h>

#include "game/depth_samples.h"

/**
 * Keep a depth in a sample when it is nearer than what stands there.
 * @param sample the sample
 * @param depth the depth
 * @param owner who is seen there
 */
static inline void depthSampleWrite(DepthSample *sample, s32 depth, s32 owner) {
    if (depth < sample->depth) {
        sample->depth = depth;
        sample->owner = owner;
    }
}

/**
 * Draw a wall into the depth samples of a view, column by column.
 * @param left the first column
 * @param z0 the depth there
 * @param right the last column
 * @param z1 the depth there
 * @param rows how many rows it covers
 * @param owner who is seen there
 * @param view the view
 */
void depthSamplesWriteRect(s32 left, s32 z0, s32 right, s32 z1, s32 rows, s32 owner, s32 view) {
    s32 owners[2][3];
    s32 width = right - left;
    s32 covered = 1;
    s32 i, x, depth;
    DepthSample *sample;

    if (width == 0) {
        for (i = 0; i < rows; i++) {
            depthSampleWrite(&D_802D5BC0[view][i][left], z0, owner);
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
            depthSampleWrite(&D_802D5BC0[view][i][x], depth, owner);
        }
    }
}
