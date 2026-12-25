#include "include_asm.h"

INCLUDE_RODATA("span_1000", D_80071C48);

#include <ultra64.h>
#include "game/mapped_data.h"
#include "game/sys_80076000.h"
#include "span_1000/code_8008f4ec.h"

typedef struct MovingEffect {
    u8 reserved00[0xC];
    f32 x;
    f32 y;
    f32 z;
    f32 velocityX;
    f32 velocityY;
    f32 velocityZ;
    u16 angleX;
    u8 reserved26[0x2];
    u16 angleZ;
    u8 reserved2A[0x2];
    f32 scale;
    u8 reserved30[0x4];
    u8 flags;
} MovingEffect;

void effectUpdateFallingDebris(void *object, s32 *status) {
    MovingEffect *effect = object;
    f32 height;

    effect->velocityY = (f32) (effect->velocityY - (effect->scale * D_80071BE0));
    effect->x = (f32) (effect->x + effect->velocityX);
    effect->z = (f32) (effect->z + effect->velocityZ);
    effect->y = (f32) (effect->y + effect->velocityY);
    if ((effect->flags & 1) && ((f64) effect->velocityY < D_80071BE8)) {
        effectSpawnKind26((Unknown800ED8C0 *)&effect->x, 5);
        goto finish;
    }
    height = effect->y - 1.0f;
    effect->y = height;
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


typedef struct Record8008EF1CA {
    u8 reserved00[0xC];
    s32 value0C;
    s32 value10;
    s32 value14;
    f32 value18;
    f32 value1C;
    f32 value20;
    s16 value24;
    s16 value26;
    u16 value28;
    u8 reserved2A[0x2];
    f32 value2C;
    s32 value30;
    u8 value34;
    u8 reserved35[0x3];
    s32 value38;
    f32 value3C;
} Record8008EF1CA;

typedef struct Record8008EF1CB {
    s32 value00;
    s32 value04;
    s32 value08;
} Record8008EF1CB;

s32 effectSpawnKind08(void *arg0, void *arg1, s16 arg2, u16 arg3, u16 arg4, f32 arg5, s32 arg6, u8 arg7, f32 arg8, s32 arg9) {
    Record8008EF1CA *temp_v0;

    temp_v0 = effectAllocate(1U, 8, 0x40);
    if (temp_v0 == NULL) {
        return -1;
    }
    *(Record8008EF1CB *)&temp_v0->value0C = *(Record8008EF1CB *)arg0;
    *(Record8008EF1CB *)&temp_v0->value18 = *(Record8008EF1CB *)arg1;
    temp_v0->value2C = arg5;
    temp_v0->value24 = arg2;
    temp_v0->value26 = arg3;
    temp_v0->value28 = arg4;
    temp_v0->value30 = arg6;
    temp_v0->value34 = arg7;
    temp_v0->value38 = arg9;
    temp_v0->value3C = arg8;
    temp_v0->value18 = (f32) (temp_v0->value18 * arg5);
    temp_v0->value1C = (f32) (temp_v0->value1C * arg5);
    temp_v0->value20 = (f32) (temp_v0->value20 * arg5);
    return 0;
}
