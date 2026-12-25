#include "game/render_calls.h"
#include "include_asm.h"

INCLUDE_RODATA("span_1000", D_80075614);
#include "shared/bt_unit.h"
#include "shared/bt_span_1000_code_8008b1f0.h"
#include "shared/bt_span_1000_code_8008f248.h"

#include <ultra64.h>
#include "game/mapped_data.h"
#include "game/sys_80076000.h"
#include "shared/bt_player.h"

typedef struct Record8010D850A {
    u8 reserved00[0x310];
    f32 value310;
    f32 value314;
} Record8010D850A;

void playerDecayVelocityScale(void) {
    f32 temp_f0;
    f32 temp_f0_2;
    f32 temp_f20;
    f32 temp_f22;
    f32 temp_f2;
    f32 temp_f4;
    f32 temp_f6;
    f32 temp_f6_2;
    s32 var_s0;
    u16 var_s1;
    s32 var_s2;
    Record8010D850A *temp_v0;

    var_s2 = 0;
    if (D_803C4D70 > 0) {
        var_s2 = D_803C4D70 * 0xF;
        if (var_s2 >= 0x65) {
            var_s2 = 0x64;
        }
    }
    var_s1 = 0;
    if (var_s2 != 0) {
        temp_f22 = D_800755C0;
        temp_f20 = D_auto_800755C4;
        do {
            var_s0 = var_s1 & 0xFFFF;
            temp_v0 = playerGetRecord(var_s0);
            if (var_s0 == 0) {
                temp_f4 = temp_v0->value310;
                temp_f0 = (f32) var_s2;
                temp_f6 = temp_v0->value314;
                temp_v0->value310 = (f32) (temp_f4 - ((temp_f4 * temp_f0) / temp_f22));
                temp_v0->value314 = (f32) (temp_f6 - ((temp_f6 * temp_f0) / temp_f22));
                if (temp_v0->value310 < temp_f20) {
                    temp_v0->value310 = temp_f20;
                }
                if (temp_v0->value314 < temp_f20) {
                    temp_v0->value314 = temp_f20;
                    goto block_13;
                }
                var_s1 += 1;
            } else {
                temp_f6_2 = temp_v0->value310;
                temp_f0_2 = (f32) var_s2;
                temp_f2 = temp_v0->value314;
                temp_v0->value310 = (f32) (temp_f6_2 + ((temp_f6_2 * temp_f0_2) / temp_f22));
                temp_v0->value314 = (f32) (temp_f2 + ((temp_f2 * temp_f0_2) / temp_f22));
block_13:
                var_s1 += 1;
            }
        } while ((u32) (var_s1 & 0xFFFF) < 4U);
    }
}

#include <ultra64.h>
#include "game/sys_80076000.h"


void counter803C4D70Increment(void) {
    D_803C4D70 += 1;
}

void counter803C4D70Clear(void) {
    D_803C4D70 = 0;
}

#include "shared/bt_externs.h"
#include "shared/bt_span_1000_code_8008011c.h"
#include "shared/bt_externs.h"


void effectKind1DDraw(EffectKind1D *effect) {
    Unknown8008FC9C matrix;

    matrix = D_auto_800755D0;
    if (effect->startTick == 0) {
        targetSetRotationBasis(matrix.value00, *(s32 *)&effect->center.x, 0, *(s32 *)&effect->center.z, 0);
        sceneDrawModelIfSphereVisible(sceneGet(), D_auto_802D5ACA, matrix.value00, NULL, 3,
                      (D_801B4AA8 / 8) % 2, &effect->center.z, D_80075614);
    }
}

#include "span_1000/code_8008f4ec.h"
#include "shared/bt_span_1000_code_80107168.h"
#include "shared/bt_externs.h"
#include "shared/bt_records.h"
#include "shared/bt_externs.h"

s32 effectSpawnKind1DMarker(Unknown80090A0CPart1 *pos, s32 tag) {
    Unknown8010DAA0Part1 *results[16];
    Unknown8010DAA0 box;
    s32 count;
    s32 i;
    Unknown8010DAA0Part2 *effect;

    box.value02 = pos->value04;
    box.value04 = pos->value00;
    box.value06 = -10;
    box.value0A = -10;
    box.value08 = 10;
    box.value0C = 10;
    box.value0E = 14;
    box.value10 = 0;
    if (tag != -1) {
        if (spatialQueryBox(&box, 16, results, &count)) {
            for (i = 0; i < count; i++) {
                if ((u32)results[i] < 3) {
                    return -1;
                }
                if (results[i]->value08 != 0) {
                    return -1;
                }
            }
        }
    }
    effect = effectAllocate(0, 0x1D, 0x28);
    if (effect == 0) {
        return -1;
    }
    effect->value10 = pos->value04;
    effect->value0C = pos->value00;
    effect->value1C = 0;
    effect->value24 = tag;
    effect->value18 = D_801B4AA8;
    effect->value14 = spatialRecordInsert(effect, effect->value10, effect->value0C, -10, 10, -10, 10, 0x242, 0);
    return 0;
}
#include "game/sys_80076000.h"
#include "shared/bt_externs.h"
void effectKind1DTick(EffectKind1D *effect, s32 *state)
{
    f32 point[3];
    if (effect->startTick == 0) {
        point[0] = effect->center.x;
        point[1] = 0.0f;
        point[2] = effect->center.z;
        effectSpawnKind26(point, 13);
        if (effect->motion != 0) {
            spatialRecordRemove(effect->motion);
        }
        soundSetVolumeByNearestPlayer(5, effect->center.x, effect->center.z);
        effect->startTick = D_801B4AA8;
    } else if (effect->startTick + 8 < D_801B4AA8) {
        effectBroadcastRadius(effect, &effect->center, 108.0f, 20.0f, (u8)effect->owner);
        *state = 2;
    }
}

#include "shared/bt_externs.h"




















#include "span_1000/code_8008f4ec.h"


                 /* extern */









/* Checks the pending action and updates its result fields when the timer allows it. */
inline void effectKind1DHandler(EffectKind1D *arg0, HandlerSender *arg1, s32 arg2, EffectMessage *arg3) {
    s32 action;
    s32 result;

    if (arg0->startTick == 0) {
        action = arg1->unk8;
        switch (action) {
        case 0:
            if ((arg0->createTick + 0x3C) < D_801B4AA8) {
                effectMoveToFreeList(arg0);
                arg3->code = 8;
                arg3->kind = 0x1E;
                arg3->owner = arg0->owner;
                return;
            }
            result = 1;
            break;
        case 29:
            effectMoveToFreeList(arg0);
            return;
        default:
            result = 1;
            break;
        }
        arg3->code = result;
    }
}

#include "shared/bt_records.h"
#include "shared/bt_externs.h"

inline void effectReportDeadline(Unknown8010DD78 *effect, void *unused1, void *unused2,
                                          Unknown8010DD78Part1 *report)
{
    report->value00 = 1;
    report->value08 = effect->value10;
    report->value04 = effect->value0C;
}
#include "span_1000/code_8008f4ec.h"

void effectForwardCall8B89C(void *effect) {
    effectMoveToFreeList(effect);
}

#include "span_1000/code_8008f4ec.h"
void effectForwardTo8B89C(void *effect) {
    effectMoveToFreeList(effect);
}

void effectKind1DHandleEvent(EffectKind1D *effect, HandlerSender *sender, u32 action,
                   void *unused, EffectMessage *result) {
    switch (action) {
    case 0:
        effectKind1DHandler(effect, sender, action, result);
        break;
    case 2:
        effectReportDeadline((Unknown8010DD78 *)effect, sender, unused, (Unknown8010DD78Part1 *)result);
        break;
    case 3:
    case 7:
        effectMoveToFreeList(effect);
        break;
    }
}

void effectSpawnKind1E(Unknown80094704 *a, Unknown80094704 *b, Unknown80094704 *c, s32 param, u16 value30, u8 value32) {
    Unknown8010DED4 *e = effectAllocate(1, 0x1E, 0x34);

    if (e != 0) {
        e->value14.value04 = a->value04;
        e->value14.value00 = a->value00;
        e->value1C.value04 = b->value04;
        e->value1C.value00 = b->value00;
        e->value24.value04 = c->value04;
        e->value24.value00 = c->value00;
        e->value2C = param;
        e->value10 = 0;
        e->value0C = 0;
        e->value30 = value30;
        e->value32 = value32;
    }
}
