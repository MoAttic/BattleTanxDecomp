#include "game/scene_visibility.h"
#include "game/billboard.h"
#include "game/unit_actions.h"
#include "game/scene_records.h"
#include "game/model_calls.h"
#include "ultra64.h"
#include "game/sys_80076000.h"
#include "game/mapped_calls.h"
#include "game/mapped_data.h"
#include "shared/bt_externs.h"
#include "game/frame_lists.h"
#include "shared/bt_span_1000_code_8008011c.h"
#include "shared/bt_span_1000_code_80078e30.h"
#include "include_asm.h"
#include <PR/abi.h>
#include "shared/bt_common_types_d507c48987bb.h"
#include "shared/bt_span_1000_code_8007c700.h"
#include <ultra64.h>
#include "shared/bt_records.h"
#include "shared/bt_span_1000_code_8007eba0.h"
#include "game/effect_calls.h"
#include "game/hud_data.h"
#include "game/object_calls.h"
#include "game/render_calls.h"
#include "game/scene_calls.h"
#include "game/scene_resources.h"
#include "game/vehicle_data.h"
#include "game/world_calls.h"
#include "shared/bt_span_1000_code_80094704.h"
#include "shared/bt_span_1000_code_800a27d0.h"
#include "shared/bt_span_1000_code_800a5050.h"
#include "span_1000/code_800abfd0.h"
#include "shared/bt_span_1000_code_8007a470.h"
#include "span_1000/code_8007eba0.h"
#include "shared/bt_span_1000_code_800f45c8.h"
#include "shared/bt_gfx.h"
#include "span_1000/code_8008011c.h"
#include "span_1000/code_800a27d0.h"
#include "shared/bt_player.h"

s32 value80125854Get(void) {
    return (s32) D_80125854;
}

              /* size 0x0 */

void value80125854Set(s32 arg0) {
    D_80125854 = (u8) arg0;
}

int scratchPoolReset(void) {
    D_801C918C = D_801C9190;
    D_801C9188 = 0xF8240;
}

inline u8 *scratchPoolAlloc(s32 size)
{
    u8 *result;
    size = (size + 7) & ~7;
    if (D_801C9188 < size) {
        return 0;
    }
    result = D_801C918C;
    D_801C9188 -= size;
    D_801C918C = result + size;
    return result;
}

#include "shared/bt_span_1000_code_8008011c.h"
#include <PR/abi.h>
#include "span_1000/code_8008011c.h"



              /* size 0x0 */


s32 value80125850Get(void) {
    return D_80125850;
}

#include "game/data_records.h"
#include "game/scene_calls.h"
#include "game/scene_resources.h"
#include "game/unit_actions.h"
#include "shared/bt_navigation_mesh.h"
/**
 * Load a level into the scratch memory: its mesh for driving, the list of models it needs, and the scene itself.
 * @param level the level
 * @param entries what each of the four players selected
 */
void levelSetupForMode(s32 level, s32 *entries) {
    NavigationMesh *mesh;
    SelectionEntry *entry;
    u8 *work;
    s32 used;
    s32 i;

    D_80125850 = level;
    switch (gameModeGet()) {
    case 3:
    case 4:
        D_auto_8012585C = 2.2f;
        break;
    case 2:
        D_auto_8012585C = 1.12f;
        break;
    case 1:
        if (value80137900Get() && gameModeIsActive()) {
            D_auto_8012585C = 1.12f;
        } else {
            D_auto_8012585C = 2.29f;
        }
        break;
    }
    mesh = (NavigationMesh *)scratchPoolAlloc(40000);
    if (mesh == NULL) {
        return;
    }
    meshLoadForLevel(40000, mesh, level);
    for (i = 0; i < 182; i++) {
        D_auto_802D5A30[i] = -1;
    }
    D_auto_802D5A30[0] = -1;
    D_auto_802D5A30[1] = 0;
    D_auto_802D5A30[2] = 0;
    D_auto_802D5A30[3] = 0;
    D_auto_802D5A30[4] = -1;
    D_auto_802D5A30[5] = -1;
    D_auto_802D5A30[6] = -1;
    D_auto_802D5A30[7] = -1;
    D_auto_802D5A30[9] = 0;
    D_auto_802D5A30[10] = 0;
    D_auto_802D5A30[8] = -1;
    D_auto_802D5A30[11] = 0;
    D_auto_802D5A30[12] = 0;
    D_auto_802D5A30[13] = 0;
    D_auto_802D5A30[14] = 0;
    D_auto_802D5A30[15] = 0;
    D_auto_802D5A30[16] = 0;
    D_auto_802D5A30[17] = 0;
    D_auto_802D5A30[18] = 0;
    D_auto_802D5A30[19] = 0;
    D_auto_802D5A30[20] = 0;
    D_auto_802D5A30[21] = 0;
    D_auto_802D5A30[22] = 0;
    D_auto_802D5A30[23] = 0;
    D_auto_802D5A30[25] = 0;
    D_auto_802D5A30[26] = 0;
    D_auto_802D5A30[27] = 0;
    D_auto_802D5A30[28] = 0;
    D_auto_802D5A30[29] = 0;
    D_auto_802D5A30[30] = 0;
    D_auto_802D5A30[31] = 0;
    D_auto_802D5A30[32] = 0;
    D_auto_802D5A30[33] = 0;
    D_auto_802D5A30[34] = 0;
    D_auto_802D5A30[35] = 0;
    D_auto_802D5A30[36] = 0;
    D_auto_802D5A30[37] = 0;
    D_auto_802D5A30[38] = 0;
    D_auto_802D5A30[39] = 0;
    D_auto_802D5A30[40] = 0;
    D_auto_802D5A30[41] = 0;
    D_auto_802D5A30[42] = 0;
    D_auto_802D5A30[43] = 0;
    D_auto_802D5A30[44] = 0;
    D_auto_802D5A30[45] = 0;
    D_auto_802D5A30[46] = 0;
    D_auto_802D5A30[47] = 0;
    D_auto_802D5A30[92] = 0;
    D_auto_802D5A30[93] = 0;
    D_auto_802D5A30[94] = 0;
    D_auto_802D5A30[95] = 0;
    D_auto_802D5A30[62] = 0;
    D_auto_802D5A30[63] = 0;
    D_auto_802D5A30[64] = 0;
    D_auto_802D5A30[66] = 0;
    D_auto_802D5A30[68] = 0;
    D_auto_802D5A30[23] = 0;
    D_auto_802D5A30[65] = 0;
    D_auto_802D5A30[67] = 0;
    D_auto_802D5A30[72] = 0;
    D_auto_802D5A30[69] = 0;
    D_auto_802D5A30[70] = 0;
    D_auto_802D5A30[71] = 0;
    D_auto_802D5A30[73] = 0;
    D_auto_802D5A30[79] = 0;
    D_auto_802D5A30[80] = 0;
    D_auto_802D5A30[76] = 0;
    D_auto_802D5A30[77] = 0;
    D_auto_802D5A30[78] = 0;
    D_auto_802D5A30[82] = 0;
    D_auto_802D5A30[83] = 0;
    D_auto_802D5A30[84] = 0;
    D_auto_802D5A30[85] = 0;
    D_auto_802D5A30[86] = 0;
    D_auto_802D5A30[87] = 0;
    D_auto_802D5A30[88] = 0;
    D_auto_802D5A30[89] = 0;
    D_auto_802D5A30[90] = 0;
    D_auto_802D5A30[97] = 0;
    D_auto_802D5A30[98] = 0;
    if (D_auto_80135775 || D_auto_80135776) {
        D_auto_802D5A30[24] = 0;
    }
    if (level == 16) {
        D_auto_802D5A30[179] = 0;
    }
    if (value80137900Get()) {
        D_auto_802D5A30[180] = 0;
        D_auto_802D5A30[181] = 0;
        for (i = 0; i < 2; i++) {
            entry = tableEntry72Get((s32)tableEntryOrNull8033B610(i));
            if (entry->extraModel != 0xFF) {
                D_auto_802D5A30[129 + entry->extraModel] = 0;
                D_auto_802D5A30[119 + entry->extraModel] = 0;
                D_auto_802D5A30[99 + entry->extraModel] = 0;
                D_auto_802D5A30[109 + entry->extraModel] = 0;
                D_auto_802D5A30[169 + entry->extraModel] = 0;
                D_auto_802D5A30[139 + entry->extraModel] = 0;
                D_auto_802D5A30[149 + entry->extraModel] = 0;
            }
        }
    } else {
        for (i = 0; i < 4; i++) {
            entry = tableEntry72Get(entries[i]);
            if (entry->extraModel != 0xFF) {
                D_auto_802D5A30[129 + entry->extraModel] = 0;
                D_auto_802D5A30[119 + entry->extraModel] = 0;
                D_auto_802D5A30[99 + entry->extraModel] = 0;
                D_auto_802D5A30[109 + entry->extraModel] = 0;
                D_auto_802D5A30[169 + entry->extraModel] = 0;
                D_auto_802D5A30[139 + entry->extraModel] = 0;
                D_auto_802D5A30[149 + entry->extraModel] = 0;
            }
        }
    }
    D_801C9170 = (Scene *)D_801C918C;
    work = bufferD801B6C20Get();
    used = levelLoadAndInit(level, D_801C918C, D_801C9188, D_803DA800, 0x25800, work, returnConst12320(), (s32)entries);
    if (used < 0) {
        return;
    }
    noopStub8010BC08();
    if (D_80125854) {
        noopStub80085460();
    } else {
        noopStub80085468();
    }
    D_801C918C += used;
    D_801C9188 -= used;
    D_801C9178 = viewDistance = viewDistanceLimit();
    D_801C9174 = viewDistance * viewDistance;
    if (D_auto_80135775) {
        effectSpawnKind01(0.0f, 0.0f, 0);
    }
    effectWalkLists();
}
#include "game/sys_80076000.h"
#include <PR/abi.h>
#include "shared/bt_span_1000_code_8008011c.h"
#include "shared/bt_span_1000_code_80091a60.h"
#include "span_1000/code_8008011c.h"



                 /* size 0x0 */


Scene *sceneGet(void) {
    return D_801C9170;
}

inline s32 polygonPointDistanceClass(struct PolygonPoint *a, struct PolygonPoint *b, s32 mode)
{
    f32 dy;
    f32 dx;
    switch (mode) {
    case 2:
        dy = a->x - b->x;
        dx = a->y - b->y;
        if (90000.0f < dy * dy + dx * dx) {
            return 1;
        }
        return 0;
    case 3:
        dy = a->x - b->x;
        dx = a->y - b->y;
        if (2890000.0f < dy * dy + dx * dx) {
            return 2;
        }
        if (1000000.0f < dy * dy + dx * dx) {
            return 1;
        }
        return 0;
    default:
        return 0;
    }
}

/**
 * Move the view cone of each player to its camera, or switch culling off when the camera looks straight down.
 * @param scene the scene |
 */
void sceneUpdateViewCones(Scene *scene) {
    s32 count = gameModeGet();
    s32 i;
    AttachedCamera *camera;
    f32 dx, dy, dz, distance;

    for (i = 0; i < count; i++) {
        camera = playerGetCamera(playerGetRecord(i));
        scene->views[i].x = camera->eye.x;
        scene->views[i].z = camera->eye.z;
        dx = camera->at.x - camera->eye.x;
        dz = camera->at.z - camera->eye.z;
        dy = camera->at.y - camera->eye.y;
        distance = sqrtf(dx * dx + dz * dz);
        if (dy < 0.0f ? distance < -dy : distance < dy) {
            scene->views[i].disableCulling = 1;
        } else {
            viewConeSet((ViewCone *)&scene->views[i], camera->eye.x, camera->eye.z, dz / distance, dx / distance,
                        count != 3 || i != 0 ? D_auto_8012585C : 1.12f, i);
        }
        scene->views[i].mode = camera->eye.y > 90.0f;
    }
}

#include "game/sys_80076000.h"
inline s32 sceneModelPartFrameIndex(SceneModelPart *owner, s32 index) {
    if (index >= 0) {
        return (owner->animation & 0x7FF) + index;
    }
    if (index == -1) {
        return (owner->animation & 0x7FF) + D_801B4AA0 % (owner->animation >> 11);
    }
    return (owner->animation & 0x7FF) + (D_801B4AA0 >> 1) % (owner->animation >> 11);
}

/**
 * Tell whether a model part is animated.
 * @param part the part
 * @return where its frames start and how many they are, 0 when it stands still
 */
static inline u16 sceneModelPartAnimation(SceneModelPart *part) {
    return part->animation;
}

/* The display list that sets up the picture of a model part, and the one that draws the part. */
#define SCENE_FRAME(scene, index) (&((Gfx *)(scene)->frames)[index])
#define SCENE_PART(scene, index) (&((Gfx *)(scene)->parts)[index])

/* Where a thing is drawn: from its matrix, or from a matrix that is already packed. */
#define DRAW_POINT(point, matrix, fixed) \
    if (matrix != NULL) { \
        point.x = matrix->matrix[3][0]; \
        point.y = matrix->matrix[3][2]; \
    } else { \
        point.x = fixed[1][2] / 65536.0f; \
        point.y = fixed[1][3] / 65536.0f; \
    }

/**
 * Queue the parts of a model for one view. How far the model is from the view decides its detail.
 * @param scene the scene
 * @param model the model, or -1
 * @param matrix its matrix, or NULL
 * @param fixed its packed matrix when matrix is NULL
 * @param layer the draw layer
 * @param frame the frame of an animated part, -1 or -2 for the running ones
 * @param player which view
 */
void sceneAddModelPartDrawItem(Scene *scene, s32 model, ViewMatrix *matrix, s32 (*fixed)[4], s32 layer, s32 frame, s32 player) {
    struct PolygonPoint point;
    SceneModelRef *ref;
    SceneModelRange *group;
    SceneModelPart *part;
    s32 i;

    if (model == -1) {
        return;
    }
    ref = &scene->modelRefs[model];
    DRAW_POINT(point, matrix, fixed);
    group = &scene->modelGroups[ref->first + polygonPointDistanceClass((struct PolygonPoint *)&scene->views[player].z, &point, ref->count)];
    for (i = 0; i < group->count; i++) {
        part = &scene->modelParts[group->first + i];
        if (sceneModelPartAnimation(part) == 0) {
            drawGroupAddItem(SCENE_FRAME(scene, part->frame), SCENE_PART(scene, part->part), matrix, fixed, NULL, player, layer);
        } else {
            drawGroupAddItem(SCENE_FRAME(scene, part->frame), SCENE_PART(scene, part->part), matrix, fixed,
                             SCENE_FRAME(scene, part->frame + sceneModelPartFrameIndex(part, frame)), player, layer);
        }
    }
}

/**
 * Queue the parts of a model for one view, with the last part in a layer of its own.
 * @param scene the scene
 * @param model the model, or -1
 * @param matrix its matrix, or NULL
 * @param fixed its packed matrix when matrix is NULL
 * @param layer the draw layer
 * @param lastLayer the draw layer of the last part
 * @param frame the frame of an animated part, -1 or -2 for the running ones
 * @param player which view
 */
void sceneAddBillboardPartDrawItem(Scene *scene, s32 model, ViewMatrix *matrix, s32 (*fixed)[4], s32 layer, s32 lastLayer, s32 frame, s32 player) {
    struct PolygonPoint point;
    SceneModelRef *ref;
    SceneModelRange *group;
    SceneModelPart *part;
    s32 i;

    if (model == -1) {
        return;
    }
    ref = &scene->modelRefs[model];
    DRAW_POINT(point, matrix, fixed);
    group = &scene->modelGroups[ref->first + polygonPointDistanceClass((struct PolygonPoint *)&scene->views[player].z, &point, ref->count)];
    for (i = 0; i < group->count; i++) {
        part = &scene->modelParts[group->first + i];
        if (sceneModelPartAnimation(part) == 0) {
            drawGroupAddItem(SCENE_FRAME(scene, part->frame), SCENE_PART(scene, part->part), matrix, fixed, NULL, player,
                             i != group->count - 1 ? layer : lastLayer);
        } else {
            drawGroupAddItem(SCENE_FRAME(scene, part->frame), SCENE_PART(scene, part->part), matrix, fixed,
                             SCENE_FRAME(scene, part->frame + sceneModelPartFrameIndex(part, frame)), player,
                             i != group->count - 1 ? layer : lastLayer);
        }
    }
}

/**
 * Queue the parts of a model for each view a mask names.
 * @param scene the scene
 * @param model the model
 * @param matrix its matrix
 * @param layer the draw layer
 * @param frame the frame of an animated part, -1 or -2 for the running ones
 * @param mask one bit for each view
 * @param players how many views there are
 */
static inline void sceneAddModelMasked(Scene *scene, s32 model, ViewMatrix *matrix, s32 layer, s32 frame, u8 mask, s32 players) {
    s32 player;

    for (player = 0; player < players; player++) {
        if ((mask >> player) & 1) {
            sceneAddModelPartDrawItem(scene, model, matrix, NULL, layer, frame, player);
        }
    }
}

/**
 * Queue the parts of a model for each view a mask names, after a list of commands that sets its colors.
 * @param scene the scene
 * @param model the model, or -1
 * @param matrix its matrix
 * @param layer the draw layer
 * @param frame the frame of an animated part, -1 or -2 for the running ones
 * @param mask one bit for each view
 * @param source the commands in front of each part, or NULL for the plain model
 * @param count how many commands there are
 * @param override the picture of all parts, or NULL for the picture of each part
 */
void sceneQueueModelPartsMasked(Scene *scene, s32 model, ViewMatrix *matrix, s32 layer, s32 frame, u8 mask, Gfx *source, s32 count, Gfx *override) {
    s32 players = gameModeGet();
    SceneModelRef *ref;
    SceneModelRange *group;
    SceneModelPart *part;
    Gfx *list;
    s32 i, player;

    if (model == -1) {
        return;
    }
    if (mask == 0) {
        return;
    }
    if (source == NULL) {
        sceneAddModelMasked(scene, model, matrix, layer, frame, mask, players);
        return;
    }
    ref = &scene->modelRefs[model];
    group = &scene->modelGroups[ref->first];
    for (i = 0; i < group->count; i++) {
        part = &scene->modelParts[group->first + i];
        if (count != 0) {
            list = gfxCopyListWithBranch(source, count, SCENE_PART(scene, part->part));
        } else {
            list = SCENE_PART(scene, part->part);
        }
        for (player = 0; player < players; player++) {
            if ((mask >> player) & 1) {
                if (override != NULL) {
                    drawGroupAddItem(override, list, matrix, NULL, NULL, player, layer);
                } else if (sceneModelPartAnimation(part) == 0) {
                    drawGroupAddItem(SCENE_FRAME(scene, part->frame), list, matrix, NULL, NULL, player, layer);
                } else {
                    drawGroupAddItem(SCENE_FRAME(scene, part->frame), list, matrix, NULL,
                                     SCENE_FRAME(scene, part->frame + sceneModelPartFrameIndex(part, frame)), player, layer);
                }
            }
        }
    }
}

/**
 * Queue the parts of a model for the views of a mask, with commands of the caller in front of each part when there
 * are any.
 * @param scene the scene
 * @param model the model, or -1
 * @param matrix its matrix, or NULL
 * @param fixed its packed matrix when matrix is NULL
 * @param layer the draw layer
 * @param frame the frame of an animated part, -1 or -2 for the running ones
 * @param source the commands of the caller
 * @param count how many
 * @param mask one bit for each view
 */
void sceneQueueModelPartsForViews(Scene *scene, s32 model, ViewMatrix *matrix, s32 (*fixed)[4], s32 layer, s32 frame, Gfx *source, s32 count, s32 mask) {
    struct PolygonPoint point;
    SceneModelRef *ref;
    SceneModelRange *group;
    SceneModelPart *part;
    Gfx *list;
    s32 i, player;

    if (model == -1) {
        return;
    }
    ref = &scene->modelRefs[model];
    DRAW_POINT(point, matrix, fixed);
    group = &scene->modelGroups[ref->first];
    if (count > 0) {
        for (i = 0; i < group->count; i++) {
            part = &scene->modelParts[group->first + i];
            list = gfxCopyListWithBranch(source, count, SCENE_PART(scene, part->part));
            for (player = 0; player < 4; player++) {
                if ((mask >> player) & 1) {
                    part = &scene->modelParts[group->first + i];
                    if (sceneModelPartAnimation(part) == 0) {
                        drawGroupAddItem(SCENE_FRAME(scene, part->frame), list, matrix, fixed, NULL, player, layer);
                    } else {
                        drawGroupAddItem(SCENE_FRAME(scene, part->frame), list, matrix, fixed,
                                         SCENE_FRAME(scene, part->frame + sceneModelPartFrameIndex(part, frame)), player, layer);
                    }
                }
            }
        }
    } else {
        for (player = 0; player < 4; player++) {
            if ((mask >> player) & 1) {
                for (i = 0; i < 1; i++) {
                    part = &scene->modelParts[group->first + i];
                    if (sceneModelPartAnimation(part) == 0) {
                        drawGroupAddItem(SCENE_FRAME(scene, part->frame), SCENE_PART(scene, part->part), matrix, fixed, NULL, player, layer);
                    } else {
                        drawGroupAddItem(SCENE_FRAME(scene, part->frame), SCENE_PART(scene, part->part), matrix, fixed,
                                         SCENE_FRAME(scene, part->frame + sceneModelPartFrameIndex(part, frame)), player, layer);
                    }
                }
            }
        }
    }
}

/**
 * Queue the parts of a flat model for the views of a mask, turned to each view.
 * @param scene the scene
 * @param model the model, or -1
 * @param position where it stands
 * @param scaleX the width scale
 * @param scaleY the height scale
 * @param angle the angle around the line of sight
 * @param source the commands of the caller
 * @param count how many
 * @param layer the draw layer
 * @param mask one bit for each view
 */
void sceneQueueBillboardParts(Scene *scene, s32 model, Vec3f *position, f32 scaleX, f32 scaleY, u16 angle, Gfx *source, s32 count, s32 layer, u8 mask) {
    struct PolygonPoint point;
    SceneModelRef *ref;
    SceneModelRange *group;
    SceneModelPart *part;
    Gfx *list;
    s32 i, player;

    if (model == -1) {
        return;
    }
    ref = &scene->modelRefs[model];
    point.x = position->x;
    point.y = position->z;
    group = &scene->modelGroups[ref->first];
    if (count > 0) {
        for (i = 0; i < group->count; i++) {
            part = &scene->modelParts[group->first + i];
            list = gfxCopyListWithBranch(source, count, SCENE_PART(scene, part->part));
            for (player = 0; player < 4; player++) {
                if ((mask >> player) & 1) {
                    part = &scene->modelParts[group->first + i];
                    billboardGroupAddItem((u32)SCENE_FRAME(scene, part->frame), (s32)list, position, scaleX, scaleY, angle, player, layer);
                }
            }
        }
    } else {
        for (player = 0; player < 4; player++) {
            if ((mask >> player) & 1) {
                for (i = 0; i < group->count; i++) {
                    part = &scene->modelParts[group->first + i];
                    billboardGroupAddItem((u32)SCENE_FRAME(scene, part->frame), (s32)SCENE_PART(scene, part->part), position, scaleX,
                                          scaleY, angle, player, layer);
                }
            }
        }
    }
}

s32 pointInsideRadius(s32 base, s32 index, f32 x, f32 z) {
    f32 dz;
    f32 dx;
    s32 inside;
    SceneCamera *point;
    s32 offset = index * 0x2C + 0x584;

    point = (SceneCamera *)(base + offset);
    dx = point->x - x;
    dz = point->z - z;
    inside = 1;
    if (!(((dx * dx) + (dz * dz)) < (f32) D_801C9174)) {
        inside = 0;
    }
    return inside;
}
