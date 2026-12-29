#include "include_asm.h"

#include "game/sys_80076000.h"
#include "shared/bt_span_1000_code_800824e4.h"
#include "shared/bt_span_1000_code_8008011c.h"

/**
 * Write depth samples along the rectangle edges that face a view.
 *
 * @behavior Compare the view position with the rectangle, clip each facing edge to the view and write the clipped
 * span as depth samples.
 */
void sceneDrawRectEdgesForView(s32 x0, s32 z0, s32 x1, s32 z1, s32 arg4, s32 arg5, s32 key) {
    SceneCamera *zone;
    s32 cx;
    s32 cz;
    s32 clipX0;
    s32 clipZ0;
    s32 clipX1;
    s32 clipZ1;

    zone = &sceneGet()->views[key];
    cx = zone->x;
    cz = zone->z;
    if (cx < x0) {
        if (cz < z0) {
            if (sceneClipEdgeToView(x0, z0, x1, z0, key, &clipX0, &clipZ0, &clipX1, &clipZ1)) {
                depthSamplesWriteRect(clipX0, clipZ0, clipX1, clipZ1, arg4, arg5, key);
            }
            if (sceneClipEdgeToView(x0, z0, x0, z1, key, &clipX0, &clipZ0, &clipX1, &clipZ1)) {
                depthSamplesWriteRect(clipX0, clipZ0, clipX1, clipZ1, arg4, arg5, key);
            }
        } else if (z1 < cz) {
            if (sceneClipEdgeToView(x0, z0, x0, z1, key, &clipX0, &clipZ0, &clipX1, &clipZ1)) {
                depthSamplesWriteRect(clipX0, clipZ0, clipX1, clipZ1, arg4, arg5, key);
            }
            if (sceneClipEdgeToView(x0, z1, x1, z1, key, &clipX0, &clipZ0, &clipX1, &clipZ1)) {
                depthSamplesWriteRect(clipX0, clipZ0, clipX1, clipZ1, arg4, arg5, key);
            }
        } else {
            if (sceneClipEdgeToView(x0, z0, x0, z1, key, &clipX0, &clipZ0, &clipX1, &clipZ1)) {
                depthSamplesWriteRect(clipX0, clipZ0, clipX1, clipZ1, arg4, arg5, key);
            }
        }
    } else if (x1 < cx) {
        if (cz < z0) {
            if (sceneClipEdgeToView(x0, z0, x1, z0, key, &clipX0, &clipZ0, &clipX1, &clipZ1)) {
                depthSamplesWriteRect(clipX0, clipZ0, clipX1, clipZ1, arg4, arg5, key);
            }
            if (sceneClipEdgeToView(x1, z0, x1, z1, key, &clipX0, &clipZ0, &clipX1, &clipZ1)) {
                depthSamplesWriteRect(clipX0, clipZ0, clipX1, clipZ1, arg4, arg5, key);
            }
        } else if (z1 < cz) {
            if (sceneClipEdgeToView(x1, z0, x1, z1, key, &clipX0, &clipZ0, &clipX1, &clipZ1)) {
                depthSamplesWriteRect(clipX0, clipZ0, clipX1, clipZ1, arg4, arg5, key);
            }
            if (sceneClipEdgeToView(x1, z1, x0, z1, key, &clipX0, &clipZ0, &clipX1, &clipZ1)) {
                depthSamplesWriteRect(clipX0, clipZ0, clipX1, clipZ1, arg4, arg5, key);
            }
        } else {
            if (sceneClipEdgeToView(x1, z0, x1, z1, key, &clipX0, &clipZ0, &clipX1, &clipZ1)) {
                depthSamplesWriteRect(clipX0, clipZ0, clipX1, clipZ1, arg4, arg5, key);
            }
        }
    } else if (cz < z0) {
        if (sceneClipEdgeToView(x0, z0, x1, z0, key, &clipX0, &clipZ0, &clipX1, &clipZ1)) {
            depthSamplesWriteRect(clipX0, clipZ0, clipX1, clipZ1, arg4, arg5, key);
        }
    } else if (z1 < cz) {
        if (sceneClipEdgeToView(x0, z1, x1, z1, key, &clipX0, &clipZ0, &clipX1, &clipZ1)) {
            depthSamplesWriteRect(clipX0, clipZ0, clipX1, clipZ1, arg4, arg5, key);
        }
    }
}

#include "ultra64.h"

/**
 * Write the depth samples of the rectangle sides that face a view, when the rectangle is near enough.
 * @param x0 the lower x
 * @param z0 the lower z
 * @param x1 the upper x
 * @param z1 the upper z
 * @param rows how many height rows
 * @param owner what stands there
 * @param key which view
 * @param range the longest distance straight ahead
 * @param rangeSquared the longest distance to a corner, squared |
 */
void depthSamplesClipRectWrite(s32 x0, s32 z0, s32 x1, s32 z1, s32 rows, s32 owner, s32 key, s32 range, s32 rangeSquared) {
    SceneCamera *zone;
    s32 cx;
    s32 cz;
    s32 clipX0;
    s32 clipZ0;
    s32 clipX1;
    s32 clipZ1;

    zone = &sceneGet()->views[key];
    cx = zone->x;
    cz = zone->z;
    if (cx < x0) {
        if (cz < z0) {
            if ((cx - x0) * (cx - x0) + (cz - z0) * (cz - z0) <= rangeSquared) {
                if (sceneClipEdgeToView(x0, z0, x1, z0, key, &clipX0, &clipZ0, &clipX1, &clipZ1)) {
                    depthSamplesWriteRect(clipX0, clipZ0, clipX1, clipZ1, rows, owner, key);
                }
                if (sceneClipEdgeToView(x0, z0, x0, z1, key, &clipX0, &clipZ0, &clipX1, &clipZ1)) {
                    depthSamplesWriteRect(clipX0, clipZ0, clipX1, clipZ1, rows, owner, key);
                }
            }
        } else if (z1 < cz) {
            if ((cx - x0) * (cx - x0) + (cz - z1) * (cz - z1) <= rangeSquared) {
                if (sceneClipEdgeToView(x0, z0, x0, z1, key, &clipX0, &clipZ0, &clipX1, &clipZ1)) {
                    depthSamplesWriteRect(clipX0, clipZ0, clipX1, clipZ1, rows, owner, key);
                }
                if (sceneClipEdgeToView(x0, z1, x1, z1, key, &clipX0, &clipZ0, &clipX1, &clipZ1)) {
                    depthSamplesWriteRect(clipX0, clipZ0, clipX1, clipZ1, rows, owner, key);
                }
            }
        } else if (x0 - cx <= range) {
            if (sceneClipEdgeToView(x0, z0, x0, z1, key, &clipX0, &clipZ0, &clipX1, &clipZ1)) {
                depthSamplesWriteRect(clipX0, clipZ0, clipX1, clipZ1, rows, owner, key);
            }
        }
    } else if (x1 < cx) {
        if (cz < z0) {
            if ((cx - x1) * (cx - x1) + (cz - z0) * (cz - z0) <= rangeSquared) {
                if (sceneClipEdgeToView(x0, z0, x1, z0, key, &clipX0, &clipZ0, &clipX1, &clipZ1)) {
                    depthSamplesWriteRect(clipX0, clipZ0, clipX1, clipZ1, rows, owner, key);
                }
                if (sceneClipEdgeToView(x1, z0, x1, z1, key, &clipX0, &clipZ0, &clipX1, &clipZ1)) {
                    depthSamplesWriteRect(clipX0, clipZ0, clipX1, clipZ1, rows, owner, key);
                }
            }
        } else if (z1 < cz) {
            if ((cx - x1) * (cx - x1) + (cz - z1) * (cz - z1) <= rangeSquared) {
                if (sceneClipEdgeToView(x1, z0, x1, z1, key, &clipX0, &clipZ0, &clipX1, &clipZ1)) {
                    depthSamplesWriteRect(clipX0, clipZ0, clipX1, clipZ1, rows, owner, key);
                }
                if (sceneClipEdgeToView(x1, z1, x0, z1, key, &clipX0, &clipZ0, &clipX1, &clipZ1)) {
                    depthSamplesWriteRect(clipX0, clipZ0, clipX1, clipZ1, rows, owner, key);
                }
            }
        } else if (cx - x1 <= range) {
            if (sceneClipEdgeToView(x1, z0, x1, z1, key, &clipX0, &clipZ0, &clipX1, &clipZ1)) {
                depthSamplesWriteRect(clipX0, clipZ0, clipX1, clipZ1, rows, owner, key);
            }
        }
    } else if (cz < z0) {
        if (z0 - cz <= range) {
            if (sceneClipEdgeToView(x0, z0, x1, z0, key, &clipX0, &clipZ0, &clipX1, &clipZ1)) {
                depthSamplesWriteRect(clipX0, clipZ0, clipX1, clipZ1, rows, owner, key);
            }
        }
    } else if (z1 < cz) {
        if (cz - z1 <= range) {
            if (sceneClipEdgeToView(x0, z1, x1, z1, key, &clipX0, &clipZ0, &clipX1, &clipZ1)) {
                depthSamplesWriteRect(clipX0, clipZ0, clipX1, clipZ1, rows, owner, key);
            }
        }
    }
}

s32 sceneCollectUniqueIds(s32 *ids, s32 view) {
    s32 count = 0;
    s32 group;
    s32 slot;
    s32 i;
    s32 owner;

    for (group = 0; group < 3; group++) {
        for (slot = 0; slot < 100; slot++) {
            if (D_802D5BC0[view][group][slot].depth == 0x8FFF) {
                continue;
            }
            owner = D_802D5BC0[view][group][slot].owner;
            for (i = 0; i < count; i++) {
                if (ids[i] == owner) {
                    goto next_slot;
                }
            }
            ids[count++] = owner;
next_slot:;
        }
    }
    return count;
}

/**
 * Whether a wall shows in a view: whether some part of it is nearer than what a row of depth samples holds. A narrow
 * wall is tested in the middle only.
 * @param x0 its first column
 * @param y0 the depth there
 * @param x1 its last column
 * @param y1 the depth there
 * @param group the row of samples, from 1
 * @param view the view
 * @return 1 when it shows
 */
s32 depthSamplesTestSpan(s32 x0, s32 y0, s32 x1, s32 y1, s32 group, s32 view) {
    s32 width = x1 - x0;
    s32 dy;
    s32 x;
    s32 owner;
    s32 row = group - 1;

    if (width == 0) {
        return y0 < D_802D5BC0[view][row][x0].depth;
    }
    dy = y1 - y0;
    if (y0 < D_802D5BC0[view][row][x0].depth) {
        return 1;
    }
    owner = D_802D5BC0[view][row][x0].owner;
    if (y1 < D_802D5BC0[view][row][x1].depth) {
        return 1;
    }
    if (owner == D_802D5BC0[view][row][x1].owner) {
        return 0;
    }
    if (width < 10) {
        return D_802D5BC0[view][row][x0 + width / 2].depth > (y0 + y1) / 2;
    }
    for (x = x0 + 1; x <= x1 - 1; x++) {
        if (y0 + (x - x0) * dy / width < D_802D5BC0[view][row][x].depth) {
            return 1;
        }
    }
    return 0;
}
