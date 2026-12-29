#include "ultra64.h"
#include "game/sys_80076000.h"
#include "game/mapped_calls.h"
#include "game/mapped_data.h"
#include "span_1000/code_800e9538.h"
#include "shared/bt_externs.h"
#include "span_1000/code_8008f4ec.h"
#include "shared/bt_span_1000_code_8008011c.h"
#include "shared/bt_span_1000_code_800f29f0.h"
#include "include_asm.h"

#include "shared/bt_player.h"
#include "shared/bt_span_1000_code_8008b1f0.h"

s32 effectSpawnShot(u32 kind, f32 *position, u16 volume, s8 player, s32 motion, u8 alternate) {
    ShotEffect *shot = effectAllocate(0, 0x1A, sizeof(ShotEffect));

    if (shot == NULL) {
        return -1;
    }
    shot->kind = kind;
    shot->position[0] = position[0];
    shot->position[1] = position[1];
    shot->position[2] = position[2];
    shot->heading = volume;
    shot->alternate = alternate;
    shot->state = player;
    shot->soundClass = playerGetRecord((u8)player)->soundClass;
    shot->motion = motion;
    D_803B8248[motion].owner = (s32)shot;
    if (alternate) {
        modeFlagsClear(motion, 0x94);
    }
    return 0;
}

#include "game/sys_80076000.h"
#include <ultra64.h>
void objectReleaseChild(Obj80137A3C *arg0, s32 *arg1) {
    s32 temp_a0;

    temp_a0 = arg0->unk20;
    if (temp_a0 != 0) {
        spatialRecordRemove(temp_a0);
    }
    *arg1 = 2;
}

s32 shotEffectSoundForKind(ShotEffect *object)
{
    switch (object->kind) {
    case 0:
        return D_802D5A5A;
    case 2:
        return D_802D5A8E;
    case 1:
        if (object->alternate) {
            return D_802D5AC0;
        }
        return D_802D5A76;
    }
    return 0;
}

#ifdef NON_MATCHING
void effectKind1ADraw(void *arg0) {
    struct {
        f32 sp20;
        s32 sp24;
        s32 sp28;
        u8 reserved2C[0x44];
    } local;
    s16 var_s2;
    s32 *var_a2;
    s32 *var_a3;
    s32 temp_v1;

    var_a3 = &local.sp28;
    var_a2 = &D_auto_80072AE0;
    do {
        (*(s32 *)((u8 *)(var_a3) + 0)) = (*(s32 *)((u8 *)(var_a2) + 0));
        (*(s32 *)((u8 *)(var_a3) + 4)) = (s32) (*(s32 *)((u8 *)(var_a2) + 4));
        (*(s32 *)((u8 *)(var_a3) + 8)) = (s32) (*(s32 *)((u8 *)(var_a2) + 8));
        (*(s32 *)((u8 *)(var_a3) + 0xC)) = (s32) (*(s32 *)((u8 *)(var_a2) + 0xC));
        var_a2 += 4;
        var_a3 += 4;
    } while (var_a2 != (&D_auto_80072AE0 + 0x40));
    *var_a3 = *var_a2;
    local.sp24 = (*(s32 *)((u8 *)(arg0) + 0x10));
    local.sp20 = (*(f32 *)((u8 *)(arg0) + 0x18));
    temp_v1 = (*(s32 *)((u8 *)(arg0) + 0xC));
    if (temp_v1 != 1) {
        if (temp_v1 != 0) {
            var_s2 = 0;
            if (temp_v1 != 2) {

            } else {
                var_s2 = D_802D5A8E;
            }
        } else {
            var_s2 = D_802D5A5A;
        }
    } else if ((*(u8 *)((u8 *)(arg0) + 0x25)) != 0) {
        var_s2 = D_802D5AC0;
    } else {
        var_s2 = D_802D5A76;
    }
    targetSetRotationBasis(&local.sp28, (*(s32 *)((u8 *)(arg0) + 0x10)), (*(f32 *)((u8 *)(arg0) + 0x14)), (*(f32 *)((u8 *)(arg0) + 0x18)), (s32) (*(u16 *)((u8 *)(arg0) + 0x1C)));
    sceneDrawModelIfSphereVisible(sceneGet(), (s32) var_s2, &local.sp28, NULL, 3, (s32) (*(u8 *)((u8 *)(arg0) + 0x26)), &local.sp20, D_80072B24);
}

static void shotRelease(ShotEffect *shot) {
    effectSpawnModelDebrisAt((s16)shotEffectSoundForKind(shot), shot->position, 0, shot->heading, 0, shot->soundClass, 0);
    effectMoveToFreeList(shot);
}

void effectDetonateByKind(ShotEffect *shot, s32 source, s32 unused, PositionReport *report) {
    EffectContact *sender = (EffectContact *)source;
    s32 *result = (s32 *)report;

    switch (sender->header.kind) {
    case 2:
    case 12:
    case 22:
    case 34:
    case 44:
        if (shot->alternate) {
            *result = 1;
        } else {
            shotRelease(shot);
            *result = 0;
        }
        return;
    case 0:
        if (shot->alternate) {
            *result = 4;
            return;
        }
        if (!unitIsState1(sender->unit) || sender->unit->kind != 1) {
            shotRelease(shot);
            *result = 5;
        }
        if (shot->kind == 1 && sender->unit->kind == 2) {
            shot->alternate = 1;
            modeFlagsClear(shot->motion, 0x14);
            *result = 5;
            return;
        }
        break;
    }
    *result = 0;
}
#else
INCLUDE_ASM("span_1000", effectKind1ADraw);
INCLUDE_ASM("span_1000", effectDetonateByKind);
#endif

#include "shared/bt_records.h"
#include "shared/bt_externs.h"

void objectReportPosition(ShotEffect *object, s32 arg1, s32 arg2, PositionReport *report)
{
    if (object->alternate == 0) {
        report->valid = 1;
        report->x = object->position[0];
        report->z = object->position[2];
    }
}
#ifdef NON_MATCHING
void effectDetonateSpawnDebris(ShotEffect *arg0, s32 arg1, s32 arg2, s32 arg3) {
    f32 temp_f12;
    f32 temp_f2;
    f32 temp_f2_2;
    f32 temp_f2_3;
    f32 temp_f4;
    f32 var_f0;
    f32 var_f0_2;
    s16 var_a0;
    s32 var_a1;
    s32 var_v0;
    s32 var_v1;
    u32 temp_v1;

    if (arg0->alternate == 0) {
        effectMoveToFreeList(arg0);
        temp_f4 = (*(f32 *)((u8 *)(arg2) + 4)) - arg0->position[0];
        var_v0 = 1;
        temp_f12 = (*(f32 *)((u8 *)(arg2) + 0)) - arg0->position[2];
        if (temp_f4 == 0.0f) {
            var_v0 = 0;
        }
        var_v1 = 1;
        if (temp_f12 == 0.0f) {
            var_v1 = 0;
        }
        var_a1 = 0;
        if ((var_v0 | var_v1) != 0) {
            temp_f2 = temp_f4 * temp_f4;
            if (-temp_f4 < 0.0f) {
                temp_f2_2 = temp_f2 + (temp_f12 * temp_f12);
                var_f0 = sqrtf(temp_f2_2);
                if (var_f0 != var_f0) {
                    var_f0 = sqrtf(temp_f2_2);
                }
                var_a1 = -angleFromRadiansLookup(-temp_f12 / var_f0);
            } else {
                temp_f2_3 = temp_f2 + (temp_f12 * temp_f12);
                var_f0_2 = sqrtf(temp_f2_3);
                if (var_f0_2 != var_f0_2) {
                    var_f0_2 = sqrtf(temp_f2_3);
                }
                var_a1 = angleFromRadiansLookup(-temp_f12 / var_f0_2);
            }
        }
        temp_v1 = arg0->kind;
        if (temp_v1 != 1) {
            if (temp_v1 != 0) {
                var_a0 = 0;
                if (temp_v1 != 2) {

                } else {
                    var_a0 = D_802D5A8E;
                }
            } else {
                var_a0 = D_802D5A5A;
            }
        } else if (arg0->alternate != 0) {
            var_a0 = D_802D5AC0;
        } else {
            var_a0 = D_802D5A76;
        }
        effectSpawnModelDebris(var_a0, arg0->position, 0, arg0->heading, 0, var_a1 & 0xFFFF, (s32) arg0->soundClass);
    }
}
#else
INCLUDE_ASM("span_1000", effectDetonateSpawnDebris);
#endif
#include "span_1000/code_8008f4ec.h"

void effectDetonateObject(ShotEffect *object) {
    s32 value;

    switch (object->kind) {
    case 0:
        value = D_802D5A5A;
        break;
    case 2:
        value = D_802D5A8E;
        break;
    case 1:
        if (object->alternate) {
            value = D_802D5AC0;
        } else {
            value = D_802D5A76;
        }
        break;
    default:
        value = 0;
        break;
    }
    effectSpawnModelDebrisAt(value, object->position, 0, object->heading, 0, object->soundClass, 0);
    effectMoveToFreeList(object);
}
#include "game/sys_80076000.h"
#include "span_1000/code_8008f4ec.h"
void effectShotReport(ShotEffect *effect, s32 arg1, u32 message, s32 arg3, PositionReport *report)
{
    s32 sound;

    switch (message) {
    case 0:
        effectDetonateByKind(effect, arg1, arg3, report);
        break;
    case 2:
        if (effect->alternate == 0) {
            report->valid = 1;
            report->x = effect->position[0];
            report->z = effect->position[2];
        }
        break;
    case 3:
        effectDetonateSpawnDebris(effect, 0, arg3, 0);
        break;
    case 4:
        switch (effect->kind) {
        case 0:
            sound = D_802D5A5A;
            break;
        case 2:
            sound = D_802D5A8E;
            break;
        case 1:
            if (effect->alternate != 0) {
                sound = D_802D5AC0;
            } else {
                sound = D_802D5A76;
            }
            break;
        default:
            sound = 0;
            break;
        }
        effectSpawnModelDebrisAt(sound, effect->position, 0, effect->heading, 0, effect->soundClass, 0);
        effectMoveToFreeList(effect);
        break;
    }
}

INCLUDE_DATA("span_1000", D_800A0CD4);
