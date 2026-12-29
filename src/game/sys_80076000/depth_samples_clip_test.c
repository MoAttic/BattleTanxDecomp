#include "include_asm.h"

#include <ultra64.h>
#include "game/sys_80076000.h"
/**
 * Whether a wall between two points shows in a view: whether some part of it is nearer than what the depth samples
 * hold.
 * @param arg0 the ground x of its start
 * @param arg1 the ground z of its start
 * @param arg2 the ground x of its end
 * @param arg3 the ground z of its end
 * @param arg4 the row of samples
 * @param key the view
 * @return 1 when it shows
 */
inline s32 lookupAndResolveEntry(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 key)
{
    s32 startX;
    s32 startDepth;
    s32 endX;
    s32 endDepth;
    if (sceneClipEdgeToView(arg0, arg1, arg2, arg3, key, &startX, &startDepth, &endX, &endDepth) != 0) {
        return depthSamplesTestSpan(startX, startDepth, endX, endDepth, arg4, key);
    }
    return 0;
}

#include "shared/bt_span_1000_code_8008011c.h"

/**
 * Whether a box shows in a view: test the one or two sides that face the camera.
 * @param minX its smallest x
 * @param minZ its smallest z
 * @param maxX its largest x
 * @param maxZ its largest z
 * @param rows the row of samples
 * @param view the view
 * @return 1 when a side shows or the camera stands in the box
 */
s32 depthSamplesClipRectTest(s32 minX, s32 minZ, s32 maxX, s32 maxZ, s32 rows, s32 view) {
    SceneCamera *camera = &((Scene *)sceneGet())->views[view];
    s32 viewX = camera->x;
    s32 viewZ = camera->z;

    if (viewX < minX) {
        if (viewZ < minZ) {
            if (lookupAndResolveEntry(minX, minZ, maxX, minZ, rows, view)) {
                return 1;
            }
            return lookupAndResolveEntry(minX, minZ, minX, maxZ, rows, view);
        }
        if (viewZ > maxZ) {
            if (lookupAndResolveEntry(minX, minZ, minX, maxZ, rows, view)) {
                return 1;
            }
            return lookupAndResolveEntry(minX, maxZ, maxX, maxZ, rows, view);
        }
        return lookupAndResolveEntry(minX, minZ, minX, maxZ, rows, view);
    }
    if (viewX > maxX) {
        if (viewZ < minZ) {
            if (lookupAndResolveEntry(minX, minZ, maxX, minZ, rows, view)) {
                return 1;
            }
            return lookupAndResolveEntry(maxX, minZ, maxX, maxZ, rows, view);
        }
        if (viewZ > maxZ) {
            if (lookupAndResolveEntry(maxX, minZ, maxX, maxZ, rows, view)) {
                return 1;
            }
            return lookupAndResolveEntry(maxX, maxZ, minX, maxZ, rows, view);
        }
        return lookupAndResolveEntry(maxX, minZ, maxX, maxZ, rows, view);
    }
    if (viewZ < minZ) {
        return lookupAndResolveEntry(minX, minZ, maxX, minZ, rows, view);
    }
    if (viewZ > maxZ) {
        return lookupAndResolveEntry(minX, maxZ, maxX, maxZ, rows, view);
    }
    return 1;
}

/**
 * Whether a box shows in a view and is near enough.
 * @param minX its smallest x
 * @param minZ its smallest z
 * @param maxX its largest x
 * @param maxZ its largest z
 * @param rows the row of samples
 * @param view the view
 * @param sideRange how far a side may be from the camera
 * @param cornerRange how far a corner may be, squared
 * @return 1 when a side shows or the camera stands in the box
 */
s32 depthSamplesClipRectTestFlipped(s32 minX, s32 minZ, s32 maxX, s32 maxZ, s32 rows, s32 view, s32 sideRange,
                                    s32 cornerRange) {
    SceneCamera *camera = &((Scene *)sceneGet())->views[view];
    s32 viewX = camera->x;
    s32 viewZ = camera->z;

    if (viewX < minX) {
        if (viewZ < minZ) {
            if ((viewX - minX) * (viewX - minX) + (viewZ - minZ) * (viewZ - minZ) > cornerRange) {
                return 0;
            }
            if (lookupAndResolveEntry(minX, minZ, maxX, minZ, rows, view)) {
                return 1;
            }
            return lookupAndResolveEntry(minX, minZ, minX, maxZ, rows, view);
        }
        if (viewZ > maxZ) {
            if ((viewX - minX) * (viewX - minX) + (viewZ - maxZ) * (viewZ - maxZ) > cornerRange) {
                return 0;
            }
            if (lookupAndResolveEntry(minX, minZ, minX, maxZ, rows, view)) {
                return 1;
            }
            return lookupAndResolveEntry(minX, maxZ, maxX, maxZ, rows, view);
        }
        if (minX - viewX > sideRange) {
            return 0;
        }
        return lookupAndResolveEntry(minX, minZ, minX, maxZ, rows, view);
    }
    if (viewX > maxX) {
        if (viewZ < minZ) {
            if ((viewX - maxX) * (viewX - maxX) + (viewZ - minZ) * (viewZ - minZ) > cornerRange) {
                return 0;
            }
            if (lookupAndResolveEntry(minX, minZ, maxX, minZ, rows, view)) {
                return 1;
            }
            return lookupAndResolveEntry(maxX, minZ, maxX, maxZ, rows, view);
        }
        if (viewZ > maxZ) {
            if ((viewX - maxX) * (viewX - maxX) + (viewZ - maxZ) * (viewZ - maxZ) > cornerRange) {
                return 0;
            }
            if (lookupAndResolveEntry(maxX, minZ, maxX, maxZ, rows, view)) {
                return 1;
            }
            return lookupAndResolveEntry(maxX, maxZ, minX, maxZ, rows, view);
        }
        if (viewX - maxX > sideRange) {
            return 0;
        }
        return lookupAndResolveEntry(maxX, minZ, maxX, maxZ, rows, view);
    }
    if (viewZ < minZ) {
        if (minZ - viewZ > sideRange) {
            return 0;
        }
        return lookupAndResolveEntry(minX, minZ, maxX, minZ, rows, view);
    }
    if (viewZ > maxZ) {
        if (viewZ - maxZ > sideRange) {
            return 0;
        }
        return lookupAndResolveEntry(minX, maxZ, maxX, maxZ, rows, view);
    }
    return 1;
}
