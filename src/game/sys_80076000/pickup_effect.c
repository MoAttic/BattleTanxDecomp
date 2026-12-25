#include "game/object_calls.h"
#include "ultra64.h"
#include "game/sys_80076000.h"
#include "game/mapped_calls.h"
#include "game/mapped_data.h"
#include "span_1000/code_800e9538.h"
#include "span_1000/code_8008f4ec.h"
#include "shared/bt_span_1000_code_800f29f0.h"
#include "shared/bt_externs.h"
#include "include_asm.h"

#include "game/sys_80076000.h"
#include "shared/bt_span_1000_code_8008f248.h"
#include "shared/bt_span_1000_code_800f29f0.h"
#include <ultra64.h>
#include "span_1000/code_80077930.h"
#include "span_1000/code_8008f4ec.h"

void stringBuffer802D5BA0Clear(void) {
    bzero((s32) D_802D5BA0, 0x17);
    D_802D5BB7 = 0;
}

/* weightedRandomIndex -- picks an index at random, weighted by the byte table D_802D5BA0 whose total is D_802D5BB7. */

int weightedRandomIndex(void) {
    int r;
    int i = 0;
    r = randomNext() % D_802D5BB7;
    while (r >= D_802D5BA0[i]) {
        r -= D_802D5BA0[i++];
    }
    return i;
}

#include "shared/bt_span_1000_code_8008011c.h"
#include "shared/bt_externs.h"

void effectDrawTargetModel(void *object) {
    Unknown8008FC9C matrix = D_auto_80071E20;
    u8 *effect = object;
    u16 i;

    (*(u16 *)((u8 *)(effect) + 0x14)) = (u16) ((*(u16 *)((u8 *)(effect) + 0x14)) + 0x600);
    if ((*(s32 *)((u8 *)(effect) + 0x24)) == 0) {
        if ((*(u8 *)((u8 *)(effect) + 0x30)) == 0xFF) {
            if ((*(s32 *)((u8 *)(effect) + 0x2C)) == -1) {
                (*(u8 *)((u8 *)(effect) + 0x30)) = 0xFU;
            } else {
                (*(u8 *)((u8 *)(effect) + 0x30)) = 0U;
                for (i = 0; i < gameModeGet(); i++) {
                    if ((*(u8 *)((u8 *)(playerGetRecord(i)) + 0x1AE)) != (*(s32 *)((u8 *)(effect) + 0x2C))) {
                        (*(u8 *)((u8 *)(effect) + 0x30)) = (u8) ((*(u8 *)((u8 *)(effect) + 0x30)) | (1U << i));
                    }
                }
            }
        }
        targetSetRotationBasis(matrix.value00, (*(s32 *)((u8 *)(effect) + 0x10)), 0, (*(s32 *)((u8 *)(effect) + 0xC)), (s32) (*(u16 *)((u8 *)(effect) + 0x14)));
        sceneDrawModelIfVisibleMasked(sceneGet(), D_auto_802D5A30[D_auto_80125CE0[(*(s32 *)((u8 *)(effect) + 0x18))]], matrix.value00, 3, 0, effect + 0xC, (s32) (*(u8 *)((u8 *)(effect) + 0x30)));
    }
}

#include "shared/bt_span_1000_code_80091a60.h"
#include "game/sys_80076000.h"


void quadOffsetFromOrigin(struct PolygonPoint *origin, struct PolygonPoint *out) {
    Quad2f quad;
    s32 i;
    quad = D_80071E64;
    for (i = 0; i < 4; i++) {
        out[i].x = quad.points[i].x + origin->x;
        out[i].y = quad.points[i].y + origin->y;
    }
}

#ifdef NON_MATCHING
typedef struct PickupEffect {
    EffectHeader header;
    struct PolygonPoint position;
    s32 reserved14;
    s32 kind, motion;
    u8 state, reserved21[3];
    s32 value24, deadline, owner;
    u8 value30, reserved31[3];
} PickupEffect;

s32 pickupEffectSpawn(struct PolygonPoint *position, s32 kind, s32 duration, s32 owner) {
    PickupEffect *effect;
    struct PolygonPoint corners[4];

    if (kind == 5 ? D_80134E69 : (kind && !D_80134E65)) {
        return 0;
    }
    effect = effectAllocate(duration > 0, 3, sizeof(PickupEffect));
    if (!effect) {
        return -1;
    }
    if (kind != 1 && duration == 0) {
        D_802D5BA0[kind]++;
        D_802D5BB7++;
    }
    effect->kind = kind;
    effect->state = 0;
    effect->position = *position;
    quadOffsetFromOrigin(&effect->position, corners);
    effect->motion = spatialRecordInsert((s32)effect, (s32)position->x, (s32)position->y,
                                   -35, 35, -35, 35, 2, 0);
    effect->deadline = duration > 0 ? D_801B4AA8 + duration : 0;
    effect->value24 = 0;
    effect->owner = owner;
    effect->value30 = 0xFF;
    return 0;
}

void effectKind03Update(void *arg0, s32 *arg1) {
    struct {
        s32 sp28;
        u8 reserved2C[0x1C];
        f32 sp48;
        f32 sp4C;
        f32 sp50;
        f32 sp54;
        f32 sp58;
        f32 sp5C;
        f32 sp60;
        f32 sp64;
    } local;
    s32 *var_a0_2;
    f32 *var_v1;
    f32 temp_f2;
    s32 temp_v1;
    s32 temp_v1_2;
    s32 var_a1_2;
    s32 var_s0;
    u32 var_a0;
    u8 *var_a1;

    if (((*(u8 *)((u8 *)(arg0) + 0x20)) == 0) || ((gameStateModeIs3To6() == 0) && (D_80134E66 != 0))) {
        temp_v1 = (*(s32 *)((u8 *)(arg0) + 0x28));
        if (temp_v1 != 0) {
            if (((*(u8 *)((u8 *)(arg0) + 0x20)) != 0) || (D_801B4AA8 >= temp_v1)) {
                goto block_6;
            }
        } else {
            if ((*(u8 *)((u8 *)(arg0) + 0x20)) != 0) {
                (*(u8 *)((u8 *)(arg0) + 0x20)) = 0U;
                spatialRecordRemove((*(s32 *)((u8 *)(arg0) + 0x1C)));
                (*(s32 *)((u8 *)(arg0) + 0x24)) = (s32) (D_801B4AA8 + ((randomNext() % 3600) + 0x708));
                return;
            }
            temp_v1_2 = (*(s32 *)((u8 *)(arg0) + 0x24));
            if ((temp_v1_2 != 0) && (temp_v1_2 < D_801B4AA8)) {
                (*(s32 *)((u8 *)(arg0) + 0x24)) = 0;
                var_a0 = randomNext() % (u8) D_802D5BB7;
                var_s0 = 0;
                if ((s32) var_a0 >= (s32) D_802D5BA0) {
                    var_a1 = &D_802D5BA0;
                    do {
                        var_s0 += 1;
                        var_a0 -= *var_a1;
                        var_a1 += 1;
                    } while ((s32) var_a0 >= (s32) D_802D5BA0[var_s0]);
                }
                (*(s32 *)((u8 *)(arg0) + 0x18)) = var_s0;
                local.sp48 = D_80071E64.points[0].y;
                local.sp4C = D_80071E64.points[0].x;
                local.sp50 = D_80071E64.points[1].y;
                local.sp54 = D_80071E64.points[1].x;
                local.sp58 = D_80071E64.points[2].y;
                local.sp5C = D_80071E64.points[2].x;
                local.sp60 = D_80071E64.points[3].y;
                local.sp64 = D_80071E64.points[3].x;
                var_a1_2 = 0;
                var_a0_2 = &local.sp28;
                var_v1 = &local.sp48;
                do {
                    (*(f32 *)((u8 *)(var_a0_2) + 4)) = (f32) ((*(f32 *)((u8 *)(var_v1) + 4)) + (*(f32 *)((u8 *)((arg0 + 0xC)) + 4)));
                    temp_f2 = (*(f32 *)((u8 *)(var_v1) + 0)) + (*(f32 *)((u8 *)(arg0) + 0xC));
                    var_a1_2 += 1;
                    var_v1 += 2;
                    (*(f32 *)((u8 *)(var_a0_2) + 0)) = temp_f2;
                    var_a0_2 += 2;
                } while (var_a1_2 < 4);
                (*(s32 *)((u8 *)(arg0) + 0x1C)) = spatialRecordInsert(arg0, (s32) (*(f32 *)((u8 *)(arg0) + 0x10)), (s32) (*(f32 *)((u8 *)(arg0) + 0xC)), -0x23, 0x23, -0x23, 0x23, 2, 0);
            }
        }
    } else {
block_6:
        *arg1 = 2;
        spatialRecordRemove((*(s32 *)((u8 *)(arg0) + 0x1C)));
    }
}
#else
INCLUDE_ASM("span_1000", pickupEffectSpawn);
INCLUDE_ASM("span_1000", effectKind03Update);
#endif
#include "shared/bt_span_1000_code_8008f248.h"
#include "span_1000/code_8008f4ec.h"





















                      /* extern */
                             /* extern */
                             /* extern */





void effectPickupHandlerA(HandlerEffect *arg0, HandlerSender *arg1, void *arg2, HandlerReply *arg3) {
    if (arg0->unk20 == 0) {
        if ((arg1->unk8 == 0) && ((unitGetTeam(arg1->unit) & 0xFF) != arg0->unk2C) && (unitIsState2(arg1->unit) == 0)) {
            arg3->code = 3;
            arg3->value = (s32) arg0->unk18;
            arg0->unk20 = 1U;
            effectMoveToFreeList(arg0);
            return;
        }
        goto block_6;
    }
block_6:
    arg3->code = 1;
}















                      /* extern */
                             /* extern */
                             /* extern */

void effectPickupHandlerB(HandlerEffect *arg0, HandlerSender *arg1, s32 arg2, void *arg3, HandlerReply *arg4) {
    s32 temp_v0;
    s32 local_arr[1];

    local_arr[0] = (s32) arg1;
    if (arg2 == 0) {
        if ((arg0->unk20 == 0) && (arg1->unk8 == 0) && ((unitGetTeam(arg1->unit) & 0xFF) != arg0->unk2C) && (unitIsState2(arg1->unit) == 0)) {
            arg4->code = 3;
            temp_v0 = (s32) arg0->unk18;
            arg4->value = temp_v0;
            arg0->unk20 = 1U;
            effectMoveToFreeList(arg0);
            return;
        }
        arg4->code = 1;
    }
}

INCLUDE_DATA("span_1000", D_8009176C);
