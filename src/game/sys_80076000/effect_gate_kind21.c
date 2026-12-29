#include "ultra64.h"
#include "game/sys_80076000.h"
#include "game/mapped_calls.h"
#include "game/mapped_data.h"
#include "shared/bt_span_1000_code_8008011c.h"
#include "span_1000/code_8008f4ec.h"
#include "include_asm.h"

#include "shared/bt_span_1000_code_8008011c.h"
#include "shared/bt_span_1000_code_8008b1f0.h"
inline void effectSwapObjectModel(EffectKind21 *effect)
{
    SceneObject *object = &sceneGet()->objects[effect->slot];
    if (object->alternateModel != -1) {
        u16 model = effect->secondaryModel;
        object->kind = 28;
        object->model = model;
    }
}

#include "shared/bt_span_1000_code_8008011c.h"
#include "shared/bt_span_1000_code_8008b1f0.h"
inline void effectClearObjectFlags(EffectKind21 *effect)
{
    SceneObject *object;
    u8 flags;
    object = &sceneGet()->objects[effect->slot];
    flags = object->flags;
    if ((flags & 15) == 15) {
        object->flags = flags & 240;
    }
}

#include "shared/bt_externs.h"


void effectDrawGateKind21(EffectKind21 *effect) {
    ViewMatrix matrix = D_auto_80074C30;
    Scene *scene;
    SceneObject *object;
    s32 slot;
    s32 flags;

    if (effect->flags & 4) {
        matrix.fixed = NULL;
        targetSetRotationBasis(matrix.matrix, *(s32 *)&effect->x, 0, *(s32 *)&effect->z, effect->angle);
        matrixScaleRows(matrix.matrix, D_auto_80074C78,
                      (17 - effect->count) / D_80074C74, D_auto_80074C78);
        scene = sceneGet();
        slot = effect->slot;
        object = &scene->objects[slot];
        flags = object->flags & 15;
        sceneDrawModelIfVisible((s32)scene, effect->model, (s32)matrix.matrix, 3,
                      flags, &effect->z);
    }
}

#ifdef NON_MATCHING
/** Take the object of a finished gate out of the visible models. */
static inline void gateFinishObject(EffectKind21 *effect) {
    Scene *scene = sceneGet();
    SceneObject *object;

    scene->objects[effect->slot].flags |= 0xF0;
    object = &scene->objects[effect->slot];
    if ((object->flags & 0xF) == 0xF) {
        object->flags &= 0xF0;
    }
}

void effectKind21Update(void *arg0, s32 *arg1) {
    EffectKind21 *effect = arg0;
    Vec3f position;
    Vec3f point;
    SceneObject *object;

    if (effect->flags & 2) {
        object = &sceneGet()->objects[effect->slot];
        position.x = object->x;
        position.y = 0;
        position.z = object->z;
        if (effect->flags & 8) {
            effectSpawnModelDebris(effect->brokenModel, &position, 0, effect->angle, 0, (u16)effect->heading, object->flags & 0xF);
        } else {
            effectSpawnModelDebrisAt(effect->brokenModel, &position, 0, effect->angle, 0, object->flags & 0xF, 0);
        }
        object->flags &= 0xF;
        spatialRecordRemove(effect->record);
        *arg1 = 2;
        return;
    }
    if (effect->count == 0) {
        soundSetVolumeByNearestPlayer(2, effect->x, effect->z);
        point.x = effect->x;
        point.y = 0;
        point.z = effect->z;
        effectSpawnKind26(&point, 7);
    }
    if (++effect->count >= 15) {
        effectSwapObjectModel(effect);
        gateFinishObject(effect);
        modeFlagsClear(effect->record, 4);
        effect->flags &= 0xFB;
        *arg1 = 1;
    }
}
#else
INCLUDE_ASM("span_1000", effectKind21Update);
#endif
#include <ultra64.h>
#include "game/sys_80076000.h"
#include "span_1000/code_8008f4ec.h"
#include "shared/bt_records.h"
#include "shared/bt_externs.h"

s32 effectSpawnKind21Gate(f32 x, f32 y, s32 slot, u16 id, s32 minX, s32 maxX, s32 minY, s32 maxY) {
    EffectKind21 *effect;
    Scene *session;

    effect = effectAllocate(0, 0x21, 0x38);
    if (effect == 0) {
        return -1;
    }
    session = sceneGet();
    effect->slot = slot;
    effect->model = session->objects[slot].model;
    effect->secondaryModel = session->objects[slot].model + 1;
    effect->brokenModel = session->objects[slot].model + 2;
    effect->x = x;
    effect->z = y;
    effect->count = 0;
    effect->angle = id;
    effect->flags = 0;
    effect->hits = 10;
    effect->record = spatialRecordInsert(effect, (s32)x, (s32)y, minX, maxX, minY, maxY, 0x56, id);
    return 0;
}
