#include "game/object_calls.h"
#include "ultra64.h"
#include "game/sys_80076000.h"
#include "game/mapped_calls.h"
#include "game/mapped_data.h"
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

/**
 * Pick a pickup kind at random, weighted by how many of each kind the level holds.
 * @return TODO
 */
inline int weightedRandomIndex(void) {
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
    ViewMatrix matrix = D_auto_80071E20;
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
        targetSetRotationBasis(matrix.matrix, (*(f32 *)((u8 *)(effect) + 0x10)), 0, (*(f32 *)((u8 *)(effect) + 0xC)), (s32) (*(u16 *)((u8 *)(effect) + 0x14)));
        sceneDrawModelIfVisibleMasked(sceneGet(), D_auto_802D5A30[D_auto_80125CE0[(*(s32 *)((u8 *)(effect) + 0x18))]], matrix.matrix, 3, 0, effect + 0xC, (s32) (*(u8 *)((u8 *)(effect) + 0x30)));
    }
}

#include "shared/bt_span_1000_code_80091a60.h"
#include "game/sys_80076000.h"


inline void quadOffsetFromOrigin(struct PolygonPoint *origin, struct PolygonPoint *out) {
    Quad2f quad;
    s32 i;
    quad = D_80071E64;
    for (i = 0; i < 4; i++) {
        out[i].x = quad.points[i].x + origin->x;
        out[i].y = quad.points[i].y + origin->y;
    }
}

/**
 * Put a pickup into the spatial index at its position.
 * @param effect the pickup
 */
/**
 * Put a pickup into the spatial index at its position.
 * @param effect the pickup
 */
static inline void pickupInsertRecord(EffectKind03 *effect) {
    struct PolygonPoint corners[4];

    quadOffsetFromOrigin((struct PolygonPoint *)&effect->position, corners);
    effect->record = spatialRecordInsert((s32)effect, effect->position.x, effect->position.z, -35, 35, -35, 35, 2, 0);
}

/**
 * Create a pickup and put it into the spatial index.
 * @param position the ground point
 * @param kind the pickup kind
 * @param duration how many ticks it stays, or 0 for good
 * @param team the team it belongs to, or -1
 * @return 0, or -1 when no effect is free
 */
s32 pickupEffectSpawn(struct PolygonPoint *position, s32 kind, s32 duration, s32 team) {
    EffectKind03 *effect;

    if (kind != 0) {
        if (kind == 5) {
            if (D_80134E69) {
                return 0;
            }
        } else if (!D_80134E65) {
            return 0;
        }
    }
    effect = effectAllocate(duration > 0, 3, sizeof(EffectKind03));
    if (effect == NULL) {
        return -1;
    }
    if (kind != 1 && duration == 0) {
        D_802D5BA0[kind]++;
        D_802D5BB7++;
    }
    effect->kind = kind;
    effect->taken = 0;
    effect->position.x = position->x;
    effect->position.z = position->y;
    pickupInsertRecord(effect);
    if (duration > 0) {
        effect->deadline = D_801B4AA8 + duration;
    } else {
        effect->deadline = 0;
    }
    effect->respawnTick = 0;
    effect->team = team;
    effect->viewMask = 0xFF;
    return 0;
}

/**
 * Take a pickup away once it is taken or its time is over, or bring it back as a new kind.
 * @param effect the pickup
 * @param state where the new state of the effect goes |
 */
void effectKind03Update(EffectKind03 *effect, s32 *state) {
    s32 delay;

    if ((effect->taken && (gameStateModeIs3To6() || !D_80134E66)) ||
        (effect->deadline != 0 && (effect->taken || effect->deadline <= D_801B4AA8))) {
        *state = 2;
        spatialRecordRemove(effect->record);
    } else if (effect->deadline == 0) {
        if (effect->taken) {
            effect->taken = 0;
            spatialRecordRemove(effect->record);
            delay = randomNext() % 3600 + 1800;
            effect->respawnTick = D_801B4AA8 + delay;
        } else if (effect->respawnTick != 0 && effect->respawnTick < D_801B4AA8) {
            effect->respawnTick = 0;
            effect->kind = weightedRandomIndex();
            pickupInsertRecord(effect);
        }
    }
}
#include "shared/bt_span_1000_code_8008f248.h"
#include "span_1000/code_8008f4ec.h"





















                      /* extern */
                             /* extern */
                             /* extern */





void effectPickupHandlerA(EffectKind03 *arg0, EffectKind00 *arg1, void *arg2, HandlerReply *arg3) {
    if (arg0->taken == 0) {
        if ((arg1->header.kind == 0) && ((unitGetTeam(arg1->unit) & 0xFF) != arg0->team) && (unitIsState2(arg1->unit) == 0)) {
            arg3->code = 3;
            arg3->value = (s32) arg0->kind;
            arg0->taken = 1U;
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

void effectPickupHandlerB(EffectKind03 *arg0, EffectKind00 *arg1, s32 arg2, void *arg3, HandlerReply *arg4) {
    s32 temp_v0;
    s32 local_arr[1];

    local_arr[0] = (s32) arg1;
    if (arg2 == 0) {
        if ((arg0->taken == 0) && (arg1->header.kind == 0) && ((unitGetTeam(arg1->unit) & 0xFF) != arg0->team) && (unitIsState2(arg1->unit) == 0)) {
            arg4->code = 3;
            temp_v0 = (s32) arg0->kind;
            arg4->value = temp_v0;
            arg0->taken = 1U;
            effectMoveToFreeList(arg0);
            return;
        }
        arg4->code = 1;
    }
}

INCLUDE_DATA("span_1000", D_8009176C);
