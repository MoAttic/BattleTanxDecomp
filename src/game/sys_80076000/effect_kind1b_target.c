#include "game/unit_actions.h"
#include "include_asm.h"
#include "shared/bt_span_1000_code_8008b1f0.h"

#include <ultra64.h>
#include "game/mapped_calls.h"
#include "game/mapped_data.h"
#include "game/sys_80076000.h"
#include "shared/bt_player.h"
extern Vec3f D_80072CCC;

#ifdef NON_MATCHING
#include "shared/bt_span_1000_code_8007a470.h"
#include "span_1000/code_80097038.h"

typedef struct Record800A1170A {
    u8 reserved00[0x1AE];
    u8 value1AE;
} Record800A1170A;

typedef struct Record800A1170B {
    u8 reserved00[0xD];
    u8 value0D;
    u8 reserved0E[0xE];
    f32 value1C;
    f32 value20;
    u8 reserved24[0xA];
    s16 value2E;
} Record800A1170B;

typedef struct Record800A1170C {
    u8 reserved00[0x1];
    u8 value01;
    u8 reserved02[0x22];
    f32 value24;
    u8 reserved28[0x4];
    f32 value2C;
} Record800A1170C;

void effectKind1BFindIdleTarget(void *arg0) {
    Record800A1170B *arg0Record = arg0;
    f32 temp_f0;
    f32 temp_f2;
    f32 temp_f2_2;
    f32 var_f20;
    s16 *temp_v0_2;
    s16 *var_s1;
    s16 var_s6;
    s32 temp_v0;
    s32 var_s2;
    s32 var_s3;
    Record800A1170C *temp_v0_3;

    var_f20 = D_80072C78;
    temp_v0 = playerGetCount();
    var_s6 = 0xFF;
    var_s3 = 0;
    if (temp_v0 > 0) {
        do {
            temp_v0_2 = playerGetRecord(var_s3 & 0xFFFF);
            if (((Record800A1170A *)temp_v0_2)->value1AE != arg0Record->value0D) {
                var_s2 = 0;
                var_s1 = temp_v0_2;
                do {
                    temp_v0_3 = unitGetRecord(*var_s1);
                    if (temp_v0_3->value01 == 0) {
                        var_s2 += 1;
                    } else {
                        var_s2 += 1;
                        if (unitIsIdleLongEnough(temp_v0_3) != 0) {
                            temp_f2 = temp_v0_3->value24 - arg0Record->value20;
                            temp_f0 = temp_v0_3->value2C - arg0Record->value1C;
                            temp_f2_2 = (temp_f2 * temp_f2) + (temp_f0 * temp_f0);
                            if (temp_f2_2 < var_f20) {
                                var_f20 = temp_f2_2;
                                var_s6 = *var_s1;
                            }
                        }
                    }
                    var_s1 += 1;
                } while (var_s2 < 5);
            }
            var_s3 += 1;
        } while ((var_s3 & 0xFFFF) < temp_v0);
    }
    if ((f32) (s32) ((f32) (viewDistance * viewDistance) * 0.92f) < var_f20) {
        arg0Record->value2E = 0xFF;
        return;
    }
    arg0Record->value2E = var_s6;
}
#else
INCLUDE_ASM("span_1000", effectKind1BFindIdleTarget);
#endif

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
    s8 value30;
    u8 sequence, value32, value33;
    s32 value34;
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
    effect->sequence = D_8012607C;
    D_8012607C = (D_8012607C + 1) % 16;
    effect->value32 = 0;
    base->value0D = owner;
    base->value10 = (u32)id >> 16;
    base->value12 = id;
    base->value14 = sizeIndex;
    base->point = *from;
    base->value18 = angle;
    base->value28 = 0;
    base->state = 0;
    effect->value33 = variant;
    effect->value30 = -1;
    base->remaining = D_auto_80126010[sizeIndex];
    effectKind1BFindIdleTarget(base);
    size = D_80126038[sizeIndex];
    low = size * D_auto_80072C8C;
    high = size * D_auto_80072C90;
    base->spatialHandle = spatialRecordInsert((s32)base, base->point.x, base->point.z,
                                        low, high, low, high, 0xD6, 0);
    if ((u8)flags) base->state |= 4;
    effect->value34 = -1;
    base->value0E = 0;
    return 0;
}

#include "game/effect_tables.h"
#include "shared/bt_span_1000_code_800f29f0.h"

void effectKind1BUpdate(void *arg0, s32 *arg1) {
    struct {
        QueryResult * sp28;
        u8 reserved2C[60];
        AreaBox sp68;
        u8 reserved6C[16];
        f32 sp7C;
        s32 sp80;
        u8 reserved84[4];
        f32 sp88;
        f32 sp8C;
        f32 sp90;
        u8 reserved94[4];
        f32 sp98;
        f32 sp9C;
        f32 spA0;
        f32 spA4;
        u32 spA8;
        u8 reservedAC[20];
        Vec3f spC0;
        u8 reservedC4[12];
        f32 spD0;
        f32 spD4;
        f32 spD8;
        f32 spDC;
        f32 spE0;
        u8 reservedE4[4];
        f32 spE8;
        f32 spEC;
        u8 tail[32];
    } local;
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
            temp_f0 = temp_f26 * D_80072C94;
            temp_f2 = (s32) temp_f0;
            temp_f2_2 = (s32) -temp_f0;
            areaBoxInit(&local.sp68, (s32) (*(f32 *)((u8 *)(arg0) + 0x20)), (s32) (*(f32 *)((u8 *)(arg0) + 0x1C)), temp_f2_2, temp_f2, temp_f2_2, temp_f2, 0U);
            if (!(spatialQueryBox(&local.sp68, 0x10, &local.sp28, &local.sp80) & 0xFF)) {
                (*(s32 *)((u8 *)(arg0) + 0x28)) = 0;
                (*(u8 *)((u8 *)(arg0) + 0xC)) = (u8) ((*(u8 *)((u8 *)(arg0) + 0xC)) & 0xF6);
                (*(u8 *)((u8 *)(arg0) + 0x30)) = 0xFFU;
                (*(u16 *)((u8 *)(arg0) + 0x2C)) = (u16) D_auto_80126010[(*(s32 *)((u8 *)(arg0) + 0x14))];
                effectKind1BFindIdleTarget(arg0);
                temp_f2_3 = (s32) (temp_f26 * D_auto_80072C98);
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
                var_v0_2 = D_801B4AA8 + (s32) ((temp_s7->resurrection / D_auto_80072C9C) * D_auto_80072CA0 * *(f32 *)((u8 *)&D_80126080 + (refCountGet((*(u8 *)((u8 *)(arg0) + 0xD))) * 4)));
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
            if (((*(u8 *)((u8 *)(temp_v0_3) + 1)) != 0) && (temp_f6 = (*(f32 *)((u8 *)(temp_v0_3) + 0x24)) - (*(f32 *)((u8 *)(arg0) + 0x20)), temp_f20 = (*(f32 *)((u8 *)(temp_v0_3) + 0x2C)) - (*(f32 *)((u8 *)(arg0) + 0x1C)), temp_f12 = (temp_f6 * temp_f6) + (temp_f20 * temp_f20), !(D_auto_80072CA4 < temp_f12))) {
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
                    if (!(D_auto_80072CA8 <= temp_f2_4)) {
                        var_v1_2 = (s32) temp_f2_4;
                        var_a0 = temp_a3 & 0xFFFF;
                    } else {
                        var_v1_2 = (s32) (temp_f2_4 - D_auto_80072CA8) | 0x80000000;
                        var_a0 = temp_a3 & 0xFFFF;
                    }
                    var_v0_4 = temp_a2_2 + var_a0;
                    if (var_a0 >= (u32) (var_v1_2 & 0xFFFF)) {
                        temp_f2_5 = D_801257B0 * (f32) *(s16 *)((u8 *)&D_auto_80125FC8 + (temp_s4 * 2));
                        if (D_auto_80072CAC <= temp_f2_5) {
                            var_v0_5 = ((s32) (temp_f2_5 - D_auto_80072CAC) | 0x80000000) & 0xFFFF;
                        } else {
                            var_v0_5 = (s32) temp_f2_5 & 0xFFFF;
                        }
                        var_v0_4 = temp_a2_2 + var_v0_5;
                    }
                } else {
                    temp_f2_6 = D_801257B0 * (f32) *(s16 *)((u8 *)&D_auto_80125FC8 + temp_v0_4);
                    temp_a3_2 = temp_a0_2 & 0xFFFF;
                    if (!(D_auto_80072CB0 <= temp_f2_6)) {
                        var_v1_3 = (s32) temp_f2_6;
                        var_a0_2 = temp_a2 & 0xFFFF;
                    } else {
                        var_v1_3 = (s32) (temp_f2_6 - D_auto_80072CB0) | 0x80000000;
                        var_a0_2 = temp_a2 & 0xFFFF;
                    }
                    var_v0_4 = temp_a3_2 - var_a0_2;
                    if (var_a0_2 >= (u32) (var_v1_3 & 0xFFFF)) {
                        temp_f2_7 = D_801257B0 * (f32) *(s16 *)((u8 *)&D_auto_80125FC8 + (temp_s4 * 2));
                        if (D_auto_80072CB4 <= temp_f2_7) {
                            var_v0_6 = ((s32) (temp_f2_7 - D_auto_80072CB4) | 0x80000000) & 0xFFFF;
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
                        var_f0_2 = temp_f20_2 * D_auto_80072CB8;
                    }
                    temp_f20_3 = (f64) (*(s32 *)((u8 *)(arg0) + 0x28));
                    temp_f24 = (f64) D_801B4AA8;
                    temp_f22 = (f64) var_f0_2;
                    if ((*(u8 *)((u8 *)(arg0) + 0xC)) & 4) {
                        var_a3 = &local.sp28;
                        if (!((temp_f20_3 + (temp_f22 * (f64) *(f32 *)((u8 *)&D_80126080 + (refCountGet((*(u8 *)((u8 *)(arg0) + 0xD))) * 4)))) < temp_f24)) {
                            return;
                        }
                        goto block_61;
                    }
                    var_a3 = &local.sp28;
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
                            targetSetRotationBasis(&local.sp28, (*(s32 *)((u8 *)(arg0) + 0x20)), 0, (*(s32 *)((u8 *)(arg0) + 0x1C)), (u16) (s32) (*(u16 *)((u8 *)(arg0) + 0x18)));
                            temp_v0_5 = temp_s4 * 0xC;
                            local.sp88 = *(s32 *)((u8 *)&D_auto_80125FD0 + temp_v0_5);
                            local.sp8C = *(s32 *)((u8 *)&D_auto_80125FD4 + temp_v0_5);
                            local.sp90 = *(s32 *)((u8 *)&D_80125FD8 + temp_v0_5);
                            temp_f4 = local.sp88 * temp_f26;
                            local.sp88 = temp_f4;
                            local.sp8C *= temp_f26;
                            local.sp90 *= temp_f26;
                            if ((*(u8 *)((u8 *)(arg0) + 0xC)) & 2) {
                                local.sp88 = -temp_f4;
                            }
                            (*(u8 *)((u8 *)(arg0) + 0xC)) = (u8) ((*(u8 *)((u8 *)(arg0) + 0xC)) ^ 2);
                            matrixTransformPoint((f32 (*)[4]) &local.sp28, (Vec3f *) &local.sp88, (Vec3f *) &local.sp68);
                            local.sp9C = *(f32 *)&local.sp68;
                            local.sp98 = (f32) local.sp68.values[4];
                            local.spA4 = (*(f32 *)((u8 *)(temp_v0_3) + 0x24));
                            local.spA0 = (*(f32 *)((u8 *)(temp_v0_3) + 0x2C));
                            if (spatialRayCast(&local.sp98, &local.spA0, 4, &local.spA8, -1) == 0) {
                                (*(u8 *)((u8 *)(arg0) + 0x32)) = 0U;
                            } else if (local.spA8 < 3U) {
                                (*(u8 *)((u8 *)(arg0) + 0x32)) = 0U;
                            } else {
                                temp_a0_3 = (*(s32 *)((u8 *)(local.spA8) + 8));
                                if ((temp_a0_3 != 0) || ((*(void **)((u8 *)(local.spA8) + 0xC)) != temp_v0_3)) {
                                    if (temp_a0_3 != 0x17) {
                                        (*(u8 *)((u8 *)(arg0) + 0x32)) = 0U;
                                    } else if ((*(s32 *)((u8 *)((*(void **)((u8 *)(local.spA8) + 0xC))) + 0xC)) != temp_v0_3) {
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
                            targetSetRotationBasis(&local.sp28, (*(s32 *)((u8 *)(arg0) + 0x20)), 0, (*(s32 *)((u8 *)(arg0) + 0x1C)), (u16) (s32) (*(u16 *)((u8 *)(arg0) + 0x18)));
                            temp_v0_6 = temp_s4 * 0xC;
                            local.sp88 = *(s32 *)((u8 *)&D_auto_80125FD0 + temp_v0_6);
                            local.sp8C = *(s32 *)((u8 *)&D_auto_80125FD4 + temp_v0_6);
                            local.sp90 = *(s32 *)((u8 *)&D_80125FD8 + temp_v0_6);
                            temp_f4_2 = local.sp88 * temp_f26;
                            local.sp88 = temp_f4_2;
                            local.sp8C *= temp_f26;
                            local.sp90 *= temp_f26;
                            if ((*(u8 *)((u8 *)(arg0) + 0xC)) & 2) {
                                local.sp88 = -temp_f4_2;
                            }
                            (*(u8 *)((u8 *)(arg0) + 0xC)) = (u8) ((*(u8 *)((u8 *)(arg0) + 0xC)) ^ 2);
                            matrixTransformPoint((f32 (*)[4]) &local.sp28, (Vec3f *) &local.sp88, (Vec3f *) &local.sp68);
                            local.sp9C = *(f32 *)&local.sp68;
                            local.sp98 = (f32) local.sp68.values[4];
                            local.spA4 = (*(f32 *)((u8 *)(temp_v0_3) + 0x24));
                            local.spA0 = (*(f32 *)((u8 *)(temp_v0_3) + 0x2C));
block_85:
                            if ((*(u8 *)((u8 *)(arg0) + 0x32)) != 0) {
                                objectSetLinkIfEmpty(temp_v0_3, arg0);
                                var_v0_7 = 1;
                                if ((u32) (temp_s2 & 0xFFFF) < 0x200U) {
                                    temp_f6_2 = (*(f32 *)((u8 *)(temp_v0_3) + 0x24)) - (*(f32 *)&local.sp68);
                                    temp_f20_4 = (*(f32 *)((u8 *)(temp_v0_3) + 0x2C)) - (*(f32 *)&local.sp68.values[4]);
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
                                local.sp7C = angleSin(var_s3) * (f32) *temp_s1;
                                temp_a0_4 = (temp_s4 * 4) + &D_auto_80126028;
                                local.sp68.values[8] = angleCos(var_s3) * (f32) *temp_s1;
                                switch ((*(s32 *)((u8 *)(temp_a0_4) + 0))) {
                                case 3:
                                    effectKind0CSpawn(&local.sp68, var_s3, (*(u8 *)((u8 *)(arg0) + 0x13)), 0x12, (s32) (*(s16 *)((u8 *)(&temp_s7->unitIds[temp_s4]) + 0x338)), 5, (s32) arg0, 0);
                                    var_a0_3 = 9;
block_111:
                                    soundSetVolumeByNearestPlayer(var_a0_3, (*(f32 *)&local.sp68), (*(f32 *)&local.sp68.values[4]));
                                    break;
                                case 0:

                                default:
                                    effectSpawnRay(&local.sp68, &local.sp68.values[8], (f32) *temp_s1, var_s3, arg0, 0);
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
                    if (!(D_auto_80072CBC <= temp_f2_9)) {
                        var_v1_6 = (s32) temp_f2_9;
                        var_a0_5 = temp_a2_3 & 0xFFFF;
                    } else {
                        var_v1_6 = (s32) (temp_f2_9 - D_auto_80072CBC) | 0x80000000;
                        var_a0_5 = temp_a2_3 & 0xFFFF;
                    }
                    var_v0_9 = temp_a1_2 + var_a0_5;
                    if (var_a0_5 >= (u32) (var_v1_6 & 0xFFFF)) {
                        temp_f2_10 = D_801257B0 * (f32) *(s16 *)((u8 *)&D_auto_80125FC8 + (temp_s4 * 2));
                        if (D_auto_80072CC0 <= temp_f2_10) {
                            var_v0_10 = ((s32) (temp_f2_10 - D_auto_80072CC0) | 0x80000000) & 0xFFFF;
                        } else {
                            var_v0_10 = (s32) temp_f2_10 & 0xFFFF;
                        }
                        var_v0_9 = temp_a1_2 + var_v0_10;
                    }
                } else {
                    temp_f2_11 = D_801257B0 * (f32) *(s16 *)((u8 *)&D_auto_80125FC8 + temp_v0_8);
                    temp_a2_4 = temp_a0_5 & 0xFFFF;
                    if (!(D_auto_80072CC4 <= temp_f2_11)) {
                        var_v1_7 = (s32) temp_f2_11;
                        var_a0_6 = temp_a1 & 0xFFFF;
                    } else {
                        var_v1_7 = (s32) (temp_f2_11 - D_auto_80072CC4) | 0x80000000;
                        var_a0_6 = temp_a1 & 0xFFFF;
                    }
                    var_v0_9 = temp_a2_4 - var_a0_6;
                    if (var_a0_6 >= (u32) (var_v1_7 & 0xFFFF)) {
                        temp_f2_12 = D_801257B0 * (f32) *(s16 *)((u8 *)&D_auto_80125FC8 + (temp_s4 * 2));
                        if (D_auto_80072CC8 <= temp_f2_12) {
                            var_v0_11 = ((s32) (temp_f2_12 - D_auto_80072CC8) | 0x80000000) & 0xFFFF;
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
                        var_a3_2 = &local.sp68.values[8];
                        if ((temp_f20_5 + temp_f22_2) < temp_f24_2) {
                            goto block_151;
                        }
                    } else {
                        var_a3_2 = &local.sp68.values[8];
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
                        targetSetRotationBasis(&local.sp68.values[8], (*(s32 *)((u8 *)(arg0) + 0x20)), 0, (*(s32 *)((u8 *)(arg0) + 0x1C)), (u16) (s32) (*(u16 *)((u8 *)(arg0) + 0x18)));
                        temp_v0_10 = temp_s4 * 0xC;
                        local.spD8 = *(s32 *)((u8 *)&D_auto_80125FD0 + temp_v0_10);
                        local.spDC = *(s32 *)((u8 *)&D_auto_80125FD4 + temp_v0_10);
                        local.spE0 = *(s32 *)((u8 *)&D_80125FD8 + temp_v0_10);
                        temp_f4_3 = local.spD8 * temp_f26;
                        local.spD8 = temp_f4_3;
                        local.spDC *= temp_f26;
                        local.spE0 *= temp_f26;
                        if ((*(u8 *)((u8 *)(arg0) + 0xC)) & 2) {
                            local.spD8 = -temp_f4_3;
                        }
                        (*(u8 *)((u8 *)(arg0) + 0xC)) = (u8) ((*(u8 *)((u8 *)(arg0) + 0xC)) ^ 2);
                        matrixTransformPoint((f32 (*)[4]) &local.sp68.values[8], (Vec3f *) &local.spD8, &local.spC0);
                        local.spEC = local.spC0.x;
                        local.spE8 = local.spC0.z;
                        temp_s2_2 = (*(u16 *)((u8 *)(arg0) + 0x18));
                        temp_s1_3 = (temp_s4 * 2) + &D_auto_80125FC0;
                        local.spD4 = angleSin(temp_s2_2) * (f32) *temp_s1_3;
                        temp_s6 = temp_s4 * 4;
                        temp_a0_6 = temp_s6 + &D_auto_80126028;
                        local.spD0 = angleCos(temp_s2_2) * (f32) *temp_s1_3;
                        switch ((*(s32 *)((u8 *)(temp_a0_6) + 0))) {
                        case 3:
                            effectKind0CSpawn(&local.spC0, temp_s2_2, (*(u8 *)((u8 *)(arg0) + 0x13)), 0x12, (s32) (*(s16 *)((u8 *)(&temp_s7->unitIds[temp_s4]) + 0x338)), 5, (s32) arg0, 0);
                            soundSetVolumeByNearestPlayer(9, (*(f32 *)&local.spC0), local.spC0.z);
                            var_v0_12 = randomNext();
                            var_v1_9 = *(s32 *)((u8 *)&D_auto_80126048 + temp_s6);
                            break;
                        case 0:

                        default:
                            effectSpawnRay((AreaBox *) &local.spC0, (s16 *) &local.spD0, (f32) *temp_s1_3, temp_s2_2, arg0, 0);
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
                                soundSetVolumeByNearestPlayer(var_a0_8, (*(f32 *)&local.spC0), local.spC0.z);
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
            effectSpawnKind26((Unknown800ED8C0 *) &point[0], 5);
            effectSpawnKind08(&point[0], &velocity[0], 0, (*(u16 *)((u8 *)(arg0) + 0x18)), 0, D_auto_80072D84, D_80125FB0[((EffectKind1B *)arg0)->value14], 1, D_80126038[(*(s32 *)((u8 *)(arg0) + 0x14))], (s32) playerGetRecord((*(u16 *)((u8 *)(arg0) + 0x12)))->soundClass);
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
void objectReportValues(Unknown800A2A28 *object, s32 arg1, s32 arg2, Unknown800A2A28Part1 *report)
{
    report->value00 = 1;
    report->value08 = object->value20;
    report->value04 = object->value1C;
}
#ifdef NON_MATCHING
#include "shared/bt_span_1000_code_800f29f0.h"


typedef struct EffectImpact {
    PointZX point;
    s32 amount;
} EffectImpact;

static void effectPlayImpact(EffectKind1B *effect, f32 dx, f32 dz) {
    f32 position[3];
    u16 angle = 0;

    if (dx != 0.0f || dz != 0.0f) {
        angle = angleFromRadiansLookup(-dz / sqrtf(dx * dx + dz * dz));
        if (dx > 0.0f) {
            angle = -angle;
        }
    }
    position[0] = effect->point.x;
    position[1] = 0.0f;
    position[2] = effect->point.z;
    effectSpawnModelDebris(D_auto_802D5A30[D_80125FB0[effect->value14]], position, 0,
                  effect->value18, 0, angle, playerGetRecord(effect->value12)->soundClass);
}

void effectKind1BApplyPointDamage(EffectKind1B *effect, s32 unused, s32 input, s32 flags) {
    PointZX *point = (PointZX *)input;
    f32 dx = point->x - effect->point.x;
    f32 dz = point->z - effect->point.z;
    f32 distance = sqrtf(dx * dx + dz * dz);
    s32 damage = 50;

    if (distance <= D_80072D88) {
        damage += (s32)((D_auto_80072D8C - distance / D_80072D88) * D_auto_80072D90);
    }
    effect->remaining -= damage;
    if (effect->remaining <= 0) {
        effect->remaining = 0;
        effectPlayImpact(effect, dx, dz);
    }
}

void effectKind1BApplyImpact(EffectKind1B *effect, s32 unused, s32 input) {
    EffectImpact *impact = (EffectImpact *)input;

    effect->remaining -= impact->amount;
    if (effect->remaining <= 0) {
        effect->remaining = 0;
        effectPlayImpact(effect, impact->point.x - effect->point.x, impact->point.z - effect->point.z);
    }
}
#else
INCLUDE_ASM("span_1000", effectKind1BApplyPointDamage);
INCLUDE_ASM("span_1000", effectKind1BApplyImpact);
#endif

void effectKind1BExplode(EffectKind1B *effect) {
    f32 position[3];
    Vec3f velocity = D_80072CCC;

    effect->remaining = 0;
    position[0] = effect->point.x;
    position[1] = 0.0f;
    position[2] = effect->point.z;
    effectSpawnKind26((Unknown800ED8C0 *)position, 5);
    effectSpawnKind08(position, &velocity, 0, effect->value18, 0, D_80072D94,
                  D_80125FB0[effect->value14], 1, D_80126038[effect->value14],
                  playerGetRecord(effect->value12)->soundClass);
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
