#include "game/unit_actions.h"
#include "game/scene_records.h"
#include "ultra64.h"
#include "game/sys_80076000.h"
#include "game/mapped_calls.h"
#include "game/mapped_data.h"
#include "span_1000/code_800e9538.h"
#include "shared/bt_externs.h"
#include "include_asm.h"

#ifdef NON_MATCHING
#include "game/vehicle_data.h"
s32 *controllerReadMirrored(u8);
s32 controllerButtonsAllHeld(u8);
s32 aiComputeUnitInput(void *, f32 *);
s32 unitIsState2(void *);

void effectKind00Update(void *arg0, s32 *arg1) {
    struct {
        s32 sp10;
        u8 reserved14[12];
        f32 sp20;
        f32 sp24;
        f32 sp28;
        s8 sp2C;
        s8 sp2D;
        s8 sp2E;
        s8 sp2F;
        s8 sp30;
        s8 sp31;
        u8 tail[32];
    } local;
    s32 *temp_v0;
    s32 *var_s0;
    PlayerRecord *temp_v0_2;
    f32 var_f0;
    f32 var_f0_2;
    f32 var_f0_3;
    f32 var_f0_4;
    f32 var_f0_5;
    f32 var_f0_6;
    f32 var_f2;
    f32 var_f2_2;
    f32 var_f2_3;
    f32 var_f2_4;
    f32 var_f2_5;
    s32 temp_a0_4;
    s32 temp_a0_5;
    s32 temp_a0_6;
    s32 temp_a0_7;
    s32 temp_a0_8;
    s32 temp_a0_9;
    s32 temp_v1;
    s32 temp_v1_2;
    s8 temp_v0_10;
    s8 temp_v0_11;
    s8 temp_v0_12;
    s8 temp_v0_3;
    s8 temp_v0_4;
    s8 temp_v0_5;
    s8 temp_v0_6;
    s8 temp_v0_7;
    s8 temp_v0_8;
    s8 temp_v0_9;
    s8 var_a0;
    u32 temp_v1_3;
    u32 temp_v1_4;
    u32 temp_v1_5;
    u32 temp_v1_6;
    u32 temp_v1_7;
    u8 temp_s3;
    u8 var_a2;
    void *temp_a0;
    void *temp_a0_2;
    void *temp_a0_3;
    void *temp_s1;

    temp_a0 = (*(void **)((u8 *)(arg0) + 0xC));
    var_s0 = &local.sp10;
    if ((*(u8 *)((u8 *)(temp_a0) + 1)) != 0) {
        if ((*(u8 *)((u8 *)(arg0) + 0x11)) != 0) {
            unitUpdateDriveDemo((*(void **)((u8 *)(arg0) + 0xC)), tableEntryOrNull8033B61C((s32) (*(u16 *)((u8 *)(arg0) + 0x12))));
        } else if (unitIsState2(temp_a0) != 0) {
            aiComputeUnitInput((*(void **)((u8 *)(arg0) + 0xC)), &local.sp20);
            temp_a0_2 = (*(void **)((u8 *)(arg0) + 0xC));
            if ((*(s32 *)((u8 *)(temp_a0_2) + 0x18)) == 1) {
                var_a2 = 1;
                goto block_173;
            }
            var_a2 = 0;
            if ((*(u16 *)((u8 *)(temp_a0_2) + 0x14)) & 4) {
                unitUpdateDriveAuto(temp_a0_2, &local.sp20);
            } else {
                goto block_173;
            }
        } else {
            temp_s1 = playerGetRecord((u16) (*(u8 *)((u8 *)((*(void **)((u8 *)(arg0) + 0xC))) + 4))) + 0x1C0;
            temp_a0_3 = (*(void **)((u8 *)(arg0) + 0xC));
            temp_s3 = playerGetRecord((u16) (*(u8 *)((u8 *)((*(void **)((u8 *)(arg0) + 0xC))) + 4)))->locked;
            if ((*(u8 *)((u8 *)(temp_a0_3) + 3)) == 0) {
                goto block_18;
            }
            if (playerGetRecord((u16) (*(u8 *)((u8 *)(temp_a0_3) + 4)))->value0F0 != 0) {
                temp_v0 = controllerReadMirrored((*(u8 *)((u8 *)((*(void **)((u8 *)(arg0) + 0xC))) + 4)));
                var_s0 = temp_v0;
                temp_a0_4 = (*(s32 *)((u8 *)(temp_v0) + 4));
                if (((temp_a0_4 & 0x300) == 0x300) && ((*(s32 *)((u8 *)(var_s0) + 8)) & 0x800) && (temp_a0_4 & 0x400) && (controllerButtonsAllHeld((*(u8 *)((u8 *)((*(void **)((u8 *)(arg0) + 0xC))) + 4))) & 0xFFFF)) {
                    unitSpawnDebrisByType((*(void **)((u8 *)(arg0) + 0xC)));
                    unitHandleKilled((*(void **)((u8 *)(arg0) + 0xC)), -1, 0);
                    temp_v0_2 = playerGetRecord((u16) (*(u8 *)((u8 *)((*(void **)((u8 *)(arg0) + 0xC))) + 4)));
                    temp_v0_2->value023 |= 4;
                    if (gameGetCurrentState()->unk0 == 9U) {
                        playerAdjustTeamCounter((*(u8 *)((u8 *)((*(void **)((u8 *)(arg0) + 0xC))) + 4)), -1);
                    }
                }
            } else {
block_18:
                bzero(var_s0, 0x10);
            }
            if (D_80134E68 != 0) {
                temp_v1 = (*(s32 *)((u8 *)(var_s0) + 4));
                var_a0 = 0;
                if ((temp_v1 & 0x2000) || (temp_v1 & (*(s32 *)((u8 *)(temp_s1) + 4))) || (temp_v1 & (*(s32 *)((u8 *)(temp_s1) + 8)))) {
                    var_a0 = 1;
                }
                local.sp2C = var_a0;
                temp_v1_2 = (*(s32 *)((u8 *)(var_s0) + 8));
                if (!(temp_v1_2 & 0x2000) && !(temp_v1_2 & (*(s32 *)((u8 *)(temp_s1) + 4)))) {
                    if (!(temp_v1_2 & (*(s32 *)((u8 *)(temp_s1) + 8)))) {
                        local.sp2D = 0;
                    } else {
                        goto block_29;
                    }
                } else {
block_29:
                    local.sp2D = 1;
                }
            } else {
                local.sp2C = ((*(s32 *)((u8 *)(var_s0) + 4)) & (*(s32 *)((u8 *)(temp_s1) + 0))) != 0;
                local.sp2D = ((*(s32 *)((u8 *)(var_s0) + 8)) & (*(s32 *)((u8 *)(temp_s1) + 0))) != 0;
            }
            local.sp2E = ((*(s32 *)((u8 *)(var_s0) + 4)) & (*(s32 *)((u8 *)(temp_s1) + 4))) != 0;
            local.sp2F = ((*(s32 *)((u8 *)(var_s0) + 8)) & (*(s32 *)((u8 *)(temp_s1) + 4))) != 0;
            if ((*(u16 *)((u8 *)((*(void **)((u8 *)(arg0) + 0xC))) + 0x14)) & 4) {
                temp_v1_3 = (*(u32 *)((u8 *)(temp_s1) + 0x30));
                switch (temp_v1_3) {
                case 0x200000:
                    temp_v0_3 = (*(s8 *)((u8 *)(var_s0) + 0));
                    if (temp_v0_3 < 0) {
                        if (D_auto_800728B8 < (f64) -temp_v0_3) {
                            goto block_45;
                        }
                        goto block_54;
                    }
                    if (D_800728B0 < (f64) temp_v0_3) {
block_45:
                        local.sp24 = (f32) (*(s8 *)((u8 *)(var_s0) + 0));
                    } else {
                    case 0x100000:
block_54:
                        local.sp24 = 0.0f;
                    }
                    break;
                case 0x400000:
                    temp_v0_4 = (*(s8 *)((u8 *)(var_s0) + 1));
                    if (temp_v0_4 < 0) {
                        if (D_auto_800728C8 < (f64) -temp_v0_4) {
                            goto block_53;
                        }
                        goto block_54;
                    }
                    if (D_auto_800728C0 < (f64) temp_v0_4) {
block_53:
                        local.sp24 = (f32) (*(s8 *)((u8 *)(var_s0) + 1));
                    } else {
                        goto block_54;
                    }
                    break;
                default:
                    temp_a0_5 = (*(s32 *)((u8 *)(var_s0) + 4));
                    var_f2 = 0.0f;
                    if (temp_a0_5 & temp_v1_3) {
                        var_f2 = D_auto_800728D0;
                    }
                    var_f0 = var_f2;
                    if (temp_a0_5 & (*(s32 *)((u8 *)(temp_s1) + 0x34))) {
                        var_f0 = var_f2 - D_auto_800728D4;
                    }
                    local.sp24 = var_f0;
                    break;
                }
                temp_v1_4 = (*(u32 *)((u8 *)(temp_s1) + 0x38));
                switch (temp_v1_4) {
                case 0x200000:
                    temp_v0_5 = (*(s8 *)((u8 *)(var_s0) + 0));
                    if (temp_v0_5 < 0) {
                        if (D_auto_800728E0 < (f64) -temp_v0_5) {
                            goto block_73;
                        }
                        goto block_82;
                    }
                    if (D_auto_800728D8 < (f64) temp_v0_5) {
block_73:
                        var_f0_2 = (f32) (*(s8 *)((u8 *)(var_s0) + 0));
                    } else {
                    case 0x100000:
block_82:
                        var_f0_2 = 0.0f;
                    }
                    break;
                case 0x400000:
                    temp_v0_6 = (*(s8 *)((u8 *)(var_s0) + 1));
                    if (temp_v0_6 < 0) {
                        if (D_auto_800728F0 < (f64) -temp_v0_6) {
                            goto block_81;
                        }
                        goto block_82;
                    }
                    if (D_auto_800728E8 < (f64) temp_v0_6) {
block_81:
                        var_f0_2 = (f32) (*(s8 *)((u8 *)(var_s0) + 1));
                    } else {
                        goto block_82;
                    }
                    break;
                default:
                    temp_a0_6 = (*(s32 *)((u8 *)(var_s0) + 4));
                    var_f2_2 = 0.0f;
                    if (temp_a0_6 & temp_v1_4) {
                        var_f2_2 = D_auto_800728F8;
                    }
                    var_f0_2 = var_f2_2;
                    if (temp_a0_6 & (*(s32 *)((u8 *)(temp_s1) + 0x3C))) {
                        var_f0_2 = var_f2_2 - D_auto_800728FC;
                    }
                    break;
                }
                local.sp28 = -var_f0_2 / D_auto_80072900;
                local.sp30 = ((*(s32 *)((u8 *)(var_s0) + 4)) & (*(s32 *)((u8 *)(temp_s1) + 0x14))) != 0;
                unitUpdateDriveAuto((*(void **)((u8 *)(arg0) + 0xC)), &local.sp20);
            } else {
                temp_v1_5 = (*(u32 *)((u8 *)(temp_s1) + 0x20));
                switch (temp_v1_5) {
                case 0x200000:
                    temp_v0_7 = (*(s8 *)((u8 *)(var_s0) + 0));
                    if (temp_v0_7 < 0) {
                        if (D_auto_80072910 < (f64) -temp_v0_7) {
                            goto block_101;
                        }
                        goto block_110;
                    }
                    if (D_80072908 < (f64) temp_v0_7) {
block_101:
                        local.sp20 = (f32) (*(s8 *)((u8 *)(var_s0) + 0));
                    } else {
                    case 0x100000:
block_110:
                        local.sp20 = 0.0f;
                    }
                    break;
                case 0x400000:
                    temp_v0_8 = (*(s8 *)((u8 *)(var_s0) + 1));
                    if (temp_v0_8 < 0) {
                        if (D_auto_80072920 < (f64) -temp_v0_8) {
                            goto block_109;
                        }
                        goto block_110;
                    }
                    if (D_auto_80072918 < (f64) temp_v0_8) {
block_109:
                        local.sp20 = (f32) (*(s8 *)((u8 *)(var_s0) + 1));
                    } else {
                        goto block_110;
                    }
                    break;
                default:
                    temp_a0_7 = (*(s32 *)((u8 *)(var_s0) + 4));
                    var_f2_3 = 0.0f;
                    if (temp_a0_7 & temp_v1_5) {
                        var_f2_3 = D_auto_80072928;
                    }
                    var_f0_3 = var_f2_3;
                    if (temp_a0_7 & (*(s32 *)((u8 *)(temp_s1) + 0x24))) {
                        var_f0_3 = var_f2_3 - D_auto_8007292C;
                    }
                    local.sp20 = var_f0_3;
                    break;
                }
                temp_v1_6 = (*(u32 *)((u8 *)(temp_s1) + 0x28));
                switch (temp_v1_6) {
                case 0x200000:
                    temp_v0_9 = (*(s8 *)((u8 *)(var_s0) + 0));
                    if (temp_v0_9 < 0) {
                        if (D_auto_80072938 < (f64) -temp_v0_9) {
                            goto block_129;
                        }
                        goto block_138;
                    }
                    if (D_auto_80072930 < (f64) temp_v0_9) {
block_129:
                        local.sp24 = (f32) (*(s8 *)((u8 *)(var_s0) + 0));
                    } else {
                    case 0x100000:
block_138:
                        local.sp24 = 0.0f;
                    }
                    break;
                case 0x400000:
                    temp_v0_10 = (*(s8 *)((u8 *)(var_s0) + 1));
                    if (temp_v0_10 < 0) {
                        if (D_auto_80072948 < (f64) -temp_v0_10) {
                            goto block_137;
                        }
                        goto block_138;
                    }
                    if (D_auto_80072940 < (f64) temp_v0_10) {
block_137:
                        local.sp24 = (f32) (*(s8 *)((u8 *)(var_s0) + 1));
                    } else {
                        goto block_138;
                    }
                    break;
                default:
                    temp_a0_8 = (*(s32 *)((u8 *)(var_s0) + 4));
                    var_f2_4 = 0.0f;
                    if (temp_a0_8 & temp_v1_6) {
                        var_f2_4 = D_auto_80072950;
                    }
                    var_f0_4 = var_f2_4;
                    if (temp_a0_8 & (*(s32 *)((u8 *)(temp_s1) + 0x2C))) {
                        var_f0_4 = var_f2_4 - D_auto_80072954;
                    }
                    local.sp24 = var_f0_4;
                    break;
                }
                temp_v1_7 = (*(u32 *)((u8 *)(temp_s1) + 0x18));
                switch (temp_v1_7) {
                case 0x200000:
                    temp_v0_11 = (*(s8 *)((u8 *)(var_s0) + 0));
                    if (temp_v0_11 < 0) {
                        if (D_auto_80072960 < (f64) -temp_v0_11) {
                            goto block_157;
                        }
                        goto block_166;
                    }
                    if (D_auto_80072958 < (f64) temp_v0_11) {
block_157:
                        var_f0_5 = -(f32) (*(s8 *)((u8 *)(var_s0) + 0));
                    } else {
                    case 0x100000:
block_166:
                        var_f0_5 = -0.0f;
                    }
                    break;
                case 0x400000:
                    temp_v0_12 = (*(s8 *)((u8 *)(var_s0) + 1));
                    if (temp_v0_12 < 0) {
                        if (D_auto_80072970 < (f64) -temp_v0_12) {
                            goto block_165;
                        }
                        goto block_166;
                    }
                    if (D_auto_80072968 < (f64) temp_v0_12) {
block_165:
                        var_f0_5 = -(f32) (*(s8 *)((u8 *)(var_s0) + 1));
                    } else {
                        goto block_166;
                    }
                    break;
                default:
                    temp_a0_9 = (*(s32 *)((u8 *)(var_s0) + 4));
                    var_f2_5 = 0.0f;
                    if (temp_a0_9 & temp_v1_7) {
                        var_f2_5 = D_auto_80072978;
                    }
                    var_f0_6 = var_f2_5;
                    if (temp_a0_9 & (*(s32 *)((u8 *)(temp_s1) + 0x1C))) {
                        var_f0_6 = var_f2_5 - D_auto_8007297C;
                    }
                    var_f0_5 = -var_f0_6;
                    break;
                }
                local.sp28 = var_f0_5;
                local.sp31 = ((*(s32 *)((u8 *)(var_s0) + 4)) & (*(s32 *)((u8 *)(temp_s1) + 0x40))) != 0;
                var_a2 = temp_s3;
block_173:
                unitUpdateDriveControl((*(void **)((u8 *)(arg0) + 0xC)), &local.sp20, var_a2);
            }
        }
        if ((*(u8 *)((u8 *)((*(void **)((u8 *)(arg0) + 0xC))) + 1)) == 0) {
            goto block_175;
        }
    } else {
block_175:
        *arg1 = 2;
    }
}
#else
INCLUDE_ASM("span_1000", effectKind00Update);
#endif
#include <ultra64.h>
#include "game/sys_80076000.h"
#include "shared/bt_records.h"
#include "shared/bt_externs.h"

void unitContextReleaseSub(Unknown8009EDAC *context) { unitQueueDrawParts(context->value0C); }
#include "shared/bt_unit.h"

void unitSpawnDebrisByType(void *data) {
    CombatUnit *unit = data;
    s32 model;
    s32 sound;
    u32 angle;
    f32 *position;

    switch (unit->kind) {
    case 1:
        model = D_802D5A76;
        break;
    case 2:
        model = D_802D5A8E;
        break;
    default:
        model = D_802D5A5A;
        break;
    }
    sound = playerGetRecord(unit->player)->soundClass;
    position = unit->position;
    angle = (u32)(unit->heading * (65536.0f / 360.0f));
    effectSpawnModelDebrisAt(model, position, 0, (u16)angle, 0, sound, 0);
    unit->health = -1;
}

#ifdef NON_MATCHING
#include "game/contact_data.h"

void effectKind00EventDamage(void *arg0, QueryObject *arg1, Unknown800ED8C0 *arg2, u32 *arg3) {
    CombatUnit *temp_s0;
    s32 temp_v0;
    s32 temp_v1_2;
    s32 var_v0;
    s32 var_v0_2;
    u16 temp_a0_2;
    u32 temp_a0;
    u32 temp_s1;
    u32 temp_v1;
    void *temp_a1;

    temp_v1 = (*(u32 *)((u8 *)(arg1) + 8));
    temp_s0 = (*(CombatUnit **)((u8 *)(arg0) + 0xC));
    switch (temp_v1) {
    case 12:
        *arg3 = 0;
        unitTakeDamage(temp_s0, (*(s32 *)((u8 *)(arg2) + 0x10)), (s32) (*(u8 *)((u8 *)(arg1) + 0x28)), (s32) (*(u8 *)((u8 *)(arg2) + 0x18)));
        if (temp_s0->health == 0) {
            effectSpawnKind26(arg2, 0x13);
            return;
        }
        return;
    case 2:
    case 22:
    case 34:
        temp_v1_2 = temp_s0->value4FC;
        if (temp_v1_2 != 0) {
            temp_a0 = (*(u32 *)((u8 *)(arg1) + 8));
            if (((temp_a0 != 2) || ((*(s32 *)((u8 *)(arg1) + 0x34)) != temp_v1_2)) && ((temp_a0 != 0x22) || ((*(s32 *)((u8 *)(arg1) + 0x2C)) != temp_v1_2))) {
                temp_v0 = (*(s32 *)((u8 *)(temp_v1_2) + 8));
                if (D_802C3804[temp_v0].callback != NULL) {
                    D_802C3804[temp_v0].callback((QueryResult *) temp_s0->value4FC, arg1, 0, arg2, arg3);
                    return;
                }
            }
        } else {
            *arg3 = 0;
            unitTakeDamage(temp_s0, (*(s32 *)((u8 *)(arg2) + 0x10)), (*(s32 *)((u8 *)(arg2) + 0x14)), (s32) (*(u8 *)((u8 *)(arg2) + 0x18)));
            var_v0 = (*(s32 *)((u8 *)(arg2) + 0x10));
            if (var_v0 < 0) {
                var_v0 += 3;
            }
            *(f32 *)&temp_s0->value3D8[2] += (f32) (var_v0 >> 2);
            var_v0_2 = (*(s32 *)((u8 *)(arg2) + 0x10));
            if (var_v0_2 < 0) {
                var_v0_2 += 3;
            }
            *(f32 *)&temp_s0->value3D8[3] += (f32) (var_v0_2 >> 2);
            if (temp_s0->health <= 0) {
                *arg3 = 6;
                return;
            }
        }
        break;
    case 6:
    case 37:
        *arg3 = 1;
        return;
    case 0:
        temp_a0_2 = temp_s0->flags;
        temp_a1 = (*(void **)((u8 *)(arg1) + 0xC));
        if (temp_a0_2 & 0x10) {
            *arg3 = 5;
            return;
        }
        temp_s1 = temp_s0->kind;
        if ((temp_s1 == 1) && ((*(s32 *)((u8 *)(temp_a1) + 0x18)) == 2)) {
            temp_s0->flags = temp_a0_2 | 0x10;
            temp_s0->health = 0;
            unitHandleKilled(temp_s0, (*(u8 *)((u8 *)(temp_a1) + 4)), 1);
            *arg3 = temp_s1;
            return;
        }
    default:
        *arg3 = 0;
        break;
    case 15:
        unitTakeDamage(temp_s0, (*(s32 *)((u8 *)(arg2) + 0x10)), (s32) (*(u8 *)((u8 *)(arg1) + 0x28)), (s32) (*(u8 *)((u8 *)(arg2) + 0x18)));
        *(f32 *)&temp_s0->value3D8[2] += D_auto_80072A3C;
        *(f32 *)&temp_s0->value3D8[3] += D_auto_80072A3C;
        *arg3 = 1;
        return;
    }
}
#else
INCLUDE_ASM("span_1000", effectKind00EventDamage);
#endif

void unitApplyDamageEvent(Unknown8009F100Part1 *context, void *unused, Unknown8009F100Part2 *event) {
    Unknown8009F100 *unit = context->value0C;

    unitTakeDamage((CombatUnit *)unit, event->value08, event->value0C, 0);
    unit->value3E0 += event->value08 / 4;
    unit->value3E4 += event->value08 / 4;
}
#ifdef NON_MATCHING
void unitBuildAttachMatrix(void *arg0, s32 unused1, s32 *arg2, f32 (*arg3)[4]) {
    struct {
        f32 sp10;
        f32 sp14;
        s32 sp18;
        u8 reserved1C[0x4];
        f32 sp20;
        f32 sp24;
        s32 sp28;
    } local;
    f32 (*var_a3)[4];
    f32 *var_a1;
    f32 var_f0_3;
    f32 var_f2;
    f64 var_f0;
    f64 var_f0_2;
    s32 temp_a2;
    void *temp_s0;
    void *var_a2;

    temp_a2 = *arg2;
    temp_s0 = (*(void **)((u8 *)(arg0) + 0xC));
    switch (temp_a2) {
    case 0:
        var_a1 = temp_s0 + 0x30;
block_20:
        matrixFromEulerRadians(arg3, var_a1);
        vec3CopyToUnk30(arg3, temp_s0 + 0x24);
        return;
    case 1:
        var_a3 = arg3;
        var_a2 = temp_s0 + 0x40C;
        do {
            var_a3[0][0] = (*(f32 *)((u8 *)(var_a2) + 0));
            var_a3[0][1] = (*(f32 *)((u8 *)(var_a2) + 4));
            var_a3[0][2] = (*(f32 *)((u8 *)(var_a2) + 8));
            var_a3[0][3] = (*(f32 *)((u8 *)(var_a2) + 0xC));
            var_a2 += 0x10;
            var_a3 += 0x10;
        } while (var_a2 != (temp_s0 + 0x44C));
        return;
    case 2:
        local.sp24 = 0.0f;
        local.sp20 = (*(f32 *)((u8 *)(temp_s0) + 0x3D8));
        local.sp28 = (*(s32 *)((u8 *)(temp_s0) + 0x3DC));
        local.sp10 = local.sp20;
        local.sp14 = local.sp24;
        local.sp18 = local.sp28;
        var_f2 = (*(f32 *)((u8 *)(temp_s0) + 0x3FC)) - (*(f32 *)((u8 *)(temp_s0) + 0x3F8));
        var_f0 = (f64) var_f2;
        if (D_80072A48 < var_f0) {
            do {
                var_f2 = (f32) (var_f0 - D_auto_80072A50);
                var_f0 = (f64) var_f2;
            } while (D_80072A48 < var_f0);
        }
        var_f0_2 = (f64) var_f2;
        if (var_f0_2 < D_auto_80072A58) {
            do {
                var_f2 = (f32) (var_f0_2 + D_auto_80072A60);
                var_f0_2 = (f64) var_f2;
            } while (var_f0_2 < D_auto_80072A58);
        }
        if (var_f2 > 0.0f) {
            var_f0_3 = (*(f32 *)((u8 *)(temp_s0) + 0x3FC)) - 0.0f;
            goto block_18;
        }
        if (var_f2 < D_80072A40) {
            var_f0_3 = (*(f32 *)((u8 *)(temp_s0) + 0x3FC)) + 0.0f;
block_18:
            (*(f32 *)((u8 *)(temp_s0) + 0x3F8)) = var_f0_3;
        }
        var_a1 = &local.sp10;
        local.sp14 = (*(f32 *)((u8 *)(temp_s0) + 0x3F8));
        goto block_20;
    }
}
#else
INCLUDE_ASM("span_1000", unitBuildAttachMatrix);
#endif
void unitCheckValue1CPositive(Unknown8009F34CPart1 *object, s32 arg1, s32 arg2, s8 *result)
{
    if (object->value0C->value1C > 0) {
        *result = 2;
        object->value10 = 0;
    }
}
#ifdef NON_MATCHING
void effectKind00EventBlast(void *arg0, s32 unused1, void *arg2) {
    CombatUnit *temp_s0;
    f32 temp_f0;
    f32 temp_f0_2;
    f32 temp_f12;
    f32 temp_f2;
    f32 temp_f2_2;
    s16 var_s1;
    s32 var_a1;
    s32 var_a3;
    u32 temp_v1;
    u8 temp_v1_2;

    if ((*(u8 *)((u8 *)(arg0) + 0x10)) == 0) {
        temp_s0 = (*(CombatUnit **)((u8 *)(arg0) + 0xC));
        temp_f2 = (*(f32 *)((u8 *)(arg2) + 4)) - temp_s0->position[0];
        temp_f0 = (*(f32 *)((u8 *)(arg2) + 0)) - temp_s0->position[2];
        temp_f12 = (temp_f2 * temp_f2) + (temp_f0 * temp_f0);
        if (temp_f12 < (f32) (*(s32 *)((u8 *)(arg2) + 8))) {
            temp_f0_2 = sqrtf(temp_f12);
            (*(u8 *)((u8 *)(arg0) + 0x10)) = 1U;
            var_a1 = 0x32;
            if (!(D_80072A68 < temp_f0_2)) {
                var_a1 = (s32) ((D_auto_80072A6C - (temp_f0_2 / D_80072A68)) * D_auto_80072A70) + 0x32;
            }
            unitTakeDamage(temp_s0, var_a1, (u8) (*(s32 *)((u8 *)(arg2) + 0xC)), 0);
            if (temp_s0->health == 0) {
                temp_v1 = temp_s0->kind;
                switch (temp_v1) {
                case 1:
                    var_s1 = D_802D5A76;
                    break;
                case 2:
                    var_s1 = D_802D5A8E;
                    break;
                default:
                    var_s1 = D_802D5A5A;
                    break;
                }
                temp_f2_2 = temp_s0->heading * D_auto_80072A74;
                temp_v1_2 = playerGetRecord((u16) temp_s0->player)->soundClass;
                if (!(D_auto_80072A78 <= temp_f2_2)) {
                    var_a3 = (s32) temp_f2_2;
                } else {
                    var_a3 = (s32) (temp_f2_2 - D_auto_80072A78) | 0x80000000;
                }
                effectSpawnModelDebrisAt((s32) var_s1, temp_s0->position, 0, var_a3 & 0xFFFF, 0, (s32) temp_v1_2, 0);
                temp_s0->health = -1;
                unitHandleKilled(temp_s0, -1, 0);
            }
            temp_s0->value3D0 = (f32) ((f64) temp_s0->value3D0 - D_80072A80);
        }
    }
}
#else
INCLUDE_ASM("span_1000", effectKind00EventBlast);
#endif
#include "shared/bt_menu_render.h"
#include "shared/bt_unit.h"

void contactUnitStopSounds(Unknown8009F544 *contact)
{
    CombatUnit *unit;

    unit = contact->value0C;
    if (unit->value458 != -1) {
        soundStopSlot(unit->value458);
        unit->value458 = -1;
    }
    if (unit->value45C != -1) {
        soundStopSlot(unit->value45C);
        unit->value45C = -1;
    }
    if (unit->value4F0 != -1) {
        soundStopSlot(unit->value4F0);
        unit->value4F0 = -1;
    }
}
#include "game/ai_commands.h"

#include "shared/bt_span_1000_code_8008b1f0.h"

void unitReferenceGetPosition(UnitReference *reference, f32 position[3]) {
    *(Vec3f *)position = *(Vec3f *)reference->unit->position;
}
#ifdef NON_MATCHING
#include "game/contact_data.h"

/**
 * Handle an event sent to a kind 00 effect that follows a unit.
 *
 * @behavior Pass damage events to the damage handler. For unit transform events copy the unit angles, its position
 * or its saved matrix into the reply by the requested kind. Other events do nothing.
 */
void effectKind00Event(void *arg0, QueryObject *arg1, u32 arg2, void *arg3, f32 (*arg4)[4]) {
    f32 sp10;
    f32 sp14;
    s32 sp18;
    f32 sp20;
    f32 sp24;
    s32 sp28;
    CombatUnit *temp_s0;
    CombatUnit *temp_s0_2;
    CombatUnit *temp_s1;
    CombatUnit *temp_v0;
    f32 (*var_a3)[4];
    f32 *var_a1;
    f32 var_f0_3;
    f32 var_f2;
    f64 var_f0;
    f64 var_f0_2;
    s32 temp_a0;
    s32 temp_a0_2;
    s32 temp_a0_3;
    s32 temp_a2;
    s32 var_v0;
    s32 var_v0_2;
    f32 (*var_a2)[4];

    switch (arg2) {
    case 0:
        effectKind00EventDamage(arg0, arg1, arg3, (u32 *)arg4);
        return;
    case 1:
        temp_a2 = (*(s32 *)((u8 *)(arg3) + 0));
        temp_s0 = (*(CombatUnit **)((u8 *)(arg0) + 0xC));
        var_a3 = arg4;
        switch (temp_a2) {
        case 0:
            var_a1 = &temp_s0->value30;
block_23:
            matrixFromEulerRadians(arg4, var_a1);
            vec3CopyToUnk30(arg4, temp_s0->position);
            return;
        case 1:
            var_a2 = temp_s0->savedMatrix.matrix;
            do {
                var_a3[0][0] = var_a2[0][0];
                var_a3[0][1] = var_a2[0][1];
                var_a3[0][2] = var_a2[0][2];
                var_a3[0][3] = var_a2[0][3];
                var_a2++;
                var_a3++;
            } while (var_a2 != temp_s0->savedMatrix.matrix + 4);
            return;
        case 2:
            sp24 = 0.0f;
            sp20 = temp_s0->value3D8[0];
            sp28 = temp_s0->value3D8[1];
            sp10 = sp20;
            sp14 = sp24;
            sp18 = sp28;
            var_f2 = temp_s0->value3FC - temp_s0->value3F8;
            var_f0 = (f64) var_f2;
            if (D_auto_80072AB0 < var_f0) {
                do {
                    var_f2 = (f32) (var_f0 - D_auto_80072AB8);
                    var_f0 = (f64) var_f2;
                } while (D_auto_80072AB0 < var_f0);
            }
            var_f0_2 = (f64) var_f2;
            if (var_f0_2 < D_auto_80072AC0) {
                do {
                    var_f2 = (f32) (var_f0_2 + D_auto_80072AC8);
                    var_f0_2 = (f64) var_f2;
                } while (var_f0_2 < D_auto_80072AC0);
            }
            if (var_f2 > 0.0f) {
                var_f0_3 = temp_s0->value3FC - 0.0f;
                goto block_21;
            }
            if (var_f2 < D_80072A88) {
                var_f0_3 = temp_s0->value3FC + 0.0f;
block_21:
                temp_s0->value3F8 = var_f0_3;
            }
            var_a1 = &sp10;
            sp14 = temp_s0->value3F8;
            goto block_23;
        }
        break;
    case 2:
        if ((*(CombatUnit **)((u8 *)(arg0) + 0xC))->health > 0) {
            (*(s8 *)((u8 *)(arg4) + 0)) = 2;
            (*(s8 *)((u8 *)(arg0) + 0x10)) = 0;
            return;
        }
    default:
        return;
    case 3:
        effectKind00EventBlast(arg0, 0, arg3);
        return;
    case 4:
        temp_s0_2 = (*(CombatUnit **)((u8 *)(arg0) + 0xC));
        temp_a0 = temp_s0_2->value458;
        if (temp_a0 != -1) {
            soundStopSlot(temp_a0);
            temp_s0_2->value458 = -1;
        }
        temp_a0_2 = temp_s0_2->value45C;
        if (temp_a0_2 != -1) {
            soundStopSlot(temp_a0_2);
            temp_s0_2->value45C = -1;
        }
        temp_a0_3 = temp_s0_2->value4F0;
        if (temp_a0_3 != -1) {
            soundStopSlot(temp_a0_3);
            temp_s0_2->value4F0 = -1;
            return;
        }
        break;
    case 6:
        temp_v0 = (*(CombatUnit **)((u8 *)(arg0) + 0xC));
        arg4[0][0] = temp_v0->position[0];
        arg4[0][1] = temp_v0->position[1];
        arg4[0][2] = temp_v0->position[2];
        return;
    case 7:
        temp_s1 = (*(CombatUnit **)((u8 *)(arg0) + 0xC));
        unitTakeDamage(temp_s1, (*(s32 *)((u8 *)(arg3) + 8)), (*(s32 *)((u8 *)(arg3) + 0xC)), 0);
        var_v0 = (*(s32 *)((u8 *)(arg3) + 8));
        if (var_v0 < 0) {
            var_v0 += 3;
        }
        *(f32 *)&temp_s1->value3D8[2] += (f32) (var_v0 >> 2);
        var_v0_2 = (*(s32 *)((u8 *)(arg3) + 8));
        if (var_v0_2 < 0) {
            var_v0_2 += 3;
        }
        *(f32 *)&temp_s1->value3D8[3] += (f32) (var_v0_2 >> 2);
        break;
    }
}
#else
INCLUDE_ASM("span_1000", effectKind00Event);
#endif

void unitClampValues3E0And3E4(Unknown8009F100 *t, f32 x, f32 y)
{
    if (t->value3E0 < x) {
        t->value3E0 += x;
        t->value3E0 = ((t->value3E0) < (x) ? (t->value3E0) : (x));
    }
    if (t->value3E4 < y) {
        t->value3E4 += y;
        t->value3E4 = ((t->value3E4) < (y) ? (t->value3E4) : (y));
    }
}
#include "shared/bt_span_1000_code_80091a60.h"

void effectBroadcastRadius(void *sender, PointZX *center, f32 radius, f32 damage, u8 owner) {
    struct {
        u32 hits[64];
        f32 z;
        f32 x;
        s32 damage;
        s32 owner;
        s32 radius;
        u8 reserved12C[0x4];
        s32 count;
        u8 reserved134[0xC];
    } local;
    s32 range;
    s32 kind;
    s32 i;
    u32 *hit;
    u32 object;

    local.damage = (s32) damage;
    local.owner = (s32) owner;
    local.x = center->x;
    local.z = center->z;
    range = (s32) radius;
    local.radius = range;
    hit = local.hits;
    if (spatialCollectInRadius((s32) center->x, (s32) center->z, range, 0x40, hit, &local.count) & 0xFF) {
        i = 0;
        if (local.count > 0) {
            do {
                object = *hit;
                if (object >= 4U) {
                    kind = (*(s32 *)((u8 *)(object) + 8));
                    if (D_802C3804[kind].callback != NULL) {
                        D_802C3804[kind].callback((QueryResult *) *hit, (QueryObject *) sender, 7, &local.z, NULL);
                    }
                }
                i += 1;
                hit += 2;
            } while (i < local.count);
        }
    }
}
#ifdef NON_MATCHING
void unitSpawnDeathEffect(s16 arg0, u16 arg1, void *arg2, s32 arg3, u8 arg4, u8 arg5, u8 arg6) {
    struct {
        s8 sp10;
        u8 reserved11[0x1];
        u16 sp12;
        f32 sp14;
        s32 sp18;
        f32 sp1C;
        u16 sp20;
        s8 sp22;
        u8 reserved23[0x1];
        s16 sp24;
        s8 sp26;
        u8 reserved27[0x1];
        s32 sp28;
        u16 sp2C;
        u8 sp2E;
    } local;
    u16 temp_s0;
    u16 var_v0;

    unitGetRecord(arg0);
    local.sp10 = 0;
    local.sp12 = arg1;
    local.sp18 = 0;
    local.sp14 = (*(f32 *)((u8 *)(arg2) + 0));
    local.sp1C = (*(f32 *)((u8 *)(arg2) + 4));
    local.sp22 = 0;
    local.sp24 = 0;
    local.sp26 = 0;
    local.sp28 = arg3;
    local.sp20 = (*(u16 *)((u8 *)(arg2) + 8));
    temp_s0 = (arg5 != 0) << 8;
    if ((gameGetCurrentState()->unk0 == 9U) || (arg6 != 0)) {
        var_v0 = temp_s0 | 0x1000;
    } else {
        var_v0 = temp_s0;
    }
    local.sp2C = var_v0;
    if ((gameStateModeIs3To6() != 0) && ((local.sp12 == 0) & (arg5 == 0))) {
        local.sp2C |= 0x8000;
    }
    local.sp2E = arg4;
    unitSpawnDeathEffectSlot(arg0, &local.sp10);
}
#else
INCLUDE_ASM("span_1000", unitSpawnDeathEffect);
#endif
