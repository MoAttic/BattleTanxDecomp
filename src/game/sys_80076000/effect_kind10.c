#include "ultra64.h"
#include "game/sys_80076000.h"
#include "game/mapped_calls.h"
#include "game/mapped_data.h"
#include "span_1000/code_800e9538.h"
#include "shared/bt_span_1000_code_8008011c.h"
#include "span_1000/code_8008f4ec.h"
#include "shared/bt_span_1000_code_800f29f0.h"
#include "include_asm.h"
#include "shared/bt_span_1000_code_8008b1f0.h"

/**
 * Report a finished effect with result 2.
 *
 * @behavior Store 2 through the second argument and return 2. The first argument is not read.
 *
 * @param unused not read
 * @param out receives 2
 * @return 2
 */
int effectKind10FinishReturn2(void *unused, int *out) {
    *out = 2;
    return 2;
}

#include <ultra64.h>
#include "game/sys_80076000.h"
#include "span_1000/code_8008f4ec.h"
#include "shared/bt_records.h"
#include "shared/bt_externs.h"

void effectSpawnKind10(s32 arg0, s32 x, s32 z, s32 arg3, s32 arg4, s32 arg5, s32 arg6, s32 arg7, u8 arg8)
{
    Unknown800ECC1C *effect;

    effect = effectAllocate(0, 0x10, 0x2C);
    if (effect != 0) {
        effect->value0C = x;
        effect->value18 = arg0;
        effect->value14 = z;
        effect->value10 = D_800749F0;
        effect->value1A = value80137900Get() == 0 ? 5 : 0;
        effect->value1C = 0;
        effect->value24 = arg8;
        effect->value20 = spatialRecordInsert(effect, x, z, arg3, arg4, arg5, arg6, 0xF85F, (u16)arg7);
    }
}
void effectKind10Explode(Unknown800ECC1C *effect) {
    Unknown800F1DC4 center;
    Unknown80108E74Part1 corners[4];
    Unknown800F1DC4 point;
    f32 spread, radius;
    s32 i;

    spatialIndexGetCorners(effect->value20, corners);
    center.value00 = (corners[0].value04 + corners[2].value04) / D_800749F4;
    center.value04 = D_auto_800749F8;
    center.value08 = (corners[0].value00 + corners[2].value00) / D_800749F4;
    if (effect->value24) {
        effectSpawnKind19(0x84, 0xFF, 0, 12, -1);
        i = 0;
        spread = D_auto_800749FC;
        radius = D_auto_80074A00;
        do {
            point.value00 = center.value00 + randomFloatScaled(spread) - radius;
            point.value04 = center.value04;
            point.value08 = center.value08 + randomFloatScaled(spread) - radius;
            effectSpawnColorSparks(&point);
        } while (++i < 4);
        effectSpawnKind26((Unknown800ED8C0 *)&center, 27);
    } else {
        effectSpawnKind26((Unknown800ED8C0 *)&center, 7);
    }
}
#ifdef NON_MATCHING
#include "game/contact_data.h"

void effectKind10HandleContact(void *arg0, void *arg1, f32 *arg2, s32 *arg3) {
    f32 otherBounds[8];
    f32 bounds[8];
    f32 sp28;
    f32 sp48;
    s32 sp4C;
    f32 sp50;
    f32 sp78;
    s32 sp7C;
    f32 sp80;
    f32 sp88;
    s32 sp8C;
    f32 sp90;
    f32 spB8;
    s32 spBC;
    f32 spC0;
    f32 *var_a0;
    f32 temp_f20_2;
    f32 temp_f20_3;
    f32 temp_f24;
    f32 temp_f2;
    f32 temp_f2_2;
    f32 temp_f2_3;
    f32 var_f0;
    s16 temp_v1_3;
    s16 temp_v1_4;
    s32 temp_f20;
    s32 temp_f22;
    s32 var_a0_2;
    s32 var_a1;
    s32 var_a1_2;
    s32 var_s0;
    s32 var_s0_2;
    u32 temp_a1_2;
    u32 temp_v1;
    void *temp_a1;
    void *temp_a1_3;
    void *temp_v1_2;

    temp_v1 = (*(u32 *)((u8 *)(arg1) + 8));
    switch (temp_v1) {
    case 2:
    case 12:
    case 22:
    case 34:
    case 44:
        if ((*(u8 *)((u8 *)(arg0) + 0x1C)) == 0) {
            (*(u8 *)((u8 *)(arg0) + 0x1C)) = 1U;
            temp_a1 = sceneGet()->objects + ((*(s16 *)((u8 *)(arg0) + 0x18)) * 0x58);
            (*(s8 *)((u8 *)(temp_a1) + 1)) = 1;
            (*(s32 *)((u8 *)(temp_a1) + 4)) = 0x1C;
            (*(u16 *)((u8 *)(temp_a1) + 0x54)) = (u16) ((*(u16 *)((u8 *)(temp_a1) + 0x54)) + 1);
            modeFlagsClear((*(s32 *)((u8 *)(arg0) + 0x20)), 0x5D);
            *arg3 = 6;
            temp_a1_2 = (*(u32 *)((u8 *)(arg1) + 8));
            if ((((temp_a1_2 == 2) | (temp_a1_2 == 0x16)) != 0) || (temp_a1_2 == 0x22)) {
                spatialIndexGetCorners((*(s32 *)((u8 *)(arg0) + 0x20)), &sp28);
                effectKind10SpawnDebris(&sp28, 6, (*(u16 *)((u8 *)(arg2) + 0xC)), 15.0f, D_auto_80074ABC, D_auto_80074AC0, 0xF);
            }
            temp_f20 = D_auto_80074AC4;
            (*(s32 *)((u8 *)(arg2) + 4)) = temp_f20;
            var_a0 = arg2;
            if ((*(u8 *)((u8 *)(arg0) + 0x24)) != 0) {
                spatialIndexGetCorners((*(s32 *)((u8 *)(arg0) + 0x20)), &bounds[0]);
                sp4C = temp_f20;
                sp48 = (bounds[1] + bounds[5]) / D_auto_80074AC8;
                sp50 = (bounds[0] + bounds[4]) / D_auto_80074AC8;
                if ((*(u8 *)((u8 *)(arg0) + 0x24)) != 0) {
                    effectSpawnKind19(0x84, 0xFF, 0, 0xC, -1);
                    var_s0 = 0;
                    temp_f20_2 = D_auto_80074ACC;
                    do {
                        var_s0 += 1;
                        temp_f2 = (sp48 + randomFloatScaled(D_auto_80074AD0)) - temp_f20_2;
                        sp7C = sp4C;
                        sp78 = temp_f2;
                        sp80 = (sp50 + randomFloatScaled(D_auto_80074AD4)) - temp_f20_2;
                        effectSpawnColorSparks(&sp78);
                        var_a0 = &sp48;
                    } while (var_s0 < 4);
                    var_a1 = 0x1B;
                } else {
                    var_a0 = &sp48;
                    goto block_12;
                }
            } else {
block_12:
                var_a1 = 7;
            }
            effectSpawnKind26((Unknown800ED8C0 *) var_a0, var_a1);
            soundSetVolumeByNearestPlayer(0x13, (*(f32 *)((u8 *)(arg0) + 0xC)), (*(f32 *)((u8 *)(arg0) + 0x14)));
            (*(s16 *)((u8 *)(arg0) + 0x1A)) = 0;
            return;
        }
        return;
    case 0:
        if ((*(u8 *)((u8 *)(arg0) + 0x1C)) == 0) {
            if ((*(s16 *)((u8 *)(arg0) + 0x1A)) != 0) {
                temp_v1_2 = (*(void **)((u8 *)(arg1) + 0xC));
                (*(f32 *)((u8 *)(temp_v1_2) + 0x3D0)) = (f32) ((f64) (*(f32 *)((u8 *)(temp_v1_2) + 0x3D0)) - D_auto_80074AD8);
                if ((u16) (*(s16 *)((u8 *)(arg0) + 0x1A)) & 1) {
                    var_f0 = (*(f32 *)((u8 *)(temp_v1_2) + 0x3D4)) - D_auto_80074AE0;
                } else {
                    var_f0 = (*(f32 *)((u8 *)(temp_v1_2) + 0x3D4)) + D_auto_80074AE4;
                }
                (*(f32 *)((u8 *)(temp_v1_2) + 0x3D4)) = var_f0;
                temp_f2_2 = (*(f32 *)((u8 *)(temp_v1_2) + 0x3B4)) * D_auto_80074AE8;
                var_a0_2 = 1;
                if (D_auto_80074AEC < temp_f2_2) {
                    var_a0_2 = (s32) temp_f2_2;
                }
                if ((*(s32 *)((u8 *)(temp_v1_2) + 0x18)) == 1) {
                    var_a0_2 *= 3;
                }
                temp_v1_3 = (u16) (*(s16 *)((u8 *)(arg0) + 0x1A)) - var_a0_2;
                temp_v1_4 = temp_v1_3 & ((s32) ~temp_v1_3 >> 0x1F);
                (*(s16 *)((u8 *)(arg0) + 0x1A)) = temp_v1_4;
                if ((temp_v1_4 << 0x10) == 0) {
                    modeFlagsClear((*(s32 *)((u8 *)(arg0) + 0x20)), 0x10);
                    *arg3 = 0;
                    return;
                }
            default:
                *arg3 = 0;
            } else {
                (*(u8 *)((u8 *)(arg0) + 0x1C)) = 1U;
                temp_a1_3 = sceneGet()->objects + ((*(s16 *)((u8 *)(arg0) + 0x18)) * 0x58);
                (*(s8 *)((u8 *)(temp_a1_3) + 1)) = 1;
                (*(s32 *)((u8 *)(temp_a1_3) + 4)) = 0x1C;
                (*(u16 *)((u8 *)(temp_a1_3) + 0x54)) = (u16) ((*(u16 *)((u8 *)(temp_a1_3) + 0x54)) + 1);
                modeFlagsClear((*(s32 *)((u8 *)(arg0) + 0x20)), 0x5D);
                spatialIndexGetCorners((*(s32 *)((u8 *)(arg0) + 0x20)), &sp48);
                temp_f24 = D_auto_80074AF0;
                temp_f20_3 = D_auto_80074AF4;
                temp_f22 = D_auto_80074AF8;
                effectKind10SpawnDebris(&sp48, 6, (*(u16 *)((u8 *)(arg2) + 0xC)), 15.0f, temp_f24, temp_f20_3, 0xF);
                (*(s32 *)((u8 *)(arg2) + 4)) = temp_f22;
                spatialIndexGetCorners((*(s32 *)((u8 *)(arg0) + 0x20)), &otherBounds[0]);
                sp8C = temp_f22;
                sp88 = (otherBounds[1] + otherBounds[5]) / temp_f20_3;
                sp90 = (otherBounds[0] + otherBounds[4]) / temp_f20_3;
                if ((*(u8 *)((u8 *)(arg0) + 0x24)) != 0) {
                    effectSpawnKind19(0x84, 0xFF, 0, 0xC, -1);
                    var_s0_2 = 0;
                    do {
                        var_s0_2 += 1;
                        temp_f2_3 = (sp88 + randomFloatScaled(D_auto_80074AFC)) - temp_f24;
                        spBC = sp8C;
                        spB8 = temp_f2_3;
                        spC0 = (sp90 + randomFloatScaled(D_auto_80074B00)) - temp_f24;
                        effectSpawnColorSparks(&spB8);
                    } while (var_s0_2 < 4);
                    var_a1_2 = 0x1B;
                } else {
                    var_a1_2 = 7;
                }
                effectSpawnKind26((Unknown800ED8C0 *) &sp88, var_a1_2);
                soundSetVolumeByNearestPlayer(0x13, (*(f32 *)((u8 *)(arg0) + 0xC)), (*(f32 *)((u8 *)(arg0) + 0x14)));
                *arg3 = 5;
                return;
            }
        } else {
            *arg3 = 4;
            return;
        }
        break;
    }
}
#else
INCLUDE_ASM("span_1000", effectKind10HandleContact);
#endif
#include "game/sys_80076000.h"
#include "shared/bt_records.h"
#include "shared/bt_externs.h"

void effectReportValues(Unknown800ED358 *effect, s32 arg1, s32 arg2, Unknown800ED358Part1 *report)
{
    if (effect->value1C == 0) {
        report->value00 = 1;
        report->value08 = effect->value0C;
        report->value04 = effect->value14;
    }
}

void effectKind10OnHitA(Unknown800ECC1C *effect, s32 unused1, Unknown80108E74Part1 *hit, s32 unused3) {
    Unknown800F1DC4 point;
    Unknown80108E74Part1 corners[4];
    f32 dz, dx, radius, spread;
    s32 i, angle, hasX, hasZ;
    SceneObject *object;

    if (!effect->value1C) {
        effect->value1C = 1;
        object = &sceneGet()->objects[effect->value18];
        object->mode = 1;
        object->kind = 0x1C;
        object->model++;
        modeFlagsClear(effect->value20, 0x5D);
        dx = hit->value04 - effect->value0C;
        hasX = 1;
        dz = hit->value00 - effect->value14;
        if (dx == 0.0f) {
            hasX = 0;
        }
        hasZ = 1;
        if (dz == 0.0f) {
            hasZ = 0;
        }
        angle = 0;
        if ((hasX | hasZ) != 0) {
            if (-dx < 0.0f) {
                angle = -angleFromRadiansLookup(-dz / sqrtf(dx * dx + dz * dz));
            } else {
                angle = angleFromRadiansLookup(-dz / sqrtf(dx * dx + dz * dz));
            }
        }
        if (effect->value24 != 0) {
            effectSpawnKind19(0x84, 0xFF, 0, 0xC, -1);
            i = 0;
            spread = D_80074B04;
            radius = D_auto_80074B08;
            do {
                point.value00 = (effect->value0C + randomFloatScaled(spread)) - radius;
                point.value04 = effect->value10;
                i += 1;
                point.value08 = (effect->value14 + randomFloatScaled(spread)) - radius;
                effectSpawnColorSparks(&point);
            } while (i < 4);
            effectSpawnKind26((Unknown800ED8C0 *)&effect->value0C, 0x1B);
            return;
        }
        spatialIndexGetCorners(effect->value20, corners);
        effectKind10SpawnDebris(corners, 6, angle & 0xFFFF, 15.0f, D_auto_80074B0C, D_auto_80074B10, 0xF);
    }
}

void effectKind10OnHitB(Unknown800ECC1C *effect, s32 unused1, Unknown80108E74Part1 *hit) {
    Unknown800F1DC4 point;
    Unknown80108E74Part1 corners[4];
    f32 dz, dx, radius, spread;
    s32 i, angle, hasX, hasZ;
    SceneObject *object;

    if (!effect->value1C) {
        effect->value1C = 1;
        object = &sceneGet()->objects[effect->value18];
        object->mode = 1;
        object->kind = 0x1C;
        object->model++;
        modeFlagsClear(effect->value20, 0x5D);
        dx = hit->value04 - effect->value0C;
        hasX = 1;
        dz = hit->value00 - effect->value14;
        if (dx == 0.0f) {
            hasX = 0;
        }
        hasZ = 1;
        if (dz == 0.0f) {
            hasZ = 0;
        }
        angle = 0;
        if ((hasX | hasZ) != 0) {
            if (-dx < 0.0f) {
                angle = -angleFromRadiansLookup(-dz / sqrtf(dx * dx + dz * dz));
            } else {
                angle = angleFromRadiansLookup(-dz / sqrtf(dx * dx + dz * dz));
            }
        }
        if (effect->value24 != 0) {
            effectSpawnKind19(0x84, 0xFF, 0, 0xC, -1);
            i = 0;
            spread = D_80074B14;
            radius = D_auto_80074B18;
            do {
                point.value00 = (effect->value0C + randomFloatScaled(spread)) - radius;
                point.value04 = effect->value10;
                i += 1;
                point.value08 = (effect->value14 + randomFloatScaled(spread)) - radius;
                effectSpawnColorSparks(&point);
            } while (i < 4);
            effectSpawnKind26((Unknown800ED8C0 *)&effect->value0C, 0x1B);
            return;
        }
        spatialIndexGetCorners(effect->value20, corners);
        effectKind10SpawnDebris(corners, 6, angle & 0xFFFF, 15.0f, D_auto_80074B1C, D_auto_80074B20, 0xF);
    }
}
#include "shared/bt_span_1000_code_800a27d0.h"
#include "shared/bt_span_1000_code_800ec380.h"














#include "span_1000/code_800ec410.h"


             /* extern */
   /* extern */





/* extern */

void effectKind10Report(EffectKind10 *arg0, s32 arg1, u32 arg2, s32 arg3, PositionReport *arg4) {
    switch (arg2) {                                 /* irregular */
    case 0:
        effectKind10HandleContact(arg0, arg1, arg3, arg4);
        return;
    case 2:
        if (arg0->hidden == 0) {
            arg4->valid = 1;
            arg4->x = arg0->position.x;
            arg4->z = arg0->position.z;
            return;
        }
        return;
    case 3:
        effectKind10OnHitA((Unknown800ECC1C *)arg0, 0, (Unknown80108E74Part1 *)arg3, 0);
        return;
    case 7:
        effectKind10OnHitB((Unknown800ECC1C *)arg0, arg1, (Unknown80108E74Part1 *)arg3);
        break;
    }
}

INCLUDE_ASM("span_1000", func_800ED8BC);
void effectSpawnKind26(Unknown800ED8C0 *position, s32 variant) {
    Unknown800ED8C0Part1 *effect;
    u32 r;

    if (variant == 0x1C) {
        variant = D_80138FBC;
        D_80138FBC = (variant + 1) % 13;
    }
    effect = effectAllocate(1, 0x26, 0x24);
    if (effect != 0) {
        effect->value0C = variant;
        effect->value14 = 0;
        r = (u32)value801257A0Get() >> 16;
        effect->value0E = r;
        effect->value10 = r;
        effect->value12 = 0;
        effect->value18 = *position;
    }
}
#include "game/sys_80076000.h"
#include "shared/bt_span_1000_code_8008b1f0.h"







static inline s32 scriptHasStep(EffectScriptStep *script, s32 step) {
    EffectScriptStep *entry = &script[step];

    return entry->handler != 0;
}

void effectRunScript(ScriptedEffect *effect, s32 *status) {
    EffectScriptStep *script = D_80138F3C[effect->script];
    s32 step;
    s32 next;
    u32 now;
    EffectScriptStep *cur;

    now = (u32)value801257A0Get() >> 16;
    step = effect->step;
    effect->now = now;
    effect->elapsed = now - effect->startTime;
    if (scriptHasStep(script, step)) {
        do {
            cur = &script[(u8)step];
            if (cur->handler(effect, cur->a, cur->b) == 0) {
                break;
            }
            next = effect->step + 1;
            effect->step = next;
            step = next;
        } while (scriptHasStep(script, (u8)next));
        if (scriptHasStep(script, effect->step)) {
            return;
        }
    }
    *status = 2;
}

#include "game/sys_80076000.h"
s32 objectAgeAtLeast(Obj80137A3C *arg0, u32 arg1) {
    return (u16) arg0->unk12 >= (u32) (arg1 >> 0x10);
}

#include "game/sys_80076000.h"


s32 soundSetVolume100Return1(s32 arg0, s32 arg1) {
    soundPlaySlotWithVolume(soundPlayEffectSlot(arg1, 0), 0x64);
    return 1;
}

#include "shared/bt_span_1000_code_80091a60.h"
#include "game/mapped_data.h"

void pointInitLoop(SpatialRecord record) {
    f32 point[3];
    s32 i;

    point[1] = D_80074B30;
    i = 3;
    do {
        i--;
    } while (i >= 0);
}
