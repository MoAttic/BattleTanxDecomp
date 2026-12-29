#include "game/unit_actions.h"
#include "include_asm.h"
#include "shared/bt_span_1000_code_8008b1f0.h"

#include <ultra64.h>
#include "game/mapped_calls.h"
#include "game/mapped_data.h"
#include "game/sys_80076000.h"
#include "shared/bt_player.h"
extern Vec3f D_80072CCC;

#include "shared/bt_span_1000_code_8007a470.h"
#include "shared/bt_span_1000_code_80091a60.h"
#include "shared/bt_unit.h"

/**
 * Pick the idle enemy unit nearest to a turret. A unit past 0.92 of the squared view distance does not count.
 * @param arg0 the turret
 */
void effectKind1BFindIdleTarget(void *arg0) {
    EffectKind1B *effect = arg0;
    f32 dx, dz, distance;
    f32 best = D_80072C78;
    s32 count = playerGetCount();
    s32 nearest = 0xFF;
    PlayerRecord *player;
    CombatUnit *unit;
    s32 j, value;
    u16 i;

    for (i = 0; i < count; i++) {
        player = playerGetRecord(i);
        value = player->team != effect->team;
        if (value) {
            for (j = 0; j < 5; j++) {
                unit = unitGetRecord(player->unitIds[j]);
                if (unit->visible && unitIsIdleLongEnough(unit)) {
                    dx = unit->position[0] - effect->point.x;
                    dz = unit->position[2] - effect->point.z;
                    distance = dx * dx + dz * dz;
                    if (distance < best) {
                        best = distance;
                        nearest = player->unitIds[j];
                    }
                }
            }
        }
    }
    value = viewDistance * viewDistance * D_auto_80072C7C;
    if (value < best) {
        effect->targetUnit = 0xFF;
    } else {
        effect->targetUnit = nearest;
    }
}

#include "shared/bt_common_types_d507c48987bb.h"
#include "shared/bt_span_1000_code_80107168.h"
#include <ultra64.h>
#include "game/sys_80076000.h"

s32 areaIsClearAt(f32 x, f32 y, s32 sizeIndex)
{
    struct QueryResult *results[16];
    AreaBox box;
    s32 count;
    f32 half;
    half = D_80126038[sizeIndex] * D_80072C80;
    areaBoxInit(&box, x, y, -half, half, -half, half, 0);
    return !spatialQueryBox(&box, 16, results, &count);
}

#include "shared/bt_records.h"
#include "shared/bt_externs.h"
static inline void buildBox(AreaBox *box, f32 x, f32 y, f32 half)
{
    areaBoxInit(box, x, y, -half, half, -half, half, 0);
}

s32 areaIsClearAtSized(f32 x, f32 y, s32 unused2, s32 unused3, s32 sizeIndex)
{
    void *results[16];
    AreaBox box;
    s32 count;
    f32 half;

    half = D_80126038[sizeIndex] * D_80072C84;
    buildBox(&box, x, y, half);
    return !spatialQueryBox(&box, 16, results, &count);
}
#ifdef NON_MATCHING
#include "span_1000/code_8008f4ec.h"


typedef struct PlacedEffect {
    EffectKind1B base;
    s8 fadeIn;
    u8 fireDelay, hasTarget, variant;
    s32 hitTick;
} PlacedEffect;

s32 effectSpawnKind1B(s32 owner, s32 id, s32 sizeIndex, u16 angle, PointZX *from,
                  PointZX *to, s32 check, s32 flags, s32 variant) {
    struct QueryResult *results[16];
    AreaBox box;
    s32 i, count, low, high;
    PlacedEffect *effect;
    EffectKind1B *base;
    f32 size;

    if (check) {
        for (i = 0; i < 2; i++) {
            size = D_80126038[sizeIndex] * D_80072C88;
            areaBoxInit(&box, from->x, from->z, -size, size, -size, size, 0);
            if (spatialQueryBox((struct QueryBox *)&box, 16, results, &count)) return -1;
        }
    }
    effect = effectAllocate(1, 0x1B, 0x3C);
    if (!effect) return -1;
    base = &effect->base;
    effect->fireDelay = D_8012607C;
    D_8012607C = (D_8012607C + 1) % 16;
    effect->hasTarget = 0;
    base->team = owner;
    base->idHigh = (u32)id >> 16;
    base->player = id;
    base->sizeIndex = sizeIndex;
    base->point = *from;
    base->heading = angle;
    base->respawnTick = 0;
    base->state = 0;
    effect->variant = variant;
    effect->fadeIn = -1;
    base->remaining = D_auto_80126010[sizeIndex];
    effectKind1BFindIdleTarget(base);
    size = D_80126038[sizeIndex];
    low = size * D_auto_80072C8C;
    high = size * D_auto_80072C90;
    base->record = spatialRecordInsert((s32)base, base->point.x, base->point.z,
                                        low, high, low, high, 0xD6, 0);
    if ((u8)flags) base->state |= 4;
    effect->hitTick = -1;
    base->shotIndex = 0;
    return 0;
}

#include "game/effect_tables.h"
#include "shared/bt_span_1000_code_800f29f0.h"

void effectKind1BUpdate(void *arg0, s32 *arg1) {
    QueryResult *sp28[16];
    AreaBox sp68;
    f32 facing[4][4];
    Vec3f muzzle;
    PointZX aim;
    s32 sp80;
    f32 sp88[3];
    f32 sp98[2];
    f32 spA0[2];
    u32 spA8[6];
    Vec3f spC0;
    f32 spD0[2];
    f32 spD8[3];
    f32 spE8;
    f32 spEC;
    s32 *var_a2;
    s32 *var_a2_2;
    PlayerRecord *temp_s7;
    QueryResult **var_a3;
    f32 temp_f0;
    f32 temp_f12;
    f32 temp_f20;
    f32 temp_f20_2;
    f32 temp_f20_4;
    f32 temp_f26;
    f32 temp_f2_10;
    f32 temp_f2_11;
    f32 temp_f2_12;
    f32 temp_f2_4;
    f32 temp_f2_5;
    f32 temp_f2_6;
    f32 temp_f2_7;
    f32 temp_f2_8;
    f32 temp_f2_9;
    f32 temp_f4;
    f32 temp_f4_2;
    f32 temp_f4_3;
    f32 temp_f6;
    f32 temp_f6_2;
    f32 var_f0;
    f32 var_f0_2;
    f64 temp_f20_3;
    f64 temp_f20_5;
    f64 temp_f22;
    f64 temp_f22_2;
    f64 temp_f24;
    f64 temp_f24_2;
    s16 *temp_s1;
    s16 *temp_s1_3;
    s16 *var_a3_2;
    s16 var_a0_7;
    s16 var_v1_4;
    s16 var_v1_8;
    s32 temp_a0_3;
    s32 temp_a1;
    s32 temp_a1_2;
    s32 temp_a2;
    s32 temp_a2_2;
    s32 temp_a2_3;
    s32 temp_a2_4;
    s32 temp_a3;
    s32 temp_a3_2;
    s32 temp_f2;
    s32 temp_f2_2;
    s32 temp_f2_3;
    s32 temp_s4;
    s32 temp_s6;
    s32 temp_v0_10;
    s32 temp_v0_4;
    s32 temp_v0_5;
    s32 temp_v0_6;
    s32 temp_v0_8;
    s32 temp_v1_3;
    s32 var_a0_3;
    s32 var_a0_4;
    s32 var_a0_8;
    s32 var_a1;
    s32 var_v0_10;
    s32 var_v0_11;
    s32 var_v0_2;
    s32 var_v0_3;
    s32 var_v0_5;
    s32 var_v0_6;
    s32 var_v0_7;
    s32 var_v0_8;
    s32 var_v1;
    s32 var_v1_2;
    s32 var_v1_3;
    s32 var_v1_5;
    s32 var_v1_6;
    s32 var_v1_7;
    u16 temp_a0;
    u16 temp_a0_2;
    u16 temp_a0_5;
    u16 temp_s2;
    u16 temp_s2_2;
    u16 temp_v0_7;
    u16 temp_v0_9;
    u16 var_s3;
    u16 var_v0_4;
    u16 var_v0_9;
    u32 temp_v0;
    u32 var_a0;
    u32 var_a0_2;
    u32 var_a0_5;
    u32 var_a0_6;
    u32 var_v0_12;
    u32 var_v1_9;
    u8 temp_s1_2;
    u8 temp_v0_2;
    u8 temp_v1;
    u8 temp_v1_2;
    u8 var_v0;
    void *temp_a0_4;
    void *temp_a0_6;
    void *temp_v0_3;

    temp_s4 = (*(s32 *)((u8 *)(arg0) + 0x14));
    temp_s7 = playerGetRecord((*(u16 *)((u8 *)(arg0) + 0x12)));
    temp_f26 = D_80126038[temp_s4];
    if ((*(u8 *)((u8 *)(arg0) + 0xC)) & 8) {
        if ((*(s32 *)((u8 *)(arg0) + 0x28)) < D_801B4AA8) {
            temp_f0 = temp_f26 * 45.0f;
            temp_f2 = (s32) temp_f0;
            temp_f2_2 = (s32) -temp_f0;
            areaBoxInit(&sp68, (s32) (*(f32 *)((u8 *)(arg0) + 0x20)), (s32) (*(f32 *)((u8 *)(arg0) + 0x1C)), temp_f2_2, temp_f2, temp_f2_2, temp_f2, 0U);
            if (!(spatialQueryBox(&sp68, 0x10, &sp28[0], &sp80) & 0xFF)) {
                (*(s32 *)((u8 *)(arg0) + 0x28)) = 0;
                (*(u8 *)((u8 *)(arg0) + 0xC)) = (u8) ((*(u8 *)((u8 *)(arg0) + 0xC)) & 0xF6);
                (*(u8 *)((u8 *)(arg0) + 0x30)) = 0xFFU;
                (*(u16 *)((u8 *)(arg0) + 0x2C)) = (u16) D_auto_80126010[(*(s32 *)((u8 *)(arg0) + 0x14))];
                effectKind1BFindIdleTarget(arg0);
                temp_f2_3 = (s32) (temp_f26 * -45.0f);
                (*(s32 *)((u8 *)(arg0) + 0x24)) = spatialRecordInsert(arg0, (s32) (*(f32 *)((u8 *)(arg0) + 0x20)), (s32) (*(f32 *)((u8 *)(arg0) + 0x1C)), temp_f2_3, temp_f2, temp_f2_3, temp_f2, 0xD6, 0);
            }
        }
    } else {
        temp_v1 = (*(u8 *)((u8 *)(arg0) + 0x30));
        temp_v0 = temp_v1 & 0xFF;
        if (temp_v0 != 0) {
            var_v0 = 0;
            if (temp_v0 >= 0x10U) {
                var_v0 = temp_v1 - 0x10;
            }
            (*(u8 *)((u8 *)(arg0) + 0x30)) = var_v0;
            return;
        }
        if ((s16) (*(u16 *)((u8 *)(arg0) + 0x2C)) <= 0) {
            spatialRecordRemove((*(s32 *)((u8 *)(arg0) + 0x24)));
            temp_v1_2 = (*(u8 *)((u8 *)(arg0) + 0xC));
            if (temp_v1_2 & 0x14) {
                (*(u8 *)((u8 *)(arg0) + 0xC)) = (u8) ((temp_v1_2 | 8) & 0xEF);
                var_v0_2 = D_801B4AA8 + (s32) ((temp_s7->resurrection / 100.0f) * 1800.0f * *(f32 *)((u8 *)&D_80126080 + (refCountGet((*(u8 *)((u8 *)(arg0) + 0xD))) * 4)));
                goto block_172;
            }
            *arg1 = 2;
            return;
        }
        if (!(randomNext() & 0xF)) {
            effectKind1BFindIdleTarget(arg0);
        }
        temp_v0_2 = (*(u8 *)((u8 *)(arg0) + 0x31));
        if (temp_v0_2 != 0) {
            (*(u8 *)((u8 *)(arg0) + 0x31)) = (u8) (temp_v0_2 - 1);
        }
        temp_a0 = (*(u16 *)((u8 *)(arg0) + 0x2E));
        if ((temp_a0 & 0xFFFF) != 0xFF) {
            temp_v0_3 = unitGetRecord((s16) temp_a0);
            if (((*(u8 *)((u8 *)(temp_v0_3) + 1)) != 0) && (temp_f6 = (*(f32 *)((u8 *)(temp_v0_3) + 0x24)) - (*(f32 *)((u8 *)(arg0) + 0x20)), temp_f20 = (*(f32 *)((u8 *)(temp_v0_3) + 0x2C)) - (*(f32 *)((u8 *)(arg0) + 0x1C)), temp_f12 = (temp_f6 * temp_f6) + (temp_f20 * temp_f20), !(25000000.0f < temp_f12))) {
                var_v0_3 = 1;
                if (temp_f6 == 0.0f) {
                    var_v0_3 = 0;
                }
                var_v1 = 1;
                if (temp_f20 == 0.0f) {
                    var_v1 = 0;
                }
                var_a1 = 0;
                if ((var_v0_3 | var_v1) != 0) {
                    var_f0 = sqrtf(temp_f12);
                    if (temp_f6 < 0.0f) {
                        var_a1 = -angleFromRadiansLookup(temp_f20 / var_f0);
                    } else {
                        if (var_f0 != var_f0) {
                            var_f0 = sqrtf(temp_f12);
                        }
                        var_a1 = angleFromRadiansLookup(temp_f20 / var_f0);
                    }
                }
                temp_a0_2 = (*(u16 *)((u8 *)(arg0) + 0x18));
                temp_a3 = var_a1 - temp_a0_2;
                temp_a2 = temp_a0_2 - var_a1;
                temp_v0_4 = temp_s4 * 2;
                if ((u32) (temp_a3 & 0xFFFF) < (u32) (temp_a2 & 0xFFFF)) {
                    temp_f2_4 = D_801257B0 * (f32) *(s16 *)((u8 *)&D_auto_80125FC8 + temp_v0_4);
                    temp_a2_2 = temp_a0_2 & 0xFFFF;
                    if (!(2147483600.0f <= temp_f2_4)) {
                        var_v1_2 = (s32) temp_f2_4;
                        var_a0 = temp_a3 & 0xFFFF;
                    } else {
                        var_v1_2 = (s32) (temp_f2_4 - 2147483600.0f) | 0x80000000;
                        var_a0 = temp_a3 & 0xFFFF;
                    }
                    var_v0_4 = temp_a2_2 + var_a0;
                    if (var_a0 >= (u32) (var_v1_2 & 0xFFFF)) {
                        temp_f2_5 = D_801257B0 * (f32) *(s16 *)((u8 *)&D_auto_80125FC8 + (temp_s4 * 2));
                        if (2147483600.0f <= temp_f2_5) {
                            var_v0_5 = ((s32) (temp_f2_5 - 2147483600.0f) | 0x80000000) & 0xFFFF;
                        } else {
                            var_v0_5 = (s32) temp_f2_5 & 0xFFFF;
                        }
                        var_v0_4 = temp_a2_2 + var_v0_5;
                    }
                } else {
                    temp_f2_6 = D_801257B0 * (f32) *(s16 *)((u8 *)&D_auto_80125FC8 + temp_v0_4);
                    temp_a3_2 = temp_a0_2 & 0xFFFF;
                    if (!(2147483600.0f <= temp_f2_6)) {
                        var_v1_3 = (s32) temp_f2_6;
                        var_a0_2 = temp_a2 & 0xFFFF;
                    } else {
                        var_v1_3 = (s32) (temp_f2_6 - 2147483600.0f) | 0x80000000;
                        var_a0_2 = temp_a2 & 0xFFFF;
                    }
                    var_v0_4 = temp_a3_2 - var_a0_2;
                    if (var_a0_2 >= (u32) (var_v1_3 & 0xFFFF)) {
                        temp_f2_7 = D_801257B0 * (f32) *(s16 *)((u8 *)&D_auto_80125FC8 + (temp_s4 * 2));
                        if (2147483600.0f <= temp_f2_7) {
                            var_v0_6 = ((s32) (temp_f2_7 - 2147483600.0f) | 0x80000000) & 0xFFFF;
                        } else {
                            var_v0_6 = (s32) temp_f2_7 & 0xFFFF;
                        }
                        var_v0_4 = temp_a3_2 - var_v0_6;
                    }
                }
                (*(u16 *)((u8 *)(arg0) + 0x18)) = var_v0_4;
                var_v1_4 = (*(s16 *)((u8 *)(&temp_s7->unitIds[temp_s4]) + 0x340));
                temp_s2 = angleDistance((*(u16 *)((u8 *)(arg0) + 0x18)), var_a1 & 0xFFFF);
                if (*(s32 *)((u8 *)&D_auto_80126058 + (temp_s4 * 4)) != 0) {
                    var_v1_4 = (s16) (s32) ((f32) var_v1_4 * *(f32 *)((u8 *)&D_auto_80126068 + ((*(u8 *)((u8 *)(arg0) + 0xE)) * 4)));
                }
                if ((u32) (temp_s2 & 0xFFFF) < 0x1000U) {
                    temp_f20_2 = (f32) var_v1_4;
                    if (unitIsState2(temp_v0_3) == 0) {
                        var_f0_2 = temp_f20_2;
                    } else {
                        var_f0_2 = temp_f20_2 * 4.0f;
                    }
                    temp_f20_3 = (f64) (*(s32 *)((u8 *)(arg0) + 0x28));
                    temp_f24 = (f64) D_801B4AA8;
                    temp_f22 = (f64) var_f0_2;
                    if ((*(u8 *)((u8 *)(arg0) + 0xC)) & 4) {
                        var_a3 = (QueryResult **)facing;
                        if (!((temp_f20_3 + (temp_f22 * (f64) *(f32 *)((u8 *)&D_80126080 + (refCountGet((*(u8 *)((u8 *)(arg0) + 0xD))) * 4)))) < temp_f24)) {
                            return;
                        }
                        goto block_61;
                    }
                    var_a3 = (QueryResult **)facing;
                    if ((temp_f20_3 + temp_f22) < temp_f24) {
block_61:
                        var_a2 = &D_auto_80072C24;
                        do {
                            (*(QueryResult **)((u8 *)(var_a3) + 0)) = (*(QueryResult **)((u8 *)(var_a2) + 0));
                            (*(s32 *)((u8 *)(var_a3) + 4)) = (s32) (*(s32 *)((u8 *)(var_a2) + 4));
                            (*(s32 *)((u8 *)(var_a3) + 8)) = (s32) (*(s32 *)((u8 *)(var_a2) + 8));
                            (*(s32 *)((u8 *)(var_a3) + 0xC)) = (s32) (*(s32 *)((u8 *)(var_a2) + 0xC));
                            var_a2 += 0x10;
                            var_a3 += 0x10;
                        } while (var_a2 != (&D_auto_80072C24 + 0x40));
                        if ((*(u8 *)((u8 *)(arg0) + 0x31)) == 0) {
                            (*(u8 *)((u8 *)(arg0) + 0x31)) = 0x10U;
                            targetSetRotationBasis(facing, (*(f32 *)((u8 *)(arg0) + 0x20)), 0, (*(f32 *)((u8 *)(arg0) + 0x1C)), (u16) (s32) (*(u16 *)((u8 *)(arg0) + 0x18)));
                            temp_v0_5 = temp_s4 * 0xC;
                            sp88[0] = *(s32 *)((u8 *)&D_auto_80125FD0 + temp_v0_5);
                            sp88[1] = *(s32 *)((u8 *)&D_auto_80125FD4 + temp_v0_5);
                            sp88[2] = *(s32 *)((u8 *)&D_80125FD8 + temp_v0_5);
                            temp_f4 = sp88[0] * temp_f26;
                            sp88[0] = temp_f4;
                            sp88[1] *= temp_f26;
                            sp88[2] *= temp_f26;
                            if ((*(u8 *)((u8 *)(arg0) + 0xC)) & 2) {
                                sp88[0] = -temp_f4;
                            }
                            (*(u8 *)((u8 *)(arg0) + 0xC)) = (u8) ((*(u8 *)((u8 *)(arg0) + 0xC)) ^ 2);
                            matrixTransformPoint(facing, (Vec3f *) &sp88[0], &muzzle);
                            sp98[1] = muzzle.x;
                            sp98[0] = muzzle.z;
                            spA0[1] = (*(f32 *)((u8 *)(temp_v0_3) + 0x24));
                            spA0[0] = (*(f32 *)((u8 *)(temp_v0_3) + 0x2C));
                            if (spatialRayCast(&sp98[0], &spA0[0], 4, &spA8[0], -1) == 0) {
                                (*(u8 *)((u8 *)(arg0) + 0x32)) = 0U;
                            } else if (spA8[0] < 3U) {
                                (*(u8 *)((u8 *)(arg0) + 0x32)) = 0U;
                            } else {
                                temp_a0_3 = (*(s32 *)((u8 *)(spA8[0]) + 8));
                                if ((temp_a0_3 != 0) || ((*(void **)((u8 *)(spA8[0]) + 0xC)) != temp_v0_3)) {
                                    if (temp_a0_3 != 0x17) {
                                        (*(u8 *)((u8 *)(arg0) + 0x32)) = 0U;
                                    } else if ((*(s32 *)((u8 *)((*(void **)((u8 *)(spA8[0]) + 0xC))) + 0xC)) != temp_v0_3) {
                                        (*(u8 *)((u8 *)(arg0) + 0x32)) = 0U;
                                    } else {
                                        goto block_80;
                                    }
                                } else {
block_80:
                                    (*(u8 *)((u8 *)(arg0) + 0x32)) = 1U;
                                }
                            }
                            goto block_85;
                        }
                        if ((*(u8 *)((u8 *)(arg0) + 0x32)) != 0) {
                            targetSetRotationBasis(facing, (*(f32 *)((u8 *)(arg0) + 0x20)), 0, (*(f32 *)((u8 *)(arg0) + 0x1C)), (u16) (s32) (*(u16 *)((u8 *)(arg0) + 0x18)));
                            temp_v0_6 = temp_s4 * 0xC;
                            sp88[0] = *(s32 *)((u8 *)&D_auto_80125FD0 + temp_v0_6);
                            sp88[1] = *(s32 *)((u8 *)&D_auto_80125FD4 + temp_v0_6);
                            sp88[2] = *(s32 *)((u8 *)&D_80125FD8 + temp_v0_6);
                            temp_f4_2 = sp88[0] * temp_f26;
                            sp88[0] = temp_f4_2;
                            sp88[1] *= temp_f26;
                            sp88[2] *= temp_f26;
                            if ((*(u8 *)((u8 *)(arg0) + 0xC)) & 2) {
                                sp88[0] = -temp_f4_2;
                            }
                            (*(u8 *)((u8 *)(arg0) + 0xC)) = (u8) ((*(u8 *)((u8 *)(arg0) + 0xC)) ^ 2);
                            matrixTransformPoint(facing, (Vec3f *) &sp88[0], &muzzle);
                            sp98[1] = muzzle.x;
                            sp98[0] = muzzle.z;
                            spA0[1] = (*(f32 *)((u8 *)(temp_v0_3) + 0x24));
                            spA0[0] = (*(f32 *)((u8 *)(temp_v0_3) + 0x2C));
block_85:
                            if ((*(u8 *)((u8 *)(arg0) + 0x32)) != 0) {
                                objectSetLinkIfEmpty(temp_v0_3, arg0);
                                var_v0_7 = 1;
                                if ((u32) (temp_s2 & 0xFFFF) < 0x200U) {
                                    temp_f6_2 = (*(f32 *)((u8 *)(temp_v0_3) + 0x24)) - muzzle.x;
                                    temp_f20_4 = (*(f32 *)((u8 *)(temp_v0_3) + 0x2C)) - (muzzle.z);
                                    if (temp_f6_2 == 0.0f) {
                                        var_v0_7 = 0;
                                    }
                                    var_v1_5 = 1;
                                    if (temp_f20_4 == 0.0f) {
                                        var_v1_5 = 0;
                                    }
                                    if ((var_v0_7 | var_v1_5) == 0) {
                                        var_v0_8 = 0;
                                        goto block_98;
                                    }
                                    temp_f2_8 = temp_f6_2 * temp_f6_2;
                                    if (temp_f6_2 < 0.0f) {
                                        var_v0_8 = -angleFromRadiansLookup(temp_f20_4 / sqrtf(temp_f2_8 + (temp_f20_4 * temp_f20_4)));
                                        goto block_98;
                                    }
                                    var_s3 = angleFromRadiansLookup(temp_f20_4 / sqrtf(temp_f2_8 + (temp_f20_4 * temp_f20_4))) & 0xFFFF;
                                } else {
                                    var_v0_8 = (s32) (*(u16 *)((u8 *)(arg0) + 0x18));
block_98:
                                    var_s3 = var_v0_8 & 0xFFFF;
                                }
                                temp_s1 = (temp_s4 * 2) + &D_auto_80125FC0;
                                aim.x = angleSin(var_s3) * (f32) *temp_s1;
                                temp_a0_4 = (temp_s4 * 4) + &D_auto_80126028;
                                aim.z = angleCos(var_s3) * (f32) *temp_s1;
                                switch ((*(s32 *)((u8 *)(temp_a0_4) + 0))) {
                                case 3:
                                    effectKind0CSpawn(&muzzle, var_s3, (*(u8 *)((u8 *)(arg0) + 0x13)), 0x12, (s32) (*(s16 *)((u8 *)(&temp_s7->unitIds[temp_s4]) + 0x338)), 5, (s32) arg0, 0);
                                    var_a0_3 = 9;
block_111:
                                    soundSetVolumeByNearestPlayer(var_a0_3, muzzle.x, (muzzle.z));
                                    break;
                                case 0:

                                default:
                                    effectSpawnRay(&muzzle, &aim, (f32) *temp_s1, var_s3, arg0, 0);
                                    if (temp_s4 != 1) {
                                        if (temp_s4 != 0) {
                                            var_a0_3 = 0x16;
                                            if (temp_s4 != 2) {

                                            } else {
                                                goto block_111;
                                            }
                                        } else {
                                            var_a0_3 = 0x22;
                                            goto block_111;
                                        }
                                    } else {
                                        var_a0_3 = 1;
                                        goto block_111;
                                    }
                                    break;
                                }
                                (*(s32 *)((u8 *)(arg0) + 0x28)) = (s32) D_801B4AA8;
                                if (*(s32 *)((u8 *)&D_auto_80126058 + (temp_s4 * 4)) != 0) {
                                    temp_s1_2 = (*(u8 *)((u8 *)(arg0) + 0xE));
                                    if (!(randomNext() & 7)) {
                                        var_a0_4 = temp_s1_2 + 2;
                                    } else {
                                        var_a0_4 = temp_s1_2 + 1;
                                    }
                                    (*(u8 *)((u8 *)(arg0) + 0xE)) = (u8) (var_a0_4 % 5);
                                }
                            }
                        }
                    }
                }
            }
        } else {
            temp_v1_3 = (*(s32 *)((u8 *)(arg0) + 0x34));
            if ((temp_v1_3 != -1) && ((D_801B4AA8 - temp_v1_3) < 0x78)) {
                temp_v0_7 = (*(u16 *)((u8 *)(arg0) + 0x38));
                temp_a0_5 = (*(u16 *)((u8 *)(arg0) + 0x18));
                temp_a2_3 = temp_v0_7 - temp_a0_5;
                temp_a1 = temp_a0_5 - temp_v0_7;
                temp_v0_8 = temp_s4 * 2;
                if ((u32) (temp_a2_3 & 0xFFFF) < (u32) (temp_a1 & 0xFFFF)) {
                    temp_f2_9 = D_801257B0 * (f32) *(s16 *)((u8 *)&D_auto_80125FC8 + temp_v0_8);
                    temp_a1_2 = temp_a0_5 & 0xFFFF;
                    if (!(2147483600.0f <= temp_f2_9)) {
                        var_v1_6 = (s32) temp_f2_9;
                        var_a0_5 = temp_a2_3 & 0xFFFF;
                    } else {
                        var_v1_6 = (s32) (temp_f2_9 - 2147483600.0f) | 0x80000000;
                        var_a0_5 = temp_a2_3 & 0xFFFF;
                    }
                    var_v0_9 = temp_a1_2 + var_a0_5;
                    if (var_a0_5 >= (u32) (var_v1_6 & 0xFFFF)) {
                        temp_f2_10 = D_801257B0 * (f32) *(s16 *)((u8 *)&D_auto_80125FC8 + (temp_s4 * 2));
                        if (2147483600.0f <= temp_f2_10) {
                            var_v0_10 = ((s32) (temp_f2_10 - 2147483600.0f) | 0x80000000) & 0xFFFF;
                        } else {
                            var_v0_10 = (s32) temp_f2_10 & 0xFFFF;
                        }
                        var_v0_9 = temp_a1_2 + var_v0_10;
                    }
                } else {
                    temp_f2_11 = D_801257B0 * (f32) *(s16 *)((u8 *)&D_auto_80125FC8 + temp_v0_8);
                    temp_a2_4 = temp_a0_5 & 0xFFFF;
                    if (!(2147483600.0f <= temp_f2_11)) {
                        var_v1_7 = (s32) temp_f2_11;
                        var_a0_6 = temp_a1 & 0xFFFF;
                    } else {
                        var_v1_7 = (s32) (temp_f2_11 - 2147483600.0f) | 0x80000000;
                        var_a0_6 = temp_a1 & 0xFFFF;
                    }
                    var_v0_9 = temp_a2_4 - var_a0_6;
                    if (var_a0_6 >= (u32) (var_v1_7 & 0xFFFF)) {
                        temp_f2_12 = D_801257B0 * (f32) *(s16 *)((u8 *)&D_auto_80125FC8 + (temp_s4 * 2));
                        if (2147483600.0f <= temp_f2_12) {
                            var_v0_11 = ((s32) (temp_f2_12 - 2147483600.0f) | 0x80000000) & 0xFFFF;
                        } else {
                            var_v0_11 = (s32) temp_f2_12 & 0xFFFF;
                        }
                        var_v0_9 = temp_a2_4 - var_v0_11;
                    }
                }
                (*(u16 *)((u8 *)(arg0) + 0x18)) = var_v0_9;
                temp_v0_9 = angleDistance((*(u16 *)((u8 *)(arg0) + 0x18)), (*(u16 *)((u8 *)(arg0) + 0x38)));
                var_v1_8 = (*(s16 *)((u8 *)(&temp_s7->unitIds[temp_s4]) + 0x340));
                if (*(s32 *)((u8 *)&D_auto_80126058 + (temp_s4 * 4)) != 0) {
                    var_a0_7 = var_v1_8;
                    if (var_v1_8 < 0) {
                        var_a0_7 = var_v1_8 + 3;
                    }
                    var_v1_8 = (s16) (var_a0_7 >> 2);
                }
                if ((u32) (temp_v0_9 & 0xFFFF) < 0x200U) {
                    temp_f22_2 = (f64) var_v1_8;
                    temp_f20_5 = (f64) (*(s32 *)((u8 *)(arg0) + 0x28));
                    temp_f24_2 = (f64) D_801B4AA8;
                    if (!((*(u8 *)((u8 *)(arg0) + 0xC)) & 4)) {
                        var_a3_2 = (s16 *)facing;
                        if ((temp_f20_5 + temp_f22_2) < temp_f24_2) {
                            goto block_151;
                        }
                    } else {
                        var_a3_2 = (s16 *)facing;
                        if (!((temp_f20_5 + (temp_f22_2 * (f64) *(f32 *)((u8 *)&D_80126080 + (refCountGet((*(u8 *)((u8 *)(arg0) + 0xD))) * 4)))) < temp_f24_2)) {
                            return;
                        }
block_151:
                        var_a2_2 = &D_auto_80072C24;
                        do {
                            (*(s32 *)((u8 *)(var_a3_2) + 0)) = (s32) (*(s32 *)((u8 *)(var_a2_2) + 0));
                            (*(s32 *)((u8 *)(var_a3_2) + 4)) = (s32) (*(s32 *)((u8 *)(var_a2_2) + 4));
                            (*(s32 *)((u8 *)(var_a3_2) + 8)) = (s32) (*(s32 *)((u8 *)(var_a2_2) + 8));
                            (*(s32 *)((u8 *)(var_a3_2) + 0xC)) = (s32) (*(s32 *)((u8 *)(var_a2_2) + 0xC));
                            var_a2_2 += 0x10;
                            var_a3_2 += 0x10;
                        } while (var_a2_2 != (&D_auto_80072C24 + 0x40));
                        targetSetRotationBasis(facing, (*(f32 *)((u8 *)(arg0) + 0x20)), 0, (*(f32 *)((u8 *)(arg0) + 0x1C)), (u16) (s32) (*(u16 *)((u8 *)(arg0) + 0x18)));
                        temp_v0_10 = temp_s4 * 0xC;
                        spD8[0] = *(s32 *)((u8 *)&D_auto_80125FD0 + temp_v0_10);
                        spD8[1] = *(s32 *)((u8 *)&D_auto_80125FD4 + temp_v0_10);
                        spD8[2] = *(s32 *)((u8 *)&D_80125FD8 + temp_v0_10);
                        temp_f4_3 = spD8[0] * temp_f26;
                        spD8[0] = temp_f4_3;
                        spD8[1] *= temp_f26;
                        spD8[2] *= temp_f26;
                        if ((*(u8 *)((u8 *)(arg0) + 0xC)) & 2) {
                            spD8[0] = -temp_f4_3;
                        }
                        (*(u8 *)((u8 *)(arg0) + 0xC)) = (u8) ((*(u8 *)((u8 *)(arg0) + 0xC)) ^ 2);
                        matrixTransformPoint(facing, (Vec3f *) &spD8[0], &spC0);
                        spEC = spC0.x;
                        spE8 = spC0.z;
                        temp_s2_2 = (*(u16 *)((u8 *)(arg0) + 0x18));
                        temp_s1_3 = (temp_s4 * 2) + &D_auto_80125FC0;
                        spD0[1] = angleSin(temp_s2_2) * (f32) *temp_s1_3;
                        temp_s6 = temp_s4 * 4;
                        temp_a0_6 = temp_s6 + &D_auto_80126028;
                        spD0[0] = angleCos(temp_s2_2) * (f32) *temp_s1_3;
                        switch ((*(s32 *)((u8 *)(temp_a0_6) + 0))) {
                        case 3:
                            effectKind0CSpawn(&spC0, temp_s2_2, (*(u8 *)((u8 *)(arg0) + 0x13)), 0x12, (s32) (*(s16 *)((u8 *)(&temp_s7->unitIds[temp_s4]) + 0x338)), 5, (s32) arg0, 0);
                            soundSetVolumeByNearestPlayer(9, (*(f32 *)&spC0), spC0.z);
                            var_v0_12 = randomNext();
                            var_v1_9 = *(s32 *)((u8 *)&D_auto_80126048 + temp_s6);
                            break;
                        case 0:

                        default:
                            effectSpawnRay((AreaBox *) &spC0, (s16 *) &spD0[0], (f32) *temp_s1_3, temp_s2_2, arg0, 0);
                            if (temp_s4 != 1) {
                                if (temp_s4 != 0) {
                                    var_a0_8 = 0x16;
                                    if (temp_s4 != 2) {

                                    } else {
                                        goto block_167;
                                    }
                                } else {
                                    var_a0_8 = 0x22;
                                    goto block_167;
                                }
                            } else {
                                var_a0_8 = 1;
block_167:
                                soundSetVolumeByNearestPlayer(var_a0_8, (*(f32 *)&spC0), spC0.z);
                            }
                            var_v0_12 = randomNext();
                            var_v1_9 = *(s32 *)((u8 *)&D_auto_80126048 + (temp_s4 * 4));
                            break;
                        }
                        if ((var_v0_12 % var_v1_9) == 0) {
                            (*(s32 *)((u8 *)(arg0) + 0x34)) = -1;
                        }
                        var_v0_2 = D_801B4AA8;
block_172:
                        (*(s32 *)((u8 *)(arg0) + 0x28)) = var_v0_2;
                    }
                }
            }
        }
    }
}

#include "game/contact_data.h"

/**
 * Report a hit on a kind 1B target by the kind of its sender.
 *
 * @behavior For hit senders, count down the hit points of the target. When they run out and the target is not
 * flagged, spawn the break effects, mark the target and credit the score of the target kind to the hitting player
 * on another team.
 */
void effectKind1BReportByKind(void *arg0, void *arg1, void *arg2, s32 *arg3) {
    s32 velocity[3];
    f32 point[3];
    PlayerRecord *temp_v0_3;
    s32 temp_a0;
    s32 temp_a1;
    s32 temp_v0;
    u16 temp_v0_2;

    temp_v0 = (*(s32 *)((u8 *)(arg1) + 8));
    switch (temp_v0) {
    case 2:
    case 12:
    case 22:
    case 34:
    case 44:
        *arg3 = 0;
        temp_v0_2 = (*(u16 *)((u8 *)(arg0) + 0x2C)) - (*(s32 *)((u8 *)(arg2) + 0x10));
        (*(u16 *)((u8 *)(arg0) + 0x2C)) = temp_v0_2;
        if (((temp_v0_2 << 0x10) <= 0) && !((*(u8 *)((u8 *)(arg0) + 0xC)) & 1)) {
            velocity[0] = (*(s32 *)((u8 *)(&D_80072CCC) + 0));
            velocity[1] = (*(s32 *)((u8 *)(&D_80072CCC) + 4));
            velocity[2] = (*(s32 *)((u8 *)(&D_80072CCC) + 8));
            point[1] = 0;
            point[0] = (*(f32 *)((u8 *)(arg0) + 0x20));
            point[2] = (*(f32 *)((u8 *)(arg0) + 0x1C));
            effectSpawnKind26((Vec3f *) &point[0], 5);
            effectSpawnKind08(&point[0], &velocity[0], 0, (*(u16 *)((u8 *)(arg0) + 0x18)), 0, 1.5f, D_80125FB0[((EffectKind1B *)arg0)->sizeIndex], 1, D_80126038[(*(s32 *)((u8 *)(arg0) + 0x14))], (s32) playerGetRecord((*(u16 *)((u8 *)(arg0) + 0x12)))->soundClass);
            (*(u8 *)((u8 *)(arg0) + 0xC)) = (u8) ((*(u8 *)((u8 *)(arg0) + 0xC)) | 1);
            temp_v0_3 = playerGetRecord((*(u16 *)((u8 *)(arg2) + 0x16)));
            if (temp_v0_3->team != (*(u8 *)((u8 *)(arg0) + 0xD))) {
                temp_a0 = (*(s32 *)((u8 *)(arg0) + 0x14));
                switch (temp_a0) {
                case 1:
                    playerRecordAddScore(temp_v0_3, 0x1F4);
                    return;
                case 0:
                    playerRecordAddScore(temp_v0_3, 0x64);
                    return;
                case 2:
                    playerRecordAddScore(temp_v0_3, 0x3E8);
                    return;
                case 3:
                    playerRecordAddScore(temp_v0_3, 0x9C4);
                    return;
                }
            }
        } else {
            temp_a1 = (*(s32 *)((u8 *)(arg1) + 8));
            if (temp_a1 != 0xC) {
                if (temp_a1 < 0xD) {
                    if (temp_a1 != 2) {
                        return;
                    }
                    goto block_21;
                }
                if (temp_a1 == 0x22) {
                    goto block_21;
                }
            } else {
block_21:
                if (((*(s32 *)((u8 *)(arg2) + 0x14)) != (*(s32 *)((u8 *)(arg0) + 0x10))) && ((*(s32 *)((u8 *)(arg0) + 0x34)) == -1)) {
                    (*(s32 *)((u8 *)(arg0) + 0x34)) = (s32) D_801B4AA8;
                    (*(s16 *)((u8 *)(arg0) + 0x38)) = (s16) ((*(u16 *)((u8 *)(arg2) + 0xC)) + 0x8000);
                    return;
                }
                return;
            }
        }
        break;
    case 6:
    case 37:
        *arg3 = 1;
        return;
    default:
        *arg3 = 0;
        break;
    }
}
#else
INCLUDE_ASM("span_1000", effectSpawnKind1B);
INCLUDE_ASM("span_1000", effectKind1BUpdate);
INCLUDE_ASM("span_1000", effectKind1BReportByKind);
#endif
void objectReportValues(EffectKind1B *object, s32 arg1, s32 arg2, PositionReport *report)
{
    report->valid = 1;
    report->x = object->point.x;
    report->z = object->point.z;
}
#include "shared/bt_span_1000_code_800f29f0.h"


/**
 * The heading that points against a ground offset, or 0 for no offset.
 * @param dx the offset along x
 * @param dz the offset along z
 * @return the heading in 1/65536 turns
 */
static inline s32 headingFromDelta(f32 dx, f32 dz) {
    if ((dx != 0.0f) | (dz != 0.0f)) {
        if (-dx < 0.0f) {
            return -angleFromRadiansLookup(-dz / sqrtf(dx * dx + dz * dz));
        }
        return angleFromRadiansLookup(-dz / sqrtf(dx * dx + dz * dz));
    }
    return 0;
}

/**
 * Throw the pieces of a turret away from what hit it.
 * @param effect the turret
 * @param dx the way to the hit along x
 * @param dz the way to the hit along z
 */
static inline void effectPlayImpact(EffectKind1B *effect, f32 dx, f32 dz) {
    f32 position[3];
    s32 angle = headingFromDelta(dx, dz);

    position[0] = effect->point.x;
    position[1] = 0.0f;
    position[2] = effect->point.z;
    effectSpawnModelDebris(D_auto_802D5A30[D_80125FB0[effect->sizeIndex]], position, 0,
                  effect->heading, 0, angle, playerGetRecord(effect->player)->soundClass);
}

/**
 * Damage a turret by a blast near it, the more the nearer, and blow it up when nothing is left of it.
 * @param effect the turret
 * @param unused not read
 * @param input the point of the blast
 * @param flags not read
 */
void effectKind1BApplyPointDamage(EffectKind1B *effect, s32 unused, s32 input, s32 flags) {
    PointZX *point = (PointZX *)input;
    f32 dx = point->x - effect->point.x;
    f32 dz = point->z - effect->point.z;
    f32 distance = sqrtf(dx * dx + dz * dz);
    s32 damage;

    if (distance > 4000.0f) {
        damage = 50;
    } else {
        damage = (s32)((1.0f - distance / 4000.0f) * 50.0f) + 50;
    }
    effect->remaining -= damage;
    if (effect->remaining <= 0) {
        effect->remaining = 0;
        effectPlayImpact(effect, dx, dz);
    }
}

/**
 * Damage a turret by a blast report, and blow it up when nothing is left of it.
 * @param effect the turret
 * @param unused not read
 * @param input the report
 */
void effectKind1BApplyImpact(EffectKind1B *effect, s32 unused, s32 input) {
    BlastReport *impact = (BlastReport *)input;

    effect->remaining -= impact->damage;
    if (effect->remaining <= 0) {
        effect->remaining = 0;
        effectPlayImpact(effect, impact->center.x - effect->point.x, impact->center.z - effect->point.z);
    }
}

void effectKind1BExplode(EffectKind1B *effect) {
    f32 position[3];
    Vec3f velocity = D_80072CCC;

    effect->remaining = 0;
    position[0] = effect->point.x;
    position[1] = 0.0f;
    position[2] = effect->point.z;
    effectSpawnKind26((Vec3f *)position, 5);
    effectSpawnKind08(position, &velocity, 0, effect->heading, 0, 1.5f,
                  D_80125FB0[effect->sizeIndex], 1, D_80126038[effect->sizeIndex],
                  playerGetRecord(effect->player)->soundClass);
    effect->state |= 0x11;
}

#include "shared/bt_span_1000_code_800a27d0.h"














#include "span_1000/code_800a27d0.h"


             /* extern */
   /* extern */





/* extern */

void effectKind1BReport(EffectKind1B *arg0, s32 arg1, u32 arg2, s32 arg3, PositionReport *arg4) {
    switch (arg2) {                                 /* irregular */
    case 0:
        effectKind1BReportByKind(arg0, arg1, arg3, arg4);
        return;
    case 2:
        arg4->valid = 1;
        arg4->x = arg0->point.x;
        arg4->z = arg0->point.z;
        return;
    case 3:
        effectKind1BApplyPointDamage(arg0, 0, arg3, 0);
        break;
        return;
    case 7:
        effectKind1BApplyImpact(arg0, arg1, arg3);
        return;
    }
}

INCLUDE_DATA("span_1000", D_800A2F48);
