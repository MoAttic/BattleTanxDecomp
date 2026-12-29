#include "include_asm.h"

INCLUDE_RODATA("span_1000", D_80071C48);

#include <ultra64.h>
#include "game/mapped_data.h"
#include "game/sys_80076000.h"
#include "span_1000/code_8008f4ec.h"

void effectUpdateFallingDebris(void *object, s32 *status) {
    EffectKind08 *effect = object;
    f32 height;

    effect->velocity.y = (f32) (effect->velocity.y - (effect->scale * D_80071BE0));
    effect->position.x = (f32) (effect->position.x + effect->velocity.x);
    effect->position.z = (f32) (effect->position.z + effect->velocity.z);
    effect->position.y = (f32) (effect->position.y + effect->velocity.y);
    if ((effect->flags & 1) && ((f64) effect->velocity.y < D_80071BE8)) {
        effectSpawnKind26((Vec3f *)&effect->position.x, 5);
        goto finish;
    }
    height = effect->position.y - 1.0f;
    effect->position.y = height;
    if (height > 0.0f) {
        effect->angleZ += (u32)(effect->scale * 1280.0f);
        effect->angleX += (u32)(effect->scale * 2048.0f);
        return;
    }
finish:
    *status = 2;
}

#include "shared/bt_span_1000_code_8008011c.h"
#include "shared/bt_externs.h"
#include "game/mapped_calls.h"

void effectDrawScaledModel(void *arg0) {
    f32 point[2];
    Unknown8008FC9C matrix;
    f32 scale;
    s32 scene;

    matrix = D_80071C04;
    scene = (s32)sceneGet();
    matrixFromEulerAngles16((f32 (*)[4])matrix.value00, (*(u16 *)((u8 *)(arg0) + 0x28)), (*(u16 *)((u8 *)(arg0) + 0x26)), (*(u16 *)((u8 *)(arg0) + 0x24)));
    vec3CopyToUnk30(matrix.value00, arg0 + 0xC);
    scale = (*(f32 *)((u8 *)(arg0) + 0x3C));
    if ((f64) scale != D_80071C48) {
        matrixScaleRows((f32 (*)[4])matrix.value00, scale, scale, scale);
    }
    point[1] = (*(f32 *)((u8 *)(arg0) + 0xC));
    point[0] = (*(f32 *)((u8 *)(arg0) + 0x14));
    sceneDrawModelIfVisible(scene, D_auto_802D5A30[(*(s32 *)((u8 *)(arg0) + 0x30))], (s32)&matrix, 3, (*(s32 *)((u8 *)(arg0) + 0x38)), point);
}


s32 effectSpawnKind08(void *arg0, void *arg1, s16 arg2, u16 arg3, u16 arg4, f32 arg5, s32 arg6, u8 arg7, f32 arg8, s32 arg9) {
    EffectKind08 *temp_v0;

    temp_v0 = effectAllocate(1U, 8, 0x40);
    if (temp_v0 == NULL) {
        return -1;
    }
    *(Vec3f *)&temp_v0->position.x = *(Vec3f *)arg0;
    *(Vec3f *)&temp_v0->velocity.x = *(Vec3f *)arg1;
    temp_v0->scale = arg5;
    temp_v0->angleX = arg2;
    temp_v0->angleY = arg3;
    temp_v0->angleZ = arg4;
    temp_v0->modelIndex = arg6;
    temp_v0->flags = arg7;
    temp_v0->frame = arg9;
    temp_v0->modelScale = arg8;
    temp_v0->velocity.x = (f32) (temp_v0->velocity.x * arg5);
    temp_v0->velocity.y = (f32) (temp_v0->velocity.y * arg5);
    temp_v0->velocity.z = (f32) (temp_v0->velocity.z * arg5);
    return 0;
}
