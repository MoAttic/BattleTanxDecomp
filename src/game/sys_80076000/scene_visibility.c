#include "game/scene_visibility.h"
#include "game/scene_records.h"
#include "game/scene_calls.h"
#include "ultra64.h"
#include "game/sys_80076000.h"
#include "game/mapped_calls.h"
#include "game/mapped_data.h"
#include "span_1000/code_800e9538.h"
#include <ultra64.h>
#include "game/mapped_calls.h"
#include "game/mapped_data.h"
#include "game/sys_80076000.h"
#include "shared/bt_span_1000_code_8007a470.h"
#include "span_1000/code_8008011c.h"
#include "span_1000/code_800824e4.h"

#include "include_asm.h"

INCLUDE_DATA("span_1000", D_8008633C);

#include "shared/bt_span_1000_code_800824e4.h"
#include "game/sys_80076000.h"
#include "shared/bt_span_1000_code_8007a470.h"


static inline void drawSceneObject(Scene *scene, SceneObject *object, s32 view)
{
    switch (object->kind) {
    case 0:
        sceneAddModelPartDrawItem(scene, object->model, 0, object->transform, 0,
            ((object->flags & 15) < 14) ? (object->flags & 15) : (object->flags & 15) - 16, view);
        break;
    case 28:
        sceneAddModelPartDrawItem(scene, object->model, 0, object->transform, 6,
            ((object->flags & 15) < 14) ? (object->flags & 15) : (object->flags & 15) - 16, view);
        break;
    case 29:
        sceneAddBillboardPartDrawItem(scene, object->model, 0, object->transform, 2, 6,
            ((object->flags & 15) < 14) ? (object->flags & 15) : (object->flags & 15) - 16, view);
        break;
    default:
        sceneAddModelPartDrawItem(scene, object->model, 0, object->transform, 2,
            ((object->flags & 15) < 14) ? (object->flags & 15) : (object->flags & 15) - 16, view);
        break;
    }
}

void sceneSweepVisibleBounds(Scene *scene)
{
    s32 positions[4][2];
    s32 state[4] = {0, 0, 0, 0};
    s32 modes[4];
    s32 limits[4][2];
    s32 ids[256];
    s32 views, count, sorted;
    SceneObject *objects;
    SceneBound *bounds;
    SceneBound *bound;
    SceneObject *object;
    s32 key, minimum, finished, group, view, index, found;
    f32 *rectangle;

    finished = 0;
    minimum = 1000000;
    if (D_801C9178 != viewDistance) {
        D_801C9178 = viewDistance;
        D_801C9174 = viewDistance * viewDistance;
        playerBuildPerspectiveMatrices(viewDistance);
    }
    view = 0;
    playerDepthTablesReset();
    views = gameModeGet();
    count = scene->boundCount;
    sorted = scene->sortedCount;
    bounds = scene->bounds;
    objects = scene->objects;
    for (view = 0; view < views; view++) {
        positions[view][0] = scene->views[view].x;
        positions[view][1] = scene->views[view].z;
        limits[view][0] = positions[view][0] - viewDistance - 450;
        limits[view][1] = positions[view][0] + viewDistance + 450;
        if (limits[view][0] < minimum) minimum = limits[view][0];
        modes[view] = scene->views[view].mode;
    }
    for (group = 0; group < sorted && bounds[group].key < minimum; group++) {}
    for (; group < sorted; group++) {
        bound = &bounds[group];
        key = bound->key;
        object = &objects[bound->object];
        for (view = 0; view < views; view++) {
            if (state[view] == 0 && key >= limits[view][0])
                state[view] = modes[view] != 0 ? 2 : 1;
            switch (state[view]) {
            case 1:
                if (limits[view][1] < key) {
                    state[view] = 3;
                    if (++finished == views) goto collected;
                    continue;
                }
                if (!(object->mode & 128)) continue;
                if (!((object->flags >> (view + 4)) & 1)) continue;
            depthSamplesClipRectWrite(bound->rectangle[0], bound->rectangle[1], bound->rectangle[2], bound->rectangle[3],
                object->mode & ~128, bound->object, view, viewDistance, D_801C9174);
                break;
            case 2:
                if (limits[view][1] < key) {
                    state[view] = 3;
                    if (++finished == views) goto collected;
                    continue;
                }
                if (!(object->mode & 128)) continue;
                if ((object->mode & ~128) < 2) continue;
                if (!((object->flags >> (view + 4)) & 1)) continue;
            depthSamplesClipRectWrite(bound->rectangle[0], bound->rectangle[1], bound->rectangle[2], bound->rectangle[3],
                object->mode & ~128, bound->object, view, viewDistance, D_801C9174);
                break;
            default:
                continue;
            }
        }
    }
collected:
    for (view = 0; view < views; view++) {
        found = sceneCollectUniqueIds(ids, view);
        for (index = 0; index < found; index++) {
            object = &objects[ids[index]];
            sceneAddModelPartDrawItem(scene, object->model, 0, object->transform, 2,
                ((object->flags & 15) < 14) ? (object->flags & 15) : (object->flags & 15) - 16, view);
        }
    }
    finished = 0;
    state[0] = 0;
    state[1] = 0;
    state[2] = 0;
    state[3] = 0;
    for (group = 0; group < sorted && bounds[group].key < minimum; group++) {}
    for (; group < sorted; group++) {
        bound = &bounds[group];
        key = bound->key;
        object = &objects[bound->object];
        rectangle = bound->rectangle;
        for (view = 0; view < views; view++) {
            if (state[view] == 0 && key >= limits[view][0])
                state[view] = modes[view] != 0 ? 2 : 1;
            switch (state[view]) {
            case 1:
                if (limits[view][1] < key) {
                    state[view] = 3;
                    if (++finished == views) goto unsorted;
                    continue;
                }
                if (object->mode & 128) continue;
                if (!((object->flags >> (view + 4)) & 1)) continue;
                if (depthSamplesClipRectTestFlipped(rectangle[0], rectangle[1], rectangle[2], rectangle[3],
                    object->mode & ~128, view, viewDistance, D_801C9174))
                    drawSceneObject(scene, object, view);
                break;
            case 2:
                if (limits[view][1] < key) {
                    state[view] = 3;
                    if (++finished == views) goto unsorted;
                    continue;
                }
                if ((object->mode & 128) && (object->mode & ~128) != 1) continue;
                if (!((object->flags >> (view + 4)) & 1)) continue;
                if (depthSamplesClipRectTestFlipped(rectangle[0], rectangle[1], rectangle[2], rectangle[3],
                    object->mode & ~128, view, viewDistance, D_801C9174))
                    drawSceneObject(scene, object, view);
                break;
            }
        }
    }
unsorted:
    finished = 0;
    state[0] = 0;
    state[1] = 0;
    state[2] = 0;
    state[3] = 0;
    for (group = sorted; group < count && bounds[group].key < minimum; group++) {}
    for (; group < count; group++) {
        bound = &bounds[group];
        object = &objects[bound->object];
        if (!object->flags) continue;
        key = bound->key;
        rectangle = bound->rectangle;
        for (view = 0; view < views; view++) {
            switch (state[view]) {
            case 0:
                if (key < limits[view][0]) continue;
                state[view] = 1;
            case 1:
                if (limits[view][1] < key) {
                    state[view] = 3;
                    if (++finished == views) return;
                    continue;
                }
                if (!((object->flags >> (view + 4)) & 1)) continue;
                if (depthSamplesClipRectTestFlipped(rectangle[0], rectangle[1], rectangle[2], rectangle[3],
                    object->mode & 127, view, viewDistance, D_801C9174))
                    drawSceneObject(scene, object, view);
                break;
            }
        }
    }
}

INCLUDE_DATA("span_1000", D_800714E8);
#include "shared/bt_span_1000_code_800824e4.h"
#include <ultra64.h>
#include "game/sys_80076000.h"
#include "shared/bt_span_1000_code_8007a470.h"
#include "span_1000/code_8007eba0.h"





static inline void submitLevelObject(Scene *level, SceneObject *obj, s32 view)
{
    switch (obj->kind) {
    case 0:
        sceneAddModelPartDrawItem(level, obj->model, 0, obj->transform, 0, ((((obj)->flags & 0xF) < 14) ? ((obj)->flags & 0xF) : ((obj)->flags & 0xF) - 16), view);
        break;
    case 0x1C:
        sceneAddModelPartDrawItem(level, obj->model, 0, obj->transform, 6, ((((obj)->flags & 0xF) < 14) ? ((obj)->flags & 0xF) : ((obj)->flags & 0xF) - 16), view);
        break;
    case 0x1D:
        sceneAddBillboardPartDrawItem(level, obj->model, 0, obj->transform, 2, 6, ((((obj)->flags & 0xF) < 14) ? ((obj)->flags & 0xF) : ((obj)->flags & 0xF) - 16), view);
        break;
    default:
        sceneAddModelPartDrawItem(level, obj->model, 0, obj->transform, 2, ((((obj)->flags & 0xF) < 14) ? ((obj)->flags & 0xF) : ((obj)->flags & 0xF) - 16), view);
        break;
    }
}
void sceneDispatchViewZones(Scene *level)
{
    s32 view[4][2];
    s32 modes[4];
    s32 slots[256];
    s32 objectCount;
    s32 groupCount;
    SceneObject *objects;
    SceneBound *groups;
    SceneBound *group;
    SceneObject *obj;
    s32 views;
    s32 i;
    s32 g;
    s32 k;
    s32 count;
    s32 flags;
    f32 *rect;
    s32 zoneFlags;
    playerDepthTablesReset();
    i = 0;
    views = gameModeGet();
    objectCount = level->boundCount;
    groupCount = level->sortedCount;
    groups = level->bounds;
    objects = level->objects;
    for (i = 0; i < views; i++) {
        view[i][0] = level->views[i].x;
        view[i][1] = level->views[i].z;
        modes[i] = level->views[i].mode;
    }
    for (g = 0; g < groupCount; g++) {
        group = &groups[g];
        obj = &objects[group->object];
        for (i = 0; i < views; i++) {
            if (modes[i] == 0) {
                zoneFlags = obj->mode;
                if ((zoneFlags & 0x80) && ((obj->flags >> (i + 4)) & 1)) {
                    sceneDrawRectEdgesForView(group->rectangle[0], group->rectangle[1], group->rectangle[2], group->rectangle[3], zoneFlags & ~0x80,
                                                  group->object, i);
                }
            } else {
                zoneFlags = obj->mode;
                if (!(zoneFlags & 0x80)) {
                    continue;
                }
                zoneFlags &= ~0x80;
                if (zoneFlags >= 2 && ((obj->flags >> (i + 4)) & 1)) {
                    sceneDrawRectEdgesForView(group->rectangle[0], group->rectangle[1], group->rectangle[2], group->rectangle[3], zoneFlags, group->object,
                                                  i);
                }
            }
        }
    }
    for (i = 0; i < views; i++) {
        count = sceneCollectUniqueIds(slots, i);
        for (k = 0; k < count; k++) {
            obj = &objects[slots[k]];
            sceneAddModelPartDrawItem(level, obj->model, 0, obj->transform, 2, ((((obj)->flags & 0xF) < 14) ? ((obj)->flags & 0xF) : ((obj)->flags & 0xF) - 16), i);
        }
    }
    for (g = 0; g < groupCount; g++) {
        group = &groups[g];
        obj = &objects[group->object];
        rect = group->rectangle;
        for (i = 0; i < views; i++) {
            if (modes[i] == 0) {
                flags = obj->mode;
                if (!(flags & 0x80) && ((obj->flags >> (i + 4)) & 1)) {
                    if (depthSamplesClipRectTest(rect[0], rect[1], rect[2], rect[3], flags & ~0x80, i)) {
                        submitLevelObject(level, obj, i);
                    }
                }
            } else {
                flags = obj->mode;
                if ((!(flags & 0x80) || (flags & ~0x80) == 1) && ((obj->flags >> (i + 4)) & 1)) {
                    if (depthSamplesClipRectTest(rect[0], rect[1], rect[2], rect[3], flags & ~0x80, i)) {
                        submitLevelObject(level, obj, i);
                    }
                }
            }
        }
    }
    for (g = groupCount; g < objectCount; g++) {
        group = &groups[g];
        obj = &objects[group->object];
        if (obj->flags == 0) {
            continue;
        }
        rect = group->rectangle;
        for (i = 0; i < views; i++) {
            if (!((obj->flags >> (i + 4)) & 1)) {
                continue;
            }
            if (depthSamplesClipRectTest(rect[0], rect[1], rect[2], rect[3], obj->mode & 0x7F, i)) {
                submitLevelObject(level, obj, i);
            }
        }
    }
}

#ifdef NON_MATCHING
typedef struct Record8008463CA {
    u8 reserved00[0x20];
    f32 value20;
    f32 value24;
} Record8008463CA;

typedef struct Record8008463CB {
    f32 value00;
    f32 value04;
} Record8008463CB;

void sceneQueueQuadForVisibleViews(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, void *arg5, s32 arg6) {
    f32 temp_f0;
    f32 temp_f2;
    s32 temp_v0;
    s32 var_a0;
    s32 var_s0;
    s32 var_s1;
    s32 var_v0;
    Record8008463CA *temp_a2;
    void *var_v1;

    temp_v0 = gameModeGet();
    var_s0 = 0;
    if (temp_v0 > 0) {
        var_s1 = 0x584;
        do {
            var_a0 = 0;
            temp_a2 = arg0 + var_s1;
            var_v1 = arg5;
loop_3:
            temp_f2 = temp_a2->value24 - ((Record8008463CB *)var_v1)->value04;
            temp_f0 = temp_a2->value20 - ((Record8008463CB *)var_v1)->value00;
            var_v0 = 0;
            if (((temp_f2 * temp_f2) + (temp_f0 * temp_f0)) < (f32) D_801C9174) {
                var_v0 = 1;
            }
            var_a0 += 1;
            if (var_v0 != 0) {
                if (sceneViewQuadIsCulled(arg5, arg6, temp_a2) == 0) {
                    sceneAddModelPartDrawItem(arg0, arg1, arg2, 0, arg3, arg4, var_s0);
                    var_s0 += 1;
                } else {
                    goto block_9;
                }
            } else {
                var_v1 += 8;
                if (var_a0 >= 4) {
block_9:
                    var_s0 += 1;
                } else {
                    goto loop_3;
                }
            }
            var_s1 += 0x2C;
        } while (var_s0 < temp_v0);
    }
}
#else
INCLUDE_ASM("span_1000", sceneQueueQuadForVisibleViews);
#endif

#include "game/sys_80076000.h"
static inline s32 withinRadius(f32 px, f32 py, f32 x, f32 y) {
    f32 dy = y - py;
    f32 dx = x - px;
    s32 inside = 0;
    if (dy * dy + dx * dx < (f32)D_801C9174) inside = 1;
    return inside;
}
s32 sceneQuadVisibleMask(Scene *scene, f32 (*quad)[2])
{
    s32 i = 0;
    u8 mask = 0;
    s32 count = gameModeGet();
    s32 j;
    SceneView *view;
    while (i < count) {
        j = 0;
        view = &scene->views[i];
        for (; j < 4; j++) {
            if (withinRadius(quad[j][0], quad[j][1], view->z, view->x)) {
                if (sceneViewQuadIsCulled(quad, 4, view) == 0) mask |= 1 << i;
                break;
            }
        }
        i++;
    }
    return mask;
}

#include "shared/bt_records.h"
#include "shared/bt_externs.h"

u8 sceneSphereVisibleMask(Unknown8008488CPart1 *table, f32 x, f32 y, f32 radius) {
    u8 mask = 0;
    s32 count = gameModeGet();
    s32 i;
    s32 j;

    for (i = 0; i < count; i++) {
        Unknown8008488C *point;

        j = 0;
        point = &table->value584[i];
        for (; j < 4; j++) {
            f32 dx = point->value24 - x;
            f32 dy = point->value20 - y;
            s32 inRange = 0;

            if (dx * dx + dy * dy < D_801C9174) {
                inRange = 1;
            }
            if (inRange) {
                if (sceneViewSphereIsCulled(x, y, radius, point) == 0) {
                    mask |= 1 << i;
                }
                break;
            }
        }
    }
    return mask;
}
#include "game/sys_80076000.h"
#include "shared/bt_span_1000_code_8007a470.h"
void sceneSpawnForMaskedPlayers(Scene *level, s32 arg1, void *arg2, s32 arg3, s32 arg4, u8 mask) {
    s32 i = 0;
    s32 count = gameModeGet();
    for (; i < count; i++) {
        if ((mask >> i) & 1) {
            sceneAddModelPartDrawItem(level, arg1, arg2, 0, arg3, arg4, i);
        }
    }
}

static inline s32 levelPointInRadius(f32 y, f32 x, SceneView *view) {
    f32 dy = view->x - y;
    f32 dx = view->z - x;
    if (dy * dy + dx * dx < (f32)D_801C9174) return 1;
    return 0;
}

void sceneDrawModelIfVisible(s32 scene, s32 model, s32 matrix, s32 layer, s32 phase, void *point) {
    s32 count = gameModeGet();
    s32 i;
    SceneView *view;
    f32 x, y;

    for (i = 0; i < count; i++) {
        y = ((f32 *)point)[1];
        x = ((f32 *)point)[0];
        view = &((Scene *)scene)->views[i];
        if (levelPointInRadius(y, x, view) && viewConeIsCulled(y, x, view) == 0) {
            sceneAddModelPartDrawItem((Scene *)scene, model, (void *)matrix, 0, layer, phase, i);
        }
    }
}

void sceneDrawModelIfVisibleMasked(s32 scene, s32 model, s32 matrix, s32 layer, s32 phase, void *point, u8 enabled) {
    s32 count = gameModeGet();
    s32 i;
    SceneView *view;
    f32 x, y;

    for (i = 0; i < count; i++) {
        if (!(enabled && (1U << i))) {
            continue;
        }
        y = ((f32 *)point)[1];
        x = ((f32 *)point)[0];
        view = &((Scene *)scene)->views[i];
        if (levelPointInRadius(y, x, view) && viewConeIsCulled(y, x, view) == 0) {
            sceneAddModelPartDrawItem((Scene *)scene, model, (void *)matrix, 0, layer, phase, i);
        }
    }
}

#include "game/sys_80076000.h"
void sceneDrawModelIfSphereVisible(Scene *scene, s32 model, void *matrix, void *anchor, s32 layer, s32 phase, f32 *pos, f32 radius)
{
    f32 y;
    s32 count = gameModeGet();
    s32 i;
    SceneView *view;
    for (i = 0; i < count; i++) {
        y = pos[1];
        view = &scene->views[i];
        if (levelPointInRadius(y, pos[0], view) && sceneViewSphereIsCulled(pos[1], pos[0], radius, view) == 0) {
            sceneAddModelPartDrawItem(scene, model, matrix, anchor, layer, phase, i);
        }
    }
}

void sceneQueueDrawForVisibleViews(s32 scene, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6, s32 arg7, void *point, f32 radius) {
    u8 mask = 0;
    s32 count = gameModeGet();
    s32 i;
    SceneView *view;
    f32 x, y;

    for (i = 0; i < count; i++) {
        y = ((f32 *)point)[1];
        x = ((f32 *)point)[0];
        view = &((Scene *)scene)->views[i];
        if (levelPointInRadius(y, x, view) && sceneViewSphereIsCulled(y, x, radius, view) == 0) {
            mask |= 1 << i;
        }
    }
    if ((u8)mask) {
        sceneQueueModelPartsForViews(scene, arg1, arg2, arg3, arg4, arg5, arg6, arg7, (u8)mask);
    }
}

#include "game/sys_80076000.h"

/**
 * Queue model parts for every view with the default view mask.
 *
 * @behavior Forward the arguments to sceneQueueModelPartsForViews with the mask 0xF.
 */
void tableInsertDefaultLimit(void *table, s32 model, s32 view, s32 fixed, s32 layer, s32 frame, s32 source,
                             s32 count) {
    sceneQueueModelPartsForViews(table, model, view, fixed, layer, frame, source, count, 0xF);
}

#ifdef NON_MATCHING
void sceneQueueSphereForVisibleViews(void *arg0, s32 arg1, void *arg2, s32 arg3, f32 arg4, f32 arg5, u16 arg6, Gfx *arg7, s32 arg8, f32 arg9) {
    u16 sp2E;
    Gfx *temp_s4;
    SceneView *temp_a3;
    f32 temp_f0;
    f32 temp_f12;
    f32 temp_f14;
    f32 temp_f2;
    s32 temp_a0;
    s32 temp_v0;
    s32 var_s0;
    s32 var_s0_2;
    s32 var_s0_3;
    s32 var_s1;
    s32 var_s1_2;
    s32 var_s1_3;
    s32 var_s2;
    s32 var_v0;
    s32 var_v0_2;
    s32 var_v0_3;
    void *temp_a2;
    void *temp_s2;

    var_s2 = 0;
    sp2E = arg6;
    temp_v0 = gameModeGet();
    var_s0 = 0;
    if (temp_v0 > 0) {
        var_s1 = 0x584;
        do {
            temp_f12 = (*(f32 *)((u8 *)(arg2) + 0));
            temp_a3 = arg0 + var_s1;
            temp_f0 = temp_a3->x - temp_f12;
            temp_f14 = (*(f32 *)((u8 *)(arg2) + 8));
            temp_f2 = temp_a3->z - temp_f14;
            var_v0 = 0;
            if (((temp_f0 * temp_f0) + (temp_f2 * temp_f2)) < (f32) D_801C9174) {
                var_v0 = 1;
            }
            if ((var_v0 != 0) && (sceneViewSphereIsCulled(temp_f12, temp_f14, arg9, temp_a3) == 0)) {
                var_s2 |= 1 << var_s0;
            }
            var_s0 += 1;
            var_s1 += 0x2C;
        } while (var_s0 < temp_v0);
    }
    temp_a0 = var_s2 & 0xFF;
    if ((temp_a0 != 0) && (arg1 != -1)) {
        temp_s2 = (*(s32 *)((u8 *)(arg0) + 0x574)) + ((*(u16 *)((u8 *)(((*(s32 *)((u8 *)(arg0) + 0x570)) + (arg1 * 0xC))) + 2)) * 4);
        if (arg8 > 0) {
            var_s1_2 = 0;
            if ((s32) (*(u8 *)((u8 *)(temp_s2) + 0)) > 0) {
loop_13:
                var_s0_2 = 0;
                temp_s4 = gfxCopyListWithBranch(arg7, arg8, (*(s32 *)((u8 *)(arg0) + 0x580)) + ((*(s32 *)((u8 *)(((*(s32 *)((u8 *)(arg0) + 0x578)) + (((*(u16 *)((u8 *)(temp_s2) + 2)) + var_s1_2) * 0xC))) + 4)) * 8));
                var_v0_2 = temp_a0 >> 0;
                do {
                    if (var_v0_2 & 1) {
                        billboardGroupAddItem((*(s32 *)((u8 *)(arg0) + 0x57C)) + (*(s32 *)((*(s32 *)((u8 *)(arg0) + 0x578)) + (((*(u16 *)((u8 *)(temp_s2) + 2)) + var_s1_2) * 0xC)) * 8), temp_s4, arg2, arg4, arg5, (s32) sp2E, var_s0_2, arg3);
                    }
                    var_s0_2 += 1;
                    var_v0_2 = temp_a0 >> var_s0_2;
                } while (var_s0_2 < 4);
                var_s1_2 += 1;
                if (var_s1_2 < (s32) (*(u8 *)((u8 *)(temp_s2) + 0))) {
                    goto loop_13;
                }
            }
        } else {
            var_s0_3 = 0;
            var_v0_3 = temp_a0 >> 0;
            do {
                if (var_v0_3 & 1) {
                    var_s1_3 = 0;
                    if ((s32) (*(u8 *)((u8 *)(temp_s2) + 0)) > 0) {
                        do {
                            temp_a2 = (*(s32 *)((u8 *)(arg0) + 0x578)) + (((*(u16 *)((u8 *)(temp_s2) + 2)) + var_s1_3) * 0xC);
                            billboardGroupAddItem((*(s32 *)((u8 *)(arg0) + 0x57C)) + ((*(s32 *)((u8 *)(temp_a2) + 0)) * 8), (*(s32 *)((u8 *)(arg0) + 0x580)) + ((*(s32 *)((u8 *)(temp_a2) + 4)) * 8), arg2, arg4, arg5, (s32) sp2E, var_s0_3, arg3);
                            var_s1_3 += 1;
                        } while (var_s1_3 < (s32) (*(u8 *)((u8 *)(temp_s2) + 0)));
                    }
                }
                var_s0_3 += 1;
                var_v0_3 = temp_a0 >> var_s0_3;
            } while (var_s0_3 < 4);
        }
    }
}
#else
INCLUDE_ASM("span_1000", sceneQueueSphereForVisibleViews);
#endif
#include "shared/bt_gfx.h"
#include "game/sys_80076000.h"
void gfxRelocateVertexCommands(Gfx *list, s32 count, s32 offset) {
    s32 i;
    for (i = 0; i < count; i++) {
        if (list[i].words.w0 == 0xB8000000) {
            break;
        }
        if ((*(u8 *)&list[i]) == 0x04) {
            list[i].words.w1 += offset;
        }
    }
}

void gfxRelocateTextureCommands(Gfx *commands, s32 count, s32 offset) {
    s32 i;
    for (i = 0; i < count; i++) {
        if (commands[i].words.w0 == 0xB8000000) {
            break;
        }
        if ((*(u8 *)&commands[i]) == 0xFD) {
            commands[i].words.w1 += offset;
        }
    }
}

#include "shared/bt_span_1000_code_800824e4.h"
/* Original packets use the classic F3DEX command encoding. */
#undef F3DEX_GBI_2

#include "span_1000/code_800824e4.h"


                          /* unable to generate initializer: unknown type */







/* unable to generate initializer: unknown type */

/* Rewrites matching display-list entries using the paired lookup tables. */
void gfxListPatchApply(void *list, s32 count) {
    const Gfx *pattern;
    const Gfx *replacement;
    s32 end;
    s32 index;
    Gfx *command = list;
    Gfx *entry;

    if (count > 0) {
        u32 endCommand = (u32)G_ENDDL << 24;
        const Gfx *patterns = D_80125860;
        const Gfx *replacements = D_801258D8;

        end = (count << 3) + (u32)command;
nextCommand:
        if (command->words.w0 != endCommand) {
            index = 0;
            entry = command;
            replacement = replacements;
            pattern = patterns;
            do {
                if (pattern->words.w0 == entry->words.w0 && pattern->words.w1 == entry->words.w1) {
                    u32 first = replacement->words.w0;
                    u32 second = replacement->words.w1;

                    entry->words.w0 = first;
                    entry->words.w1 = second;
                }
                replacement++;
                index++;
                pattern++;
            } while (index < 15);
            command++;
            if ((s32)command < end) {
                goto nextCommand;
            }
        }
    }
}

void gfxListPatchRevert(void *list, s32 count) {
    const Gfx *pattern;
    const Gfx *replacement;
    s32 end;
    s32 index;
    Gfx *command = list;
    Gfx *entry;

    if (count > 0) {
        u32 endCommand = (u32)G_ENDDL << 24;
        const Gfx *patterns = D_801258D8;
        const Gfx *replacements = D_80125860;

        end = (count << 3) + (u32)command;
nextCommand:
        if (command->words.w0 != endCommand) {
            index = 0;
            entry = command;
            replacement = replacements;
            pattern = patterns;
            do {
                if (pattern->words.w0 == entry->words.w0 && pattern->words.w1 == entry->words.w1) {
                    u32 first = replacement->words.w0;
                    u32 second = replacement->words.w1;

                    entry->words.w0 = first;
                    entry->words.w1 = second;
                }
                replacement++;
                index++;
                pattern++;
            } while (index < 15);
            command++;
            if ((s32)command < end) {
                goto nextCommand;
            }
        }
    }
}

#include "shared/bt_span_1000_code_800824e4.h"

/* noopStub80085460 -- does nothing.
 *
 * Two words: the return and an empty delay slot. The cartridge keeps the entry point, so
 * something calls it; what it was meant to do, if anything, is not in the image.
 */

void noopStub80085460(void) {
}

/* noopStub80085468 -- does nothing.
 *
 * Two words: the return and an empty delay slot. The cartridge keeps the entry point, so
 * something calls it; what it was meant to do, if anything, is not in the image.
 */

void noopStub80085468(void) {
}

#ifdef NON_MATCHING
s32 angleFromRadiansLookup(f32);
s32 noopStub80106D08(s32, s32, s32, s32, s32, s32 *);
s32 matrixUnpackFixed(f32 (*)[4], void *, s32 *, f32 *);
#include "game/scene_resources.h"

void objectComputeBoundingCorners(void *arg0, void *arg1, s32 arg2) {
    f32 corners[12];
    f32 matrix[4][4];
    Vec3f sp48[4];
    s32 sp78[8];
    s32 *var_a2;
    s32 *var_s1;
    Vec3f *var_s0;
    f32 *var_a3;
    f32 *var_s2;
    f32 temp_f0;
    f32 temp_f20;
    f32 temp_f22;
    f32 var_f0;
    f32 var_f0_2;
    f32 var_f2;
    f32 var_f2_2;
    s32 var_s3;
    s32 var_v0;
    void *temp_v1;

    var_a3 = &corners[0];
    var_a2 = &D_800714E8;
    do {
        (*(f32 *)((u8 *)(var_a3) + 0)) = (*(f32 *)((u8 *)(var_a2) + 0));
        (*(s32 *)((u8 *)(var_a3) + 4)) = (s32) (*(s32 *)((u8 *)(var_a2) + 4));
        (*(s32 *)((u8 *)(var_a3) + 8)) = (s32) (*(s32 *)((u8 *)(var_a2) + 8));
        (*(s32 *)((u8 *)(var_a3) + 0xC)) = (s32) (*(s32 *)((u8 *)(var_a2) + 0xC));
        var_a2 += 4;
        var_a3 += 4;
    } while (var_a2 != (&D_800714E8 + 12));
    temp_v1 = (*(s32 *)((u8 *)(arg0) + 0x570)) + ((*(u16 *)((u8 *)(arg1) + 0x54)) * 0xC);
    corners[0] = (f32) (*(s16 *)((u8 *)(temp_v1) + 4));
    corners[2] = (f32) (*(s16 *)((u8 *)(temp_v1) + 6));
    corners[3] = (f32) (*(s16 *)((u8 *)(temp_v1) + 8));
    corners[5] = (f32) (*(s16 *)((u8 *)(temp_v1) + 6));
    corners[6] = (f32) (*(s16 *)((u8 *)(temp_v1) + 8));
    var_s3 = 0;
    corners[8] = (f32) (*(s16 *)((u8 *)(temp_v1) + 0xA));
    var_s1 = sp78;
    var_s0 = sp48;
    corners[9] = (f32) (*(s16 *)((u8 *)(temp_v1) + 4));
    var_s2 = &corners[0];
    corners[11] = (f32) (*(s16 *)((u8 *)(temp_v1) + 0xA));
    matrixUnpackFixed((f32 (*)[4]) matrix, arg1 + 8, var_a2, var_a3);
    do {
        matrixTransformPoint((f32 (*)[4]) matrix, (Vec3f *) var_s2, var_s0);
        var_s2 += 3;
        var_s3 += 1;
        (*(f32 *)((u8 *)(var_s1) + 4)) = (f32) var_s0->x;
        temp_f0 = var_s0->z;
        var_s0++;
        (*(f32 *)((u8 *)(var_s1) + 0)) = temp_f0;
        var_s1 += 2;
    } while (var_s3 < 4);
    if (sqrtf((corners[3] * corners[3]) + (corners[5] * corners[5])) < sqrtf((corners[0] * corners[0]) + (corners[2] * corners[2]))) {
        var_f0 = corners[2];
        var_f2 = corners[0] * corners[0];
    } else {
        var_f2 = corners[3] * corners[3];
        var_f0 = corners[5];
    }
    temp_f22 = sqrtf(var_f2 + (var_f0 * var_f0));
    if (sqrtf((corners[9] * corners[9]) + (corners[11] * corners[11])) < sqrtf((corners[6] * corners[6]) + (corners[8] * corners[8]))) {
        if (sqrtf((corners[6] * corners[6]) + (corners[8] * corners[8])) < temp_f22) {
            goto block_11;
        }
        goto block_14;
    }
    if (sqrtf((corners[9] * corners[9]) + (corners[11] * corners[11])) < temp_f22) {
block_11:
        if (sqrtf((corners[3] * corners[3]) + (corners[5] * corners[5])) < sqrtf((corners[0] * corners[0]) + (corners[2] * corners[2]))) {
            var_f0_2 = corners[2];
            var_f2_2 = corners[0] * corners[0];
        } else {
            var_f0_2 = corners[5];
            var_f2_2 = corners[3] * corners[3];
        }
    } else {
block_14:
        if (sqrtf((corners[9] * corners[9]) + (corners[11] * corners[11])) < sqrtf((corners[6] * corners[6]) + (corners[8] * corners[8]))) {
            var_f0_2 = corners[8];
            var_f2_2 = corners[6] * corners[6];
        } else {
            var_f2_2 = corners[9] * corners[9];
            var_f0_2 = corners[11];
        }
    }
    temp_f20 = sqrtf(var_f2_2 + (var_f0_2 * var_f0_2));
    if (matrix[2][0] < 0.0f) {
        var_v0 = -angleFromRadiansLookup(matrix[2][2]);
    } else {
        var_v0 = angleFromRadiansLookup(matrix[2][2]);
    }
    noopStub80106D08(arg2, (s32) matrix[3][0], (s32) matrix[3][2], (s32) temp_f20, var_v0 & 0xFFFF, sp78);
}

/**
 * Queue a model at a point for every view that sees it.
 *
 * @behavior For each active view, skip it when the point is out of its range or culled by its view cone. Otherwise
 * pick the animation command list for the frame and add the draw item for that view.
 */
void sceneQueuePointForVisibleViews(s32 session, s32 model, Unknown8008FC9C *xf, void *position, s32 frame)
{
    s32 count = gameModeGet();
    s32 view;
    f32 *point = position;
    SceneView *camera = ((Scene *)session)->views;
    s32 *offsets = (s32 *)model;
    Gfx **lists = (Gfx **)(session + 0x57C);

    for (view = 0; view < count; view++, camera++) {
        f32 dx = camera->x - point[0];
        f32 dz = camera->z - point[2];
        Gfx *commands = NULL;
        u16 animation;

        if (!(dx * dx + dz * dz < (f32)D_801C9174) ||
            viewConeIsCulled(point[0], point[2], camera)) {
            continue;
        }
        animation = *(u16 *)(model + 8);
        if (animation) {
            u32 index = frame;
            if (frame < 0) {
                u32 tick = frame == -1 ? D_801B4AA0 : D_801B4AA0 >> 1;
                index = tick % (animation >> 11);
            }
            commands = lists[0] + offsets[0] + (animation & 0x7FF) + index;
        }
        drawGroupAddItem(lists[0] + offsets[0], lists[1] + offsets[1], xf, NULL, commands, view, 3);
    }
}

#else
INCLUDE_ASM("span_1000", objectComputeBoundingCorners);
INCLUDE_ASM("span_1000", sceneQueuePointForVisibleViews);
#endif

s32 soundSetVolumeByNearestPlayer(s32 soundId, f32 x, f32 z) {
    s32 count = gameModeGet();
    Scene *scene = D_801C9170;
    f32 volume = 0.0f;
    s32 i;

    for (i = 0; i < count; i++) {
        f32 dx = x - scene->views[i].x;
        f32 dz = z - scene->views[i].z;
        f32 gain = D_80071520 / ((dx * dx + dz * dz) * D_80071518 + D_80071520);

        if (volume < gain) {
            volume = gain;
        }
    }
    if (D_auto_80071528 < volume) {
        s32 slot = soundPlayEffectSlot(soundId, 0);

        soundSetVolume(slot, (s16)(s32)(volume * D_auto_80071530));
        return slot;
    }
    return -1;
}

void soundPlayEffectByNearestPlayerDistance(s32 soundId, f32 x, f32 z, f32 scale) {
    s32 count = gameModeGet();
    Scene *scene = D_801C9170;
    f32 volume = 0.0f;
    s32 i;

    for (i = 0; i < count; i++) {
        f32 dx = x - scene->views[i].x;
        f32 dz = z - scene->views[i].z;
        f32 gain = D_auto_80071540 / ((dx * dx + dz * dz) * D_80071538 + D_auto_80071540);

        if (volume < gain) {
            volume = gain;
        }
    }
    if (D_auto_80071548 < volume) {
        soundSetVolume(soundPlayEffectSlot(soundId, 0), (s16)(s32)(scale * volume * D_auto_80071550));
    }
}

typedef struct Record80085D84A {
    f32 value00;
    f32 value04;
    f32 value08;
    f32 value0C;
} Record80085D84A;

s32 pointInsideBounds(f32 arg0, f32 arg1) {
    s32 var_v0;

    var_v0 = 0;
    if ((((Record80085D84A *)D_801C9170)->value00 < arg0) && (arg0 < ((Record80085D84A *)D_801C9170)->value08) && (((Record80085D84A *)D_801C9170)->value04 < arg1) && (arg1 < ((Record80085D84A *)D_801C9170)->value0C)) {
        var_v0 = 1;
    }
    return var_v0;
}

void sceneMarkModelRef(s32 arg0) {
    u8 *ref;

    if (arg0 != -1) {
        ref = (u8 *)D_801C9170->modelRefs + arg0 * 12;
        *ref = 1;
    }
}
#ifdef NON_MATCHING
void sceneMarkPlayerModelRefs(void) {
    s32 i;

    for (i = 0; i < 36; i++) {
        if (i < 4 || (i >= 6 && i < 10) || i == 14 ||
            (i >= 16 && i < 24) || i >= 28) {
            sceneMarkModelRef(D_auto_802D5A46[i]);
        }
    }
}
#else
INCLUDE_ASM("span_1000", sceneMarkPlayerModelRefs);
#endif
#include "game/sys_80076000.h"
void viewDistanceStepDown(void)
{
    s32 value = viewDistance;
    if (value >= 1801) {
        viewDistance = value - 100;
        D_801C9174 = (value - 100) * (value - 100);
    }
}

void viewDistanceStepUp(void) {
    if (viewDistance < viewDistanceLimit()) {
        viewDistance += 50;
        D_801C9174 = viewDistance * viewDistance;
    }
}
