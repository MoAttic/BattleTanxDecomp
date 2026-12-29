#include "ultra64.h"
#include "game/sys_80076000.h"
#include "game/mapped_calls.h"
#include "game/mapped_data.h"
#include "span_1000/code_800e9538.h"
#include "shared/bt_span_1000_code_8008011c.h"
#include "span_1000/code_8008f4ec.h"
#include "include_asm.h"

#include "shared/bt_span_1000_code_8008011c.h"
#include "shared/bt_span_1000_code_8008b1f0.h"
void effectSwapObjectModel(EffectKind21 *effect)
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
void effectClearObjectFlags(EffectKind21 *effect)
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
    Unknown8008FC9C matrix = D_auto_80074C30;
    Scene *scene;
    SceneObject *object;
    s32 slot;
    s32 flags;

    if (effect->flags & 4) {
        matrix.value00[16] = 0;
        targetSetRotationBasis(matrix.value00, *(s32 *)&effect->x, 0, *(s32 *)&effect->z, effect->angle);
        matrixScaleRows((f32 (*)[4])matrix.value00, D_auto_80074C78,
                      (17 - effect->count) / D_80074C74, D_auto_80074C78);
        scene = sceneGet();
        slot = effect->slot;
        object = &scene->objects[slot];
        flags = object->flags & 15;
        sceneDrawModelIfVisible((s32)scene, effect->model, (s32)matrix.value00, 3,
                      flags, &effect->z);
    }
}

#ifdef NON_MATCHING
void effectKind21Update(void *arg0, s32 *arg1) {
    struct {
        f32 sp20;
        s32 sp24;
        f32 sp28;
        u8 reserved2C[0x4];
        f32 sp30;
        s32 sp34;
        f32 sp38;
    } local;
    f32 temp_f0;
    s16 temp_v0;
    s32 var_v0;
    u8 *temp_a1;
    u8 *temp_v0_3;
    u8 temp_a0_2;
    void *temp_a0;
    void *temp_s1;
    void *temp_v0_2;

    if ((*(u8 *)((u8 *)(arg0) + 0xC)) & 2) {
        temp_s1 = (*(s32 *)((u8 *)(sceneGet()) + 0x568)) + ((*(s32 *)((u8 *)(arg0) + 0x20)) * 0x58);
        temp_f0 = (*(f32 *)((u8 *)(temp_s1) + 0x4C));
        local.sp24 = 0;
        local.sp20 = temp_f0;
        local.sp28 = (*(f32 *)((u8 *)(temp_s1) + 0x48));
        if ((*(u8 *)((u8 *)(arg0) + 0xC)) & 8) {
            effectSpawnModelDebris((*(s16 *)((u8 *)(arg0) + 0x2E)), &local.sp20, 0, (*(u16 *)((u8 *)(arg0) + 0x18)), 0, (s32) (*(u16 *)((u8 *)(arg0) + 0x34)), (*(u8 *)((u8 *)(temp_s1) + 0)) & 0xF);
        } else {
            effectSpawnModelDebrisAt((s32) (*(s16 *)((u8 *)(arg0) + 0x2E)), &local.sp20, 0, (s32) (*(u16 *)((u8 *)(arg0) + 0x18)), 0, (*(u8 *)((u8 *)(temp_s1) + 0)) & 0xF, 0);
        }
        (*(u8 *)((u8 *)(temp_s1) + 0)) = (u8) ((*(u8 *)((u8 *)(temp_s1) + 0)) & 0xF);
        spatialRecordRemove((*(s32 *)((u8 *)(arg0) + 0x1C)));
        var_v0 = 2;
        goto block_13;
    }
    if ((*(s16 *)((u8 *)(arg0) + 0x32)) == 0) {
        soundSetVolumeByNearestPlayer(2, (*(f32 *)((u8 *)(arg0) + 0x14)), (*(f32 *)((u8 *)(arg0) + 0x10)));
        local.sp34 = 0;
        local.sp30 = (*(f32 *)((u8 *)(arg0) + 0x14));
        local.sp38 = (*(f32 *)((u8 *)(arg0) + 0x10));
        effectSpawnKind26((Vec3f *) &local.sp30, 7);
    }
    temp_v0 = (u16) (*(s16 *)((u8 *)(arg0) + 0x32)) + 1;
    (*(s16 *)((u8 *)(arg0) + 0x32)) = temp_v0;
    if (temp_v0 >= 0xF) {
        temp_a0 = (*(s32 *)((u8 *)(sceneGet()) + 0x568)) + ((*(s32 *)((u8 *)(arg0) + 0x20)) * 0x58);
        if ((*(s16 *)((u8 *)(temp_a0) + 0x52)) != -1) {
            (*(s32 *)((u8 *)(temp_a0) + 4)) = 0x1C;
            (*(u16 *)((u8 *)(temp_a0) + 0x54)) = (u16) (*(u16 *)((u8 *)(arg0) + 0x30));
        }
        temp_v0_2 = sceneGet();
        temp_v0_3 = ((*(s32 *)((u8 *)(arg0) + 0x20)) * 0x58) + (*(s32 *)((u8 *)(temp_v0_2) + 0x568));
        *temp_v0_3 |= 0xF0;
        temp_a1 = ((*(s32 *)((u8 *)(arg0) + 0x20)) * 0x58) + (*(s32 *)((u8 *)(temp_v0_2) + 0x568));
        temp_a0_2 = *temp_a1;
        if ((temp_a0_2 & 0xF) == 0xF) {
            *temp_a1 = temp_a0_2 & 0xF0;
        }
        modeFlagsClear((*(s32 *)((u8 *)(arg0) + 0x1C)), 4);
        (*(u8 *)((u8 *)(arg0) + 0xC)) = (u8) ((*(u8 *)((u8 *)(arg0) + 0xC)) & 0xFB);
        var_v0 = 1;
block_13:
        *arg1 = var_v0;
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
