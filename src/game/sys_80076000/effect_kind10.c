#include "ultra64.h"
#include "game/sys_80076000.h"
#include "game/mapped_calls.h"
#include "game/mapped_data.h"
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

/**
 * Create a wall that shots, blasts and heavy units break.
 * @param arg0 the map object
 * @param x the ground x
 * @param z the ground z
 * @param arg3 the lower x of its box
 * @param arg4 the upper x
 * @param arg5 the lower z
 * @param arg6 the upper z
 * @param arg7 the heading
 * @param arg8 nonzero when it explodes |
 */
void effectSpawnKind10(s32 arg0, s32 x, s32 z, s32 arg3, s32 arg4, s32 arg5, s32 arg6, s32 arg7, u8 arg8)
{
    EffectKind10 *effect;

    effect = effectAllocate(0, 0x10, 0x2C);
    if (effect != 0) {
        effect->position.x = x;
        effect->object = arg0;
        effect->position.z = z;
        effect->position.y = 30.0f;
        effect->ramsLeft = value80137900Get() == 0 ? 5 : 0;
        effect->broken = 0;
        effect->explosive = arg8;
        effect->record = spatialRecordInsert(effect, x, z, arg3, arg4, arg5, arg6, 0xF85F, (u16)arg7);
    }
}
/**
 * Blow the wall up in the middle of its box, with sparks when it holds explosives.
 * @param effect the wall |
 */
inline void effectKind10Explode(EffectKind10 *effect) {
    Vec3f center;
    PointZX corners[4];
    Vec3f point;
    s32 i;

    spatialIndexGetCorners(effect->record, corners);
    center.x = (corners[0].x + corners[2].x) / 2.0f;
    center.y = 30.0f;
    center.z = (corners[0].z + corners[2].z) / 2.0f;
    if (effect->explosive) {
        effectSpawnKind19(0x84, 0xFF, 0, 12, -1);
        for (i = 0; i < 4; i++) {
            point.x = center.x + randomFloatScaled(200.0f) - 100.0f;
            point.y = center.y;
            point.z = center.z + randomFloatScaled(200.0f) - 100.0f;
            effectSpawnColorSparks(&point);
        }
        effectSpawnKind26((Vec3f *)&center, 27);
    } else {
        effectSpawnKind26((Vec3f *)&center, 7);
    }
}
#include "game/contact_data.h"

/**
 * Swap the map object of the effect for its broken model.
 * @param effect the effect
 */
static inline void effectKind10BreakObject(EffectKind10 *effect) {
    SceneObject *object;

    effect->broken = 1;
    object = &sceneGet()->objects[effect->object];
    object->mode = 1;
    object->kind = 0x1C;
    object->model++;
    modeFlagsClear(effect->record, 0x5D);
}

/**
 * Break the wall when a shot hits it, or wear it down while a unit drives into it.
 * @param effect the wall
 * @param sender what touches it
 * @param hit the hit
 * @param reply where the answer goes |
 */
void effectKind10HandleContact(EffectKind10 *effect, EffectContact *sender, HitReport *hit, s32 *reply) {
    PointZX place;
    PointZX corners[4];
    CombatUnit *unit;
    f32 amount;
    s32 rams;
    s16 left;

    switch (sender->header.kind) {
    case 2:
    case 12:
    case 22:
    case 34:
    case 44:
        if (!effect->broken) {
            effectKind10BreakObject(effect);
            *reply = 6;
            if (sender->header.kind == 2 || sender->header.kind == 22 || sender->header.kind == 34) {
                spatialIndexGetCorners(effect->record, corners);
                effectKind10SpawnDebris(corners, 6, hit->heading, 15.0f, 100.0f, 2.0f, 15);
            }
            hit->position.y = 30.0f;
            if (effect->explosive) {
                effectKind10Explode(effect);
            } else {
                effectSpawnKind26(&hit->position, 7);
            }
            soundSetVolumeByNearestPlayer(0x13, effect->position.x, effect->position.z);
            place.x = effect->position.x;
            place.z = effect->position.z;
            effect->ramsLeft = 0;
        }
        break;
    case 0:
        if (!effect->broken) {
            if (effect->ramsLeft != 0) {
                unit = sender->unit;
                unit->pitchVelocity -= 3.0;
                if (effect->ramsLeft & 1) {
                    unit->rollVelocity -= 1.0f;
                } else {
                    unit->rollVelocity += 1.0f;
                }
                amount = unit->speed * 12.0f;
                rams = 1;
                if (amount > 1.0f) {
                    rams = amount;
                }
                if (unit->kind == 1) {
                    rams *= 3;
                }
                left = effect->ramsLeft - rams;
                if (left < 0) {
                    left = 0;
                }
                effect->ramsLeft = left;
                if (effect->ramsLeft == 0) {
                    modeFlagsClear(effect->record, 0x10);
                }
                *reply = 0;
            } else {
                PointZX edge[4];

                effectKind10BreakObject(effect);
                spatialIndexGetCorners(effect->record, edge);
                effectKind10SpawnDebris(edge, 6, hit->heading, 15.0f, 100.0f, 2.0f, 15);
                hit->position.y = 30.0f;
                effectKind10Explode(effect);
                soundSetVolumeByNearestPlayer(0x13, effect->position.x, effect->position.z);
                *reply = 5;
            }
        } else {
            *reply = 4;
        }
        break;
    default:
        *reply = 0;
        break;
    }
}
#include "game/sys_80076000.h"
#include "shared/bt_records.h"
#include "shared/bt_externs.h"

void effectReportValues(EffectKind10 *effect, s32 arg1, s32 arg2, PositionReport *report)
{
    if (effect->broken == 0) {
        report->valid = 1;
        report->x = effect->position.x;
        report->z = effect->position.z;
    }
}

void effectKind10OnHitA(EffectKind10 *effect, s32 unused1, PointZX *hit, s32 unused3) {
    Vec3f point;
    PointZX corners[4];
    f32 dz, dx, radius, spread;
    s32 i, angle, hasX, hasZ;
    SceneObject *object;

    if (!effect->broken) {
        effect->broken = 1;
        object = &sceneGet()->objects[effect->object];
        object->mode = 1;
        object->kind = 0x1C;
        object->model++;
        modeFlagsClear(effect->record, 0x5D);
        dx = hit->x - effect->position.x;
        hasX = 1;
        dz = hit->z - effect->position.z;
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
        if (effect->explosive != 0) {
            effectSpawnKind19(0x84, 0xFF, 0, 0xC, -1);
            i = 0;
            spread = 200.0f;
            radius = 100.0f;
            do {
                point.x = (effect->position.x + randomFloatScaled(spread)) - radius;
                point.y = effect->position.y;
                i += 1;
                point.z = (effect->position.z + randomFloatScaled(spread)) - radius;
                effectSpawnColorSparks(&point);
            } while (i < 4);
            effectSpawnKind26((Vec3f *)&effect->position.x, 0x1B);
            return;
        }
        spatialIndexGetCorners(effect->record, corners);
        effectKind10SpawnDebris(corners, 6, angle & 0xFFFF, 15.0f, 100.0f, 2.0f, 0xF);
    }
}

void effectKind10OnHitB(EffectKind10 *effect, s32 unused1, PointZX *hit) {
    Vec3f point;
    PointZX corners[4];
    f32 dz, dx, radius, spread;
    s32 i, angle, hasX, hasZ;
    SceneObject *object;

    if (!effect->broken) {
        effect->broken = 1;
        object = &sceneGet()->objects[effect->object];
        object->mode = 1;
        object->kind = 0x1C;
        object->model++;
        modeFlagsClear(effect->record, 0x5D);
        dx = hit->x - effect->position.x;
        hasX = 1;
        dz = hit->z - effect->position.z;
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
        if (effect->explosive != 0) {
            effectSpawnKind19(0x84, 0xFF, 0, 0xC, -1);
            i = 0;
            spread = 200.0f;
            radius = 100.0f;
            do {
                point.x = (effect->position.x + randomFloatScaled(spread)) - radius;
                point.y = effect->position.y;
                i += 1;
                point.z = (effect->position.z + randomFloatScaled(spread)) - radius;
                effectSpawnColorSparks(&point);
            } while (i < 4);
            effectSpawnKind26((Vec3f *)&effect->position.x, 0x1B);
            return;
        }
        spatialIndexGetCorners(effect->record, corners);
        effectKind10SpawnDebris(corners, 6, angle & 0xFFFF, 15.0f, 100.0f, 2.0f, 0xF);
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
        if (arg0->broken == 0) {
            arg4->valid = 1;
            arg4->x = arg0->position.x;
            arg4->z = arg0->position.z;
            return;
        }
        return;
    case 3:
        effectKind10OnHitA((EffectKind10 *)arg0, 0, (PointZX *)arg3, 0);
        return;
    case 7:
        effectKind10OnHitB((EffectKind10 *)arg0, arg1, (PointZX *)arg3);
        break;
    }
}

INCLUDE_ASM("span_1000", func_800ED8BC);
void effectSpawnKind26(Vec3f *position, s32 variant) {
    ScriptedEffect *effect;
    u32 r;

    if (variant == 0x1C) {
        variant = D_80138FBC;
        D_80138FBC = (variant + 1) % 13;
    }
    effect = effectAllocate(1, 0x26, 0x24);
    if (effect != 0) {
        effect->script = variant;
        effect->step = 0;
        r = (u32)value801257A0Get() >> 16;
        effect->startTime = r;
        effect->now = r;
        effect->elapsed = 0;
        effect->position = *position;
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
s32 objectAgeAtLeast(ScriptedEffect *arg0, u32 arg1) {
    return (u16) arg0->elapsed >= (u32) (arg1 >> 0x10);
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
