#include "game/scene_visibility.h"
#include "game/scene_records.h"
#include "game/scene_calls.h"
#include "ultra64.h"
#include "game/sys_80076000.h"
#include "game/mapped_calls.h"
#include "game/mapped_data.h"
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

static inline s32 levelPointInRadius(f32 y, f32 x, SceneCamera *view) {
    f32 dy = view->x - y;
    f32 dx = view->z - x;
    if (dy * dy + dx * dx < (f32)D_801C9174) return 1;
    return 0;
}

/**
 * Whether a ground point is inside the view distance of a camera.
 * @param px the ground z of the point
 * @param py the ground x of the point
 * @param x the ground z of the camera
 * @param y the ground x of the camera
 * @return 1 when it is inside
 */
static inline s32 viewReachesPoint(f32 px, f32 py, f32 x, f32 y) {
    f32 dy = y - py;
    f32 dx = x - px;
    s32 inside = 0;

    if (dy * dy + dx * dx < (f32)D_801C9174) {
        inside = 1;
    }
    return inside;
}

/**
 * Whether one of the corners of a quad is near enough to a view.
 * @param corners the ground corners, z first
 * @param view the view
 * @return 1 when one is
 */
static inline s32 quadInRadius(f32 (*corners)[2], SceneCamera *view) {
    s32 i;

    for (i = 0; i < 4; i++) {
        if (levelPointInRadius(corners[i][1], corners[i][0], view)) {
            return 1;
        }
    }
    return 0;
}

/**
 * Queue a model for each view that is near a ground quad and sees it.
 * @param arg0 the scene
 * @param arg1 which model
 * @param arg2 the matrix
 * @param arg3 the draw layer
 * @param arg4 the animation frame
 * @param arg5 the corners of the quad
 * @param arg6 the height of the quad
 */
void sceneQueueQuadForVisibleViews(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, void *arg5, s32 arg6) {
    s32 count = gameModeGet();
    s32 i, j;
    SceneCamera *view;

    for (i = 0; i < count; i++) {
        for (j = 0, view = &((Scene *)arg0)->views[i]; j < 4; j++) {
            if (levelPointInRadius(((PointZX *)arg5)[j].x, ((PointZX *)arg5)[j].z, view)) {
                if (sceneViewQuadIsCulled(arg5, arg6, view) == 0) {
                    sceneAddModelPartDrawItem((Scene *)arg0, arg1, (void *)arg2, 0, arg3, arg4, i);
                }
                break;
            }
        }
    }
}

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
    SceneCamera *view;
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

u8 sceneSphereVisibleMask(Scene *table, f32 x, f32 y, f32 radius) {
    u8 mask = 0;
    s32 count = gameModeGet();
    s32 i;
    s32 j;

    for (i = 0; i < count; i++) {
        SceneCamera *point;

        j = 0;
        point = &table->views[i];
        for (; j < 4; j++) {
            f32 dx = point->x - x;
            f32 dy = point->z - y;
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

void sceneDrawModelIfVisible(s32 scene, s32 model, s32 matrix, s32 layer, s32 phase, void *point) {
    s32 count = gameModeGet();
    s32 i;
    SceneCamera *view;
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
    SceneCamera *view;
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
    SceneCamera *view;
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
    SceneCamera *view;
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

/**
 * Queue the parts of a model that always face the camera, for some views.
 * @param level the scene
 * @param model which model, or -1 for none
 * @param point where it stands
 * @param layer the draw layer
 * @param scaleX the width scale
 * @param scaleY the height scale
 * @param angle the angle around the line of sight
 * @param commands the commands to run before the part, copied in front of it
 * @param count how many commands
 * @param mask one bit for each view
 */
static inline void sceneQueueBillboardParts(Scene *level, s32 model, f32 *point, s32 layer, f32 scaleX, f32 scaleY, u16 angle,
                                            Gfx *commands, s32 count, u8 mask) {
    s32 view, i;
    SceneModelRef *ref;
    SceneModelRange *group;
    PointZX center;
    Gfx *list;
    SceneModelPart *part;

    if (model == -1) {
        return;
    }
    ref = &level->modelRefs[model];
    center.x = point[0];
    center.z = point[2];
    group = &level->modelGroups[ref->first];
    if (count > 0) {
        for (i = 0; i < group->count; i++) {
            part = &level->modelParts[group->first + i];
            list = gfxCopyListWithBranch(commands, count, &((Gfx *)level->parts)[part->part]);
            for (view = 0; view < 4; view++) {
                if ((mask >> view) & 1) {
                    part = &level->modelParts[group->first + i];
                    billboardGroupAddItem((u32)&((Gfx *)level->frames)[part->frame], (s32)list, point, scaleX, scaleY, angle, view, layer);
                }
            }
        }
    } else {
        for (view = 0; view < 4; view++) {
            if ((mask >> view) & 1) {
                for (i = 0; i < group->count; i++) {
                    part = &level->modelParts[group->first + i];
                    billboardGroupAddItem((u32)&((Gfx *)level->frames)[part->frame], (s32)&((Gfx *)level->parts)[part->part], point, scaleX,
                                          scaleY, angle, view, layer);
                }
            }
        }
    }
}

/**
 * Queue a model that always faces the camera for each view that sees its sphere.
 * @param scene the scene
 * @param model which model, or -1 for none
 * @param point where it stands
 * @param layer the draw layer
 * @param scaleX the width scale
 * @param scaleY the height scale
 * @param angle the angle around the line of sight
 * @param commands commands to copy in front of each part
 * @param count how many commands
 * @param radius the radius of the sphere |
 */
void sceneQueueSphereForVisibleViews(void *scene, s32 model, void *point, s32 layer, f32 scaleX, f32 scaleY, u16 angle, Gfx *commands, s32 count, f32 radius) {
    u8 mask = 0;
    s32 views = gameModeGet();
    s32 i;
    SceneCamera *view;
    f32 x, z;

    for (i = 0; i < views; i++) {
        x = ((f32 *)point)[0];
        z = ((f32 *)point)[2];
        view = &((Scene *)scene)->views[i];
        if (levelPointInRadius(x, z, view) && sceneViewSphereIsCulled(x, z, radius, view) == 0) {
            mask |= 1 << i;
        }
    }
    if ((u8)mask) {
        sceneQueueBillboardParts(scene, model, point, layer, scaleX, scaleY, angle, commands, count, mask);
    }
}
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

s32 angleFromRadiansLookup(f32);
s32 noopStub80106D08(s32, s32, s32, s32, s32, s32 *);
void matrixUnpackFixed(f32 *values, u32 *packed);
#include "game/scene_resources.h"

/* The length of a place over the ground, and the longer of two lengths. */
#define GROUND_LENGTH(place) sqrtf((place).x * (place).x + (place).z * (place).z)
#define LONGER(a, b) ((a) > (b) ? (a) : (b))

/**
 * Put the box of an object's model on the grid, at the place and heading of the object.
 * @param scene the scene
 * @param object the object
 * @param record its record on the grid |
 */
void objectComputeBoundingCorners(Scene *scene, SceneObject *object, s32 record) {
    Vec3f corners[4] = {{0.0f, 0.0f, 0.0f}, {0.0f, 0.0f, 0.0f}, {0.0f, 0.0f, 0.0f}, {0.0f, 0.0f, 0.0f}};
    Vec3f turned[4];
    PointZX flat[4];
    f32 matrix[4][4];
    SceneModelRef *model = &scene->modelRefs[object->model];
    f32 radius;
    s32 i, x, z;

    corners[0].x = model->minX;
    corners[0].z = model->minZ;
    corners[1].x = model->maxX;
    corners[1].z = model->minZ;
    corners[2].x = model->maxX;
    corners[2].z = model->maxZ;
    corners[3].x = model->minX;
    corners[3].z = model->maxZ;
    matrixUnpackFixed(matrix[0], (u32 *)object->transform);
    for (i = 0; i < 4; i++) {
        matrixTransformPoint(matrix, &corners[i], &turned[i]);
        flat[i].x = turned[i].x;
        flat[i].z = turned[i].z;
    }
    radius = LONGER(LONGER(GROUND_LENGTH(corners[0]), GROUND_LENGTH(corners[1])), LONGER(GROUND_LENGTH(corners[2]), GROUND_LENGTH(corners[3])));
    x = matrix[3][0];
    z = matrix[3][2];
    noopStub80106D08(record, x, z, (s32)radius,
                     (u16)(matrix[2][0] < 0.0f ? -angleFromRadiansLookup(matrix[2][2]) : angleFromRadiansLookup(matrix[2][2])), flat);
}

/**
 * Whether a ground point is inside the view distance of a view.
 * @param x the point along x
 * @param z the point along z
 * @param view the view
 * @return 1 when it is inside, else 0
 */
static inline s32 viewReaches(f32 x, f32 z, SceneCamera *view) {
    f32 dx = view->x - x;
    f32 dz = view->z - z;
    s32 inside = 0;

    if (dx * dx + dz * dz < (f32)D_801C9174) {
        inside = 1;
    }
    return inside;
}

/**
 * The display list of a part of a model at one of its frames.
 * @param part the part
 * @param frame the frame, or -1 to run through them and -2 to do so at half the speed
 * @return the number of the display list
 */
static inline s32 partFrame(SceneModelPart *part, s32 frame) {
    u32 animation = part->animation;

    if (frame >= 0) {
        return (animation & 0x7FF) + frame;
    }
    if (frame == -1) {
        return (animation & 0x7FF) + D_801B4AA0 % (animation >> 11);
    }
    return (animation & 0x7FF) + (D_801B4AA0 >> 1) % (animation >> 11);
}

/**
 * Queue a part of a model at a point for every view that is near and sees it.
 * @param scene the scene
 * @param part the part
 * @param matrix the matrix
 * @param point the point
 * @param frame the frame, or -1 to run through them and -2 to do so at half the speed |
 */
void sceneQueuePointForVisibleViews(Scene *scene, SceneModelPart *part, ViewMatrix *matrix, Vec3f *point, s32 frame) {
    s32 count = gameModeGet();
    s32 view;
    SceneCamera *camera;
    f32 x;

    for (view = 0; view < count; view++) {
        x = point->x;
        camera = &scene->views[view];
        if (viewReaches(x, point->z, camera) && !viewConeIsCulled(x, point->z, camera)) {
            if (part->animation == 0) {
                drawGroupAddItem((Gfx *)scene->frames + part->frame, (Gfx *)scene->parts + part->part, matrix, NULL, NULL, view, 3);
            } else {
                drawGroupAddItem((Gfx *)scene->frames + part->frame, (Gfx *)scene->parts + part->part, matrix, NULL,
                                 &((Gfx *)scene->frames)[part->frame + partFrame(part, frame)], view, 3);
            }
        }
    }
}

s32 soundSetVolumeByNearestPlayer(s32 soundId, f32 x, f32 z) {
    s32 count = gameModeGet();
    Scene *scene = D_801C9170;
    f32 volume = 0.0f;
    s32 i;

    for (i = 0; i < count; i++) {
        f32 dx = x - scene->views[i].x;
        f32 dz = z - scene->views[i].z;
        f32 gain = 1.0 / ((dx * dx + dz * dz) * 0.0000002 + 1.0);

        if (volume < gain) {
            volume = gain;
        }
    }
    if (0.2 < volume) {
        s32 slot = soundPlayEffectSlot(soundId, 0);

        soundSetVolume(slot, (s16)(s32)(volume * 28672.0f));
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
        f32 gain = 1.0 / ((dx * dx + dz * dz) * 0.0000002 + 1.0);

        if (volume < gain) {
            volume = gain;
        }
    }
    if (0.2 < volume) {
        soundSetVolume(soundPlayEffectSlot(soundId, 0), (s16)(s32)(scale * volume * 28672.0f));
    }
}


s32 pointInsideBounds(f32 arg0, f32 arg1) {
    s32 var_v0;

    var_v0 = 0;
    if ((((GroundBounds *)D_801C9170)->minX < arg0) && (arg0 < ((GroundBounds *)D_801C9170)->maxX) && (((GroundBounds *)D_801C9170)->minZ < arg1) && (arg1 < ((GroundBounds *)D_801C9170)->maxZ)) {
        var_v0 = 1;
    }
    return var_v0;
}

/**
 * Mark a model as used.
 * @param arg0 which model, or -1 for none |
 */
inline void sceneMarkModelRef(s32 arg0) {
    u8 *ref;

    if (arg0 != -1) {
        ref = (u8 *)D_801C9170->modelRefs + arg0 * 12;
        *ref = 1;
    }
}
/**
 * Mark the models that players bring along as used, so that they stay loaded.
 */
void sceneMarkPlayerModelRefs(void) {
    sceneMarkModelRef(D_auto_802D5A46[0]);
    sceneMarkModelRef(D_auto_802D5A46[1]);
    sceneMarkModelRef(D_auto_802D5A46[2]);
    sceneMarkModelRef(D_auto_802D5A46[3]);
    sceneMarkModelRef(D_auto_802D5A46[6]);
    sceneMarkModelRef(D_auto_802D5A46[7]);
    sceneMarkModelRef(D_auto_802D5A46[8]);
    sceneMarkModelRef(D_auto_802D5A46[9]);
    sceneMarkModelRef(D_auto_802D5A46[14]);
    sceneMarkModelRef(D_auto_802D5A46[16]);
    sceneMarkModelRef(D_auto_802D5A46[17]);
    sceneMarkModelRef(D_auto_802D5A46[18]);
    sceneMarkModelRef(D_auto_802D5A46[19]);
    sceneMarkModelRef(D_auto_802D5A46[20]);
    sceneMarkModelRef(D_auto_802D5A46[21]);
    sceneMarkModelRef(D_auto_802D5A46[22]);
    sceneMarkModelRef(D_auto_802D5A46[23]);
    sceneMarkModelRef(D_auto_802D5A46[28]);
    sceneMarkModelRef(D_auto_802D5A46[29]);
    sceneMarkModelRef(D_auto_802D5A46[30]);
    sceneMarkModelRef(D_auto_802D5A46[31]);
    sceneMarkModelRef(D_auto_802D5A46[32]);
    sceneMarkModelRef(D_auto_802D5A46[33]);
    sceneMarkModelRef(D_auto_802D5A46[34]);
    sceneMarkModelRef(D_auto_802D5A46[35]);
}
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
