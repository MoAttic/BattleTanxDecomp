#include "game/unit_actions.h"
#include "game/scene_records.h"
#include "game/object_calls.h"
#include "ultra64.h"
#include "game/sys_80076000.h"
#include "game/mapped_calls.h"
#include "game/mapped_data.h"
#include "span_1000/code_800e9538.h"
#include "shared/bt_externs.h"
#include "shared/bt_span_1000_code_800f29f0.h"
#include <ultra64.h>
#include "game/mapped_data.h"
#include "game/sys_80076000.h"
#include "shared/bt_span_1000_code_800f29f0.h"

#include "include_asm.h"

#ifdef NON_MATCHING
typedef struct Record80097C64A {
    f32 value00;
    f32 value04;
    u8 reserved08[0x4];
    f32 value0C;
    f32 value10;
    f32 value14;
    f32 value18;
    f32 value1C;
    f32 value20;
    f32 value24;
    f32 value28;
    f32 value2C;
} Record80097C64A;

void unitIntegrateMotion(void *arg0, f32 arg1) {
    Record80097C64A *arg0Record = arg0;
    f32 temp_f0;
    f32 temp_f0_2;
    f32 temp_f2;
    f32 temp_f6;
    f32 var_f0;
    f32 var_f0_2;
    f32 var_f0_3;
    f32 var_f0_4;
    f32 var_f4;

    arg0Record->value14 = (f32) (arg0Record->value14 + (arg0Record->value00 * arg0Record->value24 * arg1));
    temp_f6 = arg0Record->value14;
    var_f0 = temp_f6;
    arg0Record->value18 = (f32) (arg0Record->value18 + (arg0Record->value00 * arg0Record->value28 * arg1));
    if (temp_f6 < 0.0f) {
        var_f0 = -temp_f6;
    }
    var_f0_2 = temp_f6;
    if ((f64) var_f0 < D_800721D0) {
        var_f0_2 = 0.0f;
    }
    temp_f2 = arg0Record->value18;
    arg0Record->value14 = var_f0_2;
    var_f0_3 = temp_f2;
    if (temp_f2 < 0.0f) {
        var_f0_3 = -temp_f2;
    }
    var_f4 = temp_f2;
    if ((f64) var_f0_3 < D_800721D0) {
        var_f4 = 0.0f;
    }
    arg0Record->value18 = var_f4;
    arg0Record->value20 = (f32) (arg0Record->value20 + (arg0Record->value04 * arg0Record->value2C * arg1));
    temp_f0 = arg0Record->value1C + (arg0Record->value20 * arg1);
    arg0Record->value0C = (f32) (arg0Record->value0C + (arg0Record->value14 * arg1));
    arg0Record->value10 = (f32) (arg0Record->value10 + (arg0Record->value18 * arg1));
    arg0Record->value1C = temp_f0;
    if (3.6e+02f < temp_f0) {
        do {
            temp_f0_2 = arg0Record->value1C - 3.6e+02f;
            arg0Record->value1C = temp_f0_2;
        } while (3.6e+02f < temp_f0_2);
    }
    var_f0_4 = arg0Record->value1C;
    if (var_f0_4 < 0.0f) {
        do {
            var_f0_4 += 3.6e+02f;
            arg0Record->value1C = var_f0_4;
        } while (var_f0_4 < 0.0f);
    }
}

#include "shared/bt_unit.h"
#include "shared/bt_player.h"
#include "shared/bt_menu_render.h"
#include "shared/bt_callback_control.h"
#include "span_1000/code_8008f4ec.h"

static void unitStopSound(s32 *handle) {
    if (*handle != -1) {
        soundStopSlot(*handle);
        *handle = -1;
    }
}

s32 unitHandleKilled(CombatUnit *unit, u32 attacker, s32 spawn) {
    PlayerRecord *player = playerGetRecord(unit->player);
    EffectKind15 *node, *next;
    QueryResult *shield;
    struct PolygonPoint point;
    char text[32], label[32];
    s32 count, i, mode;
    f32 scale;
    void *camera;

    if (!unit->visible) {
        return (s32)player;
    }
    if (D_8012578C == 6 || D_8012578C == 7) {
        unit->health = 1;
        return 1;
    }
    if (!gameStateModeIs3To6() || !(unit->flags & 0x900)) {
        player->value030++;
    }
    if (attacker < 4) {
        if (player->team == playerGetRecord(attacker)->team) {
            player->value02C++;
        } else {
            playerAdjustTeamCounter(attacker, 1);
            switch (unit->kind) {
            case 1:
                playerAddScoreById(attacker, 500);
                break;
            case 0:
                count = 1;
                if (gameGetCurrentState()->unk0 == 7) {
                    count += (gameGetCurrentState()->value208 - 5) / 3;
                }
                playerAddScoreById(attacker, count * 1000);
                break;
            case 2:
                playerAddScoreById(attacker, (unit->flags & 4) ? 5000 : 3000);
                break;
            }
        }
    }
    if (unit->flags & 0x10) {
        soundSetVolumeByNearestPlayer(31, unit->position[0], unit->position[2]);
    } else {
        soundPlayEffectByNearestPlayerDistance(13, unit->position[0], unit->position[2], 0.75f);
    }
    effectSpawnKind26((Unknown800ED8C0 *)unit->position, unit->kind == 1 ? 5 : 14);
    if (!(unit->flags & 0x100) && !player->isAi) {
        if (unit->flags & 0x800) {
            player->value025 = 0;
        } else {
            player->value024 = 0;
        }
    }
    player->count--;
    if ((gameGetCurrentState()->unk0 == 5 || gameGetCurrentState()->unk0 == 7) && unit->player) {
        count = playerSumValues22And208();
        if (count > 0) {
            formatString(text, count == 1 ? D_800721E0 : D_800721F8, count);
            formatString(label, count == 1 ? D_auto_800721E8 : D_80072204);
            playerSetTwoLineMessage(playerGetRecord(0), text, label, 3.0f);
        }
    }
    if ((unit->flags & 0x800) && player->maxUnits >= 2) {
        player->maxUnits--;
    }
    if (player->count >= 6) {
        player->count = 0;
    }
    unitStopSound(&unit->value458);
    unitStopSound(&unit->value45C);
    unitStopSound(&unit->value4F0);
    shield = (QueryResult *)unit->value4FC;
    if (shield && D_802C3804[shield->kind].callback) {
        D_802C3804[shield->kind].callback(shield, unit->effect, 4, NULL, NULL);
    }
    i = 0;
    while (unit->value98) {
        node = unit->value98;
        next = node->next;
        effectNodeCancel(node, unit->position[0], unit->position[2], i++);
        unit->value98 = next;
    }
    unit->visible = 0;
    unitStopAndIdle(unit);
    if (!value80137900Get()) {
        playerGetCamera(player);
        if (unit->primary) {
            callbackControlSetFF((s32)player);
            if (!player->isAi) {
                mode = player->count || player->roundKills || player->value308 ? 3 : 2;
                scale = mode == 3 ? D_80072214 : D_auto_8007221C;
                camera = cameraEffectCreate(unit->position[0], unit->position[2],
                                       (u16)(u32)(unit->value3FC * scale), mode, unit->player);
                if (camera) {
                    cameraAttachEffect(player, camera);
                }
            }
        }
    }
    if (!spawn || effectSpawnShot(unit->kind, unit->position, (u16)(u32)(unit->heading * D_auto_80072224),
                                unit->player, unit->value4A4, unit->flags & 0x10) < 0) {
        spatialRecordRemove(unit->value4A4);
    }
    point.x = unit->position[0];
    point.y = unit->position[2];
    return pickupEffectSpawn(&point, 11, 210, unitGetTeam(unit));
}

#include "span_1000/code_8008f4ec.h"
#include "shared/bt_span_1000_code_8010bfdc.h"

typedef struct DamageShield {
    EffectHeader header;
    u8 reserved[12];
    s32 remaining;
} DamageShield;


static s32 unitImpactStrength(s32 damage) {
    s32 strength = damage / 3 + 20;

    return strength > 40 ? 40 : strength;
}

s32 unitTakeDamage(CombatUnit *unit, s32 amount, s32 entityId, s32 friendly) {
    PlayerRecord *player;
    DamageShield *shield;
    s32 damage;
    u8 defender;

    if (D_80135762 || (D_80135763 && !unitIsState2(unit)) || !unit->visible ||
        (unit->flags & 0x8001)) {
        return 0;
    }
    if (unit->flags & 2) {
        unitSpawnDebrisByType(unit);
        unitHandleKilled(unit, entityId, 0);
        return 1;
    }
    if (amount == 0) {
        return 0;
    }
    defender = (unit->flags & 0x100) && gameStateModeIs3To6() ? 1 : unit->player;
    damage = amount * (playerGetRecord(defender)->defense / D_8007222C);
    if ((u32)entityId < 4) {
        damage = damage / (playerGetRecord(entityId)->offense / D_8007222C);
    }
    player = playerGetRecord(unit->player);
    if (damage == 0) {
        damage = 1;
    }
    if (!unitIsState2(unit)) {
        rumbleStart(unit->player, unitImpactStrength(damage), 6, 4);
    }
    shield = (DamageShield *)unit->value4FC;
    if (shield && unit->shieldSerial == shield->header.serial) {
        if (shield->remaining < damage) {
            damage -= shield->remaining;
            shield->remaining = 0;
        } else {
            shield->remaining -= damage;
            damage = 0;
        }
    }
    if (entityId == unit->player && friendly) {
        playerShowTimedMessage(playerGetRecord(entityId), 10, 3.0f);
    } else if (unit->kind == 2 && player->camera.anchor != unit->effect) {
        playerShowTimedMessage(player, 2, 3.0f);
    }
    unit->health -= damage;
    if (unit->primary && unit->health < unit->maxHealth / 2) {
        playerShowTimedMessage(player, 0x21, 3.0f);
    }
    if (unit->value10 == 0) {
        unit->value08 = 240;
    }
    unit->value4B8 = D_801B4AA8;
    if (unit->health <= 0) {
        if (!unitIsState2(unit)) {
            rumbleStart(unit->player, (u32)(unitImpactStrength(damage) * D_auto_80072230), 2, 1);
        }
        unit->health = 0;
        unitHandleKilled(unit, entityId, 1);
        return 1;
    }
    if (!unitIsState2(unit)) {
        rumbleStart(unit->player, unitImpactStrength(damage), 6, 4);
    }
    return 0;
}
#else
INCLUDE_ASM("span_1000", unitIntegrateMotion);
INCLUDE_ASM("span_1000", unitHandleKilled);
INCLUDE_ASM("span_1000", unitTakeDamage);
#endif

void playerAdvanceSlot474(void *arg0) {
    s32 temp_v0;

    if (!((*(u16 *)((u8 *)(arg0) + 0x14)) & 0x2000) && ((*(s32 *)((u8 *)(arg0) + 0x474)) != 0)) {
        do {
            temp_v0 = (*(s32 *)((u8 *)(arg0) + 0x474)) + 1;
            (*(s32 *)((u8 *)(arg0) + 0x474)) = temp_v0;
            if (temp_v0 == 0x11) {
                (*(s32 *)((u8 *)(arg0) + 0x474)) = 4;
            }
        } while ((*(s16 *)((u8 *)((((*(s32 *)((u8 *)(arg0) + 0x474)) * 2) + arg0)) + 0x480)) == 0);
    }
}
#ifdef NON_MATCHING
#include "game/collision_tables.h"

void unitFireWeapon(void *arg0, void *arg1, s32 arg2, s32 arg3) {
    struct {
        f32 sp30;
        f32 sp34;
        f32 sp38;
        u8 reserved3C[4];
        f32 sp40;
        f32 sp44;
        s32 sp48;
        f32 sp4C;
        f32 sp50;
        u8 reserved54[4];
        f32 sp58;
        f32 sp5C;
        f32 sp60;
        u8 reserved64[4];
        f32 sp68;
        f32 sp6C;
        f32 sp70;
        u8 reserved74[4];
        f32 sp78;
        f32 sp7C;
        s32 sp80;
        f32 sp84;
        f32 sp88;
        u8 reserved8C[4];
        f32 sp90;
        f32 sp94;
        f32 sp98;
        u8 reserved9C[4];
        f32 spA0;
        f32 spA4;
        f32 spA8;
        u8 reservedAC[4];
        s32 spB0;
        f32 spB4;
        f32 spB8;
        u8 reservedBC[4];
        f32 spC0;
        f32 spC4;
        f32 spC8;
        u8 reservedCC[4];
        f32 spD0;
        f32 spD4;
        f32 spD8;
        u8 reservedDC[4];
        f32 spE0;
        f32 spE4;
        f32 spE8;
        f32 spEC;
        f32 spF0;
        f32 spF4;
        s32 spF8;
        f32 spFC;
        f32 sp100;
        u8 reserved104[4];
        f32 sp108;
        f32 sp10C;
        f32 sp110;
        u8 reserved114[4];
        f32 sp118;
        f32 sp11C;
        f32 sp120;
        f32 sp124;
        f32 sp128;
        u8 reserved12C[4];
        s32 sp130;
        f32 sp134;
        f32 sp138;
        u8 reserved13C[4];
        f32 sp140;
        f32 sp144;
        f32 sp148;
        u8 reserved14C[4];
        f32 sp150;
        f32 sp154;
        f32 sp158;
        u8 reserved15C[4];
        s32 sp160;
        f32 sp164;
        f32 sp168;
        u8 reserved16C[4];
        f32 sp170;
        f32 sp174;
        f32 sp178;
        u8 reserved17C[4];
        f32 sp180;
        f32 sp184;
        f32 sp188;
        f32 sp18C;
        s32 sp190;
        s32 sp194;
        s32 sp198;
        u8 reserved19C[4];
        f32 sp1A0;
        f32 sp1A4;
        f32 sp1A8;
        u8 reserved1AC[4];
        f32 sp1B0;
        f32 sp1B4;
        f32 sp1B8;
        f32 sp1BC;
        u8 tail[32];
    } local;
    s32 var_a0_2;
    s32 var_a0_3;
    s32 var_a3;
    s32 var_f0_2;
    f32 temp_f0;
    f32 temp_f0_2;
    f32 temp_f0_3;
    f32 temp_f0_4;
    f32 temp_f20;
    f32 temp_f20_2;
    f32 temp_f20_3;
    f32 temp_f20_4;
    f32 temp_f22;
    f32 temp_f2;
    f32 temp_f2_2;
    f32 temp_f2_3;
    f32 temp_f2_4;
    f32 temp_f2_5;
    f32 temp_f2_6;
    f32 var_f0;
    f32 var_f0_3;
    f32 var_f0_4;
    f32 var_f20;
    f32 var_f2;
    f32 var_f2_2;
    f32 var_f2_3;
    s32 temp_a1;
    s32 temp_s1;
    s32 temp_t0;
    s32 temp_t0_2;
    s32 temp_v0;
    EffectKind16 *temp_v0_2;
    s32 temp_v0_3;
    s32 temp_v1_6;
    s32 var_a1;
    s32 var_a2;
    s32 var_a3_2;
    s32 var_fp;
    s32 var_s0;
    s32 var_s0_2;
    s32 var_s0_3;
    s32 var_s0_4;
    s32 var_s1;
    s32 var_v0;
    s32 var_v0_2;
    s32 var_v0_3;
    s32 var_v0_4;
    s32 var_v0_5;
    s32 var_v1;
    u32 temp_a0;
    u32 temp_a0_2;
    u32 temp_v1;
    u32 temp_v1_2;
    u32 temp_v1_3;
    u32 temp_v1_5;
    u32 var_v1_2;
    u8 temp_a0_3;
    u8 var_a0;
    PlayerRecord *temp_s0;
    void *temp_s0_2;
    void *temp_v1_4;
    void *var_a0_4;

    temp_a0 = (*(u32 *)((u8 *)(arg1) + 0));
    if (!((*(u8 *)((u8 *)&D_auto_80125ED4 + temp_a0) == 0) & !(arg2 & 0xFF))) {
        if (D_80134E68 != 0) {
            if (temp_a0 >= 4U) {
                var_a0 = 0x14;
            } else {
                var_a0 = *(u8 *)((u8 *)&D_80125EC0 + temp_a0);
            }
        } else if (((*(u16 *)((u8 *)(arg0) + 0x14)) & 4) && (temp_a0 == 3)) {
            var_a0 = (D_auto_80125EC3 / 3) & 0xFF;
        } else {
            var_a0 = *(u8 *)((u8 *)&D_80125EC0 + (*(u32 *)((u8 *)(arg1) + 0)));
        }
        if ((((((*(s32 *)((u8 *)(arg1) + 4)) + var_a0) < D_801B4AA8) | ((arg3 << 0x18) != 0)) != 0) && (temp_v1 = (*(u32 *)((u8 *)(arg1) + 0)), ((*(s16 *)((u8 *)(((temp_v1 * 2) + arg0)) + 0x480)) > 0))) {
            switch (temp_v1) {
            case 16:
                temp_a1 = (*(s32 *)((u8 *)(arg0) + 0x20));
                temp_v0 = (*(s32 *)((u8 *)(arg0) + 0x1C)) + (s32) ((f32) (*(s32 *)((u8 *)(arg0) + 0x20)) * D_auto_80072288);
                (*(s32 *)((u8 *)(arg0) + 0x1C)) = temp_v0;
                if (temp_a1 < temp_v0) {
                    (*(s32 *)((u8 *)(arg0) + 0x1C)) = temp_a1;
                }
            default:
block_139:
                (*(s32 *)((u8 *)(arg1) + 4)) = (s32) D_801B4AA8;
                if (D_80134E68 != 0) {
                    temp_v1_2 = (*(u32 *)((u8 *)(arg1) + 0));
                    var_v0 = temp_v1_2 * 2;
                    if (temp_v1_2 >= 4U) {
                        var_v1 = temp_v1_2 * 2;
                        goto block_148;
                    }
                } else if (unitIsState2(arg0) == 0) {
                    temp_v1_3 = (*(u32 *)((u8 *)(arg1) + 0));
                    if ((temp_v1_3 >= 4U) || ((var_v0 = temp_v1_3 * 2, (D_80135760 == 0)) && (var_v0 = temp_v1_3 * 2, (D_80134E69 == 0)) && (var_v0 = temp_v1_3 * 2, (((*(u16 *)((u8 *)(arg0) + 0x14)) & 0x40) == 0)))) {
                        var_v1 = temp_v1_3 * 2;
block_148:
                        temp_v1_4 = var_v1 + arg0;
                        (*(u16 *)((u8 *)(temp_v1_4) + 0x480)) = (u16) ((*(u16 *)((u8 *)(temp_v1_4) + 0x480)) - 1);
                        goto block_149;
                    }
                } else {
block_149:
                    var_v0 = (*(u32 *)((u8 *)(arg1) + 0)) * 2;
                }
                if (((*(s16 *)((u8 *)((var_v0 + arg0)) + 0x480)) == 0) && ((*(u32 *)((u8 *)(arg1) + 0)) >= 4U)) {
                    (*(u16 *)((u8 *)(arg0) + 0x14)) = (u16) ((*(u16 *)((u8 *)(arg0) + 0x14)) & 0xDFFF);
                    temp_a0_2 = (*(u32 *)((u8 *)(arg1) + 0));
                    var_v1_2 = temp_a0_2 + 1;
                    if (var_v1_2 == 0x11) {
                        var_v1_2 = 4;
                    }
                    if ((*(s16 *)((u8 *)(((var_v1_2 * 2) + arg0)) + 0x480)) == 0) {
loop_156:
                        var_v1_2 += 1;
                        if (var_v1_2 != temp_a0_2) {
                            if (var_v1_2 == 0x11) {
                                var_v1_2 = 4;
                            }
                            if ((*(s16 *)((u8 *)(((var_v1_2 * 2) + arg0)) + 0x480)) != 0) {
                                goto block_160;
                            }
                            goto loop_156;
                        }
                        goto block_163;
                    }
block_160:
                    if (var_v1_2 != (*(u32 *)((u8 *)(arg1) + 0))) {
                        (*(u32 *)((u8 *)(arg1) + 0)) = var_v1_2;
                        return;
                    }
block_163:
                    (*(u32 *)((u8 *)(arg1) + 0)) = 0U;
                    return;
                }
                break;
            case 1:
            case 3:
                local.sp48 = 0;
                local.sp50 = D_auto_8007228C;
                local.sp4C = D_auto_80072290;
                matrixTransformPoint(arg0 + 0x40C, &local.sp48, &local.sp58);
                temp_f20 = D_auto_800722A0;
                (*(f32 *)((u8 *)(arg0) + 0x3D0)) = (f32) ((f64) (*(f32 *)((u8 *)(arg0) + 0x3D0)) + D_80072298);
                local.sp30 = local.sp58;
                local.sp34 = local.sp5C;
                local.sp38 = local.sp60;
                local.sp44 = (*(f32 *)((u8 *)(arg0) + 0x42C)) * temp_f20;
                local.sp40 = (*(f32 *)((u8 *)(arg0) + 0x434)) * temp_f20;
                if ((*(f32 *)((u8 *)(arg0) + 0x42C)) < 0.0f) {
                    var_s0 = -angleFromRadiansLookup((*(f32 *)((u8 *)(arg0) + 0x434)));
                } else {
                    var_s0 = angleFromRadiansLookup((*(f32 *)((u8 *)(arg0) + 0x434)));
                }
                temp_t0 = unitIsState2(arg0) == 0;
                if ((*(s32 *)((u8 *)(arg0) + 0x18)) == 2) {
                    var_v0_2 = 0x28;
                } else {
                    var_v0_2 = 0x11;
                }
                if (effectSpawnRay(&local.sp30, &local.sp40, temp_f20, var_s0 & 0xFFFF, (*(u8 *)((u8 *)(arg0) + 4)), var_v0_2, 0, 0xF, (*(s32 *)((u8 *)(arg0) + 0x504)), temp_t0) >= 0) {
                    if (unitIsState2(arg0) == 0) {
                        var_a0_2 = 0x16;
                        if ((*(u32 *)((u8 *)(arg1) + 0)) == 1) {
                            var_a0_2 = 1;
                        }
                        soundPlayEffectSlot(var_a0_2, 0);
                    } else {
                        var_a0_3 = 0x16;
                        if ((*(u32 *)((u8 *)(arg1) + 0)) == 1) {
                            var_a0_3 = 1;
                        }
                        soundPlayEffectByNearestPlayerDistance(var_a0_3, (*(f32 *)((u8 *)(arg0) + 0x24)), (*(f32 *)((u8 *)(arg0) + 0x2C)), 0x3F99999A);
                    }
                    effectSpawnProfile42Muzzle(arg0, 0x1D);
                    if ((*(s32 *)((u8 *)(arg0) + 0x10)) == 0) {
                        (*(s32 *)((u8 *)(arg0) + 8)) = 0xF0;
                    }
                    (*(s32 *)((u8 *)(arg0) + 0x4B4)) = (s32) D_801B4AA8;
                    if (unitIsState2(arg0) == 0) {
                        rumbleStart((*(u8 *)((u8 *)(arg0) + 4)), 5, 5, 0);
                    }
                }
                goto block_139;
            case 11:
                temp_s0 = playerGetRecord((*(u8 *)((u8 *)(arg0) + 4)));
                local.sp80 = 0;
                if ((*(s32 *)((u8 *)(arg0) + 0x18)) == 1) {
                    var_f0 = D_auto_800722A4;
                    var_f2 = D_auto_800722A8;
                } else {
                    var_f0 = D_auto_800722AC;
                    var_f2 = D_auto_800722B0;
                }
                local.sp88 = var_f0;
                local.sp84 = var_f2;
                matrixTransformPoint(arg0 + 0x40C, &local.sp80, &local.sp90);
                (*(f32 *)((u8 *)(arg0) + 0x3D0)) = (f32) ((f64) (*(f32 *)((u8 *)(arg0) + 0x3D0)) + D_800722B8);
                var_f20 = D_auto_800722C0;
                if (temp_s0->value30C == 0) {
                    var_f20 = D_auto_800722C4;
                }
                local.sp68 = local.sp90;
                local.sp6C = local.sp94;
                local.sp70 = local.sp98;
                local.sp7C = (*(f32 *)((u8 *)(arg0) + 0x42C)) * var_f20;
                local.sp78 = (*(f32 *)((u8 *)(arg0) + 0x434)) * var_f20;
                if ((*(f32 *)((u8 *)(arg0) + 0x42C)) < 0.0f) {
                    var_s1 = -angleFromRadiansLookup((*(f32 *)((u8 *)(arg0) + 0x434)));
                } else {
                    var_s1 = angleFromRadiansLookup((*(f32 *)((u8 *)(arg0) + 0x434)));
                }
                var_a2 = var_s1 & 0xFFFF;
                if (unitIsState2(arg0) != 0) {
                    temp_v0_2 = effectSpawnKind16((Vec3f *)&local.sp68, var_f20, var_a2,
                        (*(u8 *)((u8 *)(arg0) + 4)), 40, 16, 0, NULL, NULL,
                        (*(s32 *)((u8 *)(arg0) + 0x504)), 0);
                } else {
                    temp_v0_2 = effectSpawnKind16((Vec3f *)&local.sp68, var_f20, var_a2,
                        (*(u8 *)((u8 *)(arg0) + 4)), 40, 16, 1, &temp_s0->camera.eye,
                        &temp_s0->camera.at, (*(s32 *)((u8 *)(arg0) + 0x504)),
                        ((*(u16 *)((u8 *)(arg0) + 0x14)) & 0x2000) ? (*(s16 *)((u8 *)(arg0) + 0x496)) : 0);
                }
                if (temp_v0_2 != 0) {
                    soundSetVolumeByNearestPlayer(0xA, (*(f32 *)((u8 *)(arg0) + 0x24)), (*(f32 *)((u8 *)(arg0) + 0x2C)));
                    effectSpawnProfile42Muzzle(arg0, 0x1D);
                    if ((*(s32 *)((u8 *)(arg0) + 0x10)) == 0) {
                        (*(s32 *)((u8 *)(arg0) + 8)) = 0xF0;
                    }
                    (*(s32 *)((u8 *)(arg0) + 0x4B4)) = (s32) D_801B4AA8;
                    if ((*(u16 *)((u8 *)(arg0) + 0x14)) & 0x2000) {
                        (*(s16 *)((u8 *)(arg0) + 0x496)) = 1;
                    }
                    if (unitIsState2(arg0) == 0) {
                        entityResetValueF0SetAnchor(temp_s0, temp_v0_2);
                        temp_s0_2 = &temp_s0->camera;
                        cameraSetEyeOffsetBlended(temp_s0_2, &D_auto_801256F0);
                        cameraSetTargetOffset(temp_s0_2, temp_v0_2 + 0x28);
                    }
                }
                goto block_139;
            case 2:
                local.spB8 = D_auto_800722C8;
                local.spB4 = D_auto_800722CC;
                var_f0_2 = D_auto_800722D0;
                if ((*(u8 *)((u8 *)(arg1) + 8)) & 1) {
                    var_f0_2 = D_auto_800722D4;
                }
                local.spB0 = var_f0_2;
                (*(u8 *)((u8 *)(arg1) + 8)) = (u8) ((*(u8 *)((u8 *)(arg1) + 8)) ^ 1);
                matrixTransformPoint(arg0 + 0x54, &local.spB0, &local.spC0);
                temp_f20_2 = D_auto_800722E0;
                (*(f32 *)((u8 *)(arg0) + 0x3D0)) = (f32) ((f64) (*(f32 *)((u8 *)(arg0) + 0x3D0)) + D_auto_800722D8);
                local.spA0 = local.spC0;
                local.spA4 = local.spC4;
                local.spA8 = local.spC8;
                local.sp7C = (*(f32 *)((u8 *)(arg0) + 0x74)) * temp_f20_2;
                local.sp78 = (*(f32 *)((u8 *)(arg0) + 0x7C)) * temp_f20_2;
                if ((*(f32 *)((u8 *)(arg0) + 0x74)) < 0.0f) {
                    var_s0_2 = -angleFromRadiansLookup((*(f32 *)((u8 *)(arg0) + 0x7C)));
                } else {
                    var_s0_2 = angleFromRadiansLookup((*(f32 *)((u8 *)(arg0) + 0x7C)));
                }
                if (effectSpawnRay(&local.spA0, &local.sp78, temp_f20_2, var_s0_2 & 0xFFFF, (s32) (*(u8 *)((u8 *)(arg0) + 4)), 2, 1, 0, (*(s32 *)((u8 *)(arg0) + 0x504)), unitIsState2(arg0) == 0) >= 0) {
                    soundSetVolumeByNearestPlayer(0x22, (*(f32 *)((u8 *)(arg0) + 0x24)), (*(f32 *)((u8 *)(arg0) + 0x2C)));
                    if ((*(s32 *)((u8 *)(arg0) + 0x10)) == 0) {
                        (*(s32 *)((u8 *)(arg0) + 8)) = 0xF0;
                    }
                    (*(s32 *)((u8 *)(arg0) + 0x4B4)) = (s32) D_801B4AA8;
                }
                goto block_139;
            case 4:
                local.spF8 = 0;
                if ((*(s32 *)((u8 *)(arg0) + 0x18)) == 1) {
                    var_f0_3 = D_auto_800722E4;
                    var_f2_2 = D_auto_800722E8;
                } else {
                    var_f0_3 = D_auto_800722EC;
                    var_f2_2 = D_auto_800722F0;
                }
                local.sp100 = var_f0_3;
                local.spFC = var_f2_2;
                matrixTransformPoint(arg0 + 0x40C, &local.spF8, &local.sp108);
                (*(f32 *)((u8 *)(arg0) + 0x3D0)) = (f32) ((f64) (*(f32 *)((u8 *)(arg0) + 0x3D0)) + D_800722F8);
                local.spD8 = local.sp110;
                local.spD0 = local.sp108;
                local.spD4 = local.sp10C;
                temp_f0 = (*(f32 *)((u8 *)(arg0) + 0x42C)) * D_auto_80072300;
                local.spE4 = temp_f0;
                temp_f2 = (*(f32 *)((u8 *)(arg0) + 0x434)) * D_auto_80072300;
                local.spE8 = -temp_f0;
                local.spE0 = temp_f2;
                local.spEC = temp_f2;
                if ((*(f32 *)((u8 *)(arg0) + 0x42C)) < 0.0f) {
                    var_fp = -angleFromRadiansLookup((*(f32 *)((u8 *)(arg0) + 0x434)));
                } else {
                    var_fp = angleFromRadiansLookup((*(f32 *)((u8 *)(arg0) + 0x434)));
                }
                var_s0_3 = 0;
                if ((*(u16 *)((u8 *)(arg0) + 0x14)) & 0x2000) {
                    temp_f22 = D_auto_80072304;
                    temp_f20_3 = D_auto_80072308;
loop_73:
                    temp_f0_2 = randomFloatScaled(D_auto_8007230C) - D_auto_80072310;
                    local.spF4 = (-local.spEC * temp_f0_2) / temp_f20_3;
                    local.spF0 = (-local.spE8 * temp_f0_2) / temp_f20_3;
                    local.sp11C = local.spE4 + ((local.spEC * temp_f0_2) / temp_f22);
                    local.sp118 = local.spE0 + ((local.spE8 * temp_f0_2) / temp_f22);
                    if ((effectSpawnKind02(&local.spD0, &local.sp118, &local.spF0, var_fp & 0xFFFF, (s32) (*(u8 *)((u8 *)(arg0) + 4)), 0xE, 0, 0x10, (*(s32 *)((u8 *)(arg0) + 0x504)), unitIsState2(arg0) == 0) >= 0) && (var_s0_3 == 0)) {
                        soundSetVolumeByNearestPlayer(0xA, (*(f32 *)((u8 *)(arg0) + 0x24)), (*(f32 *)((u8 *)(arg0) + 0x2C)));
                        (*(s32 *)((u8 *)(arg1) + 4)) = (s32) D_801B4AA8;
                        if ((*(s32 *)((u8 *)(arg0) + 0x10)) == 0) {
                            (*(s32 *)((u8 *)(arg0) + 8)) = 0xF0;
                        }
                        (*(s32 *)((u8 *)(arg0) + 0x4B4)) = (s32) D_801B4AA8;
                    }
                    var_s0_3 += 1;
                    if (var_s0_3 < 3) {
                        goto loop_73;
                    }
                } else {
                    local.spF4 = 0.0f;
                    local.spF0 = 0.0f;
                    temp_s1 = var_fp & 0xFFFF;
                    effectSpawnKind02(&local.spD0, &local.spE0, &local.spF0, temp_s1, (s32) (*(u8 *)((u8 *)(arg0) + 4)), 0xE, 0, 0x10, (*(s32 *)((u8 *)(arg0) + 0x504)), unitIsState2(arg0) == 0);
                    local.spF4 = -local.spEC / D_auto_80072318;
                    local.spF0 = -local.spE8 / D_auto_80072318;
                    local.spE4 += local.spEC / D_auto_80072314;
                    local.spE0 += local.spE8 / D_auto_80072314;
                    if (effectSpawnKind02(&local.spD0, &local.spE0, &local.spF0, temp_s1, (s32) (*(u8 *)((u8 *)(arg0) + 4)), 0xE, 0, 0x10, (*(s32 *)((u8 *)(arg0) + 0x504)), unitIsState2(arg0) == 0) >= 0) {
                        soundSetVolumeByNearestPlayer(0xA, (*(f32 *)((u8 *)(arg0) + 0x24)), (*(f32 *)((u8 *)(arg0) + 0x2C)));
                        (*(s32 *)((u8 *)(arg1) + 4)) = (s32) D_801B4AA8;
                        if ((*(s32 *)((u8 *)(arg0) + 0x10)) == 0) {
                            (*(s32 *)((u8 *)(arg0) + 8)) = 0xF0;
                        }
                        (*(s32 *)((u8 *)(arg0) + 0x4B4)) = (s32) D_801B4AA8;
                    }
                    local.spF4 = local.spEC / D_auto_80072320;
                    local.spF0 = local.spE8 / D_auto_80072320;
                    local.spE4 -= local.spEC / D_auto_8007231C;
                    local.spE0 -= local.spE8 / D_auto_8007231C;
                    effectSpawnKind02(&local.spD0, &local.spE0, &local.spF0, var_fp & 0xFFFF, (s32) (*(u8 *)((u8 *)(arg0) + 4)), 0xE, 0, 0x10, (*(s32 *)((u8 *)(arg0) + 0x504)), unitIsState2(arg0) == 0);
                }
                goto block_139;
            case 5:
            case 10:
                local.sp130 = 0;
                if ((*(s32 *)((u8 *)(arg0) + 0x18)) == 1) {
                    var_f0_4 = D_auto_80072324;
                    var_f2_3 = D_auto_80072328;
                } else {
                    var_f0_4 = D_auto_8007232C;
                    var_f2_3 = D_auto_80072330;
                }
                local.sp138 = var_f0_4;
                local.sp134 = var_f2_3;
                matrixTransformPoint(arg0 + 0x40C, &local.sp130, &local.sp140);
                local.sp120 = local.sp140;
                local.sp124 = local.sp144;
                local.sp128 = local.sp148;
                temp_f2_2 = (*(f32 *)((u8 *)(arg0) + 0x3FC)) * D_auto_80072334;
                if (D_auto_80072338 <= temp_f2_2) {
                    var_s0_4 = (s32) (temp_f2_2 - D_auto_80072338) | 0x80000000;
                } else {
                    var_s0_4 = (s32) temp_f2_2;
                }
                var_a3 = 8;
                temp_t0_2 = unitIsState2(arg0) == 0;
                if ((*(u32 *)((u8 *)(arg1) + 0)) == 5) {
                    var_a3 = 0x12;
                }
                var_v0_3 = 0x16;
                if (!((*(u16 *)((u8 *)(arg0) + 0x14)) & 0x2000)) {
                    var_v0_3 = 4;
                }
                if (effectKind0CSpawn(&local.sp120, var_s0_4 & 0xFFFF, (*(u8 *)((u8 *)(arg0) + 4)), var_a3, 0x26, var_v0_3, (*(s32 *)((u8 *)(arg0) + 0x504)), temp_t0_2) == 0) {
                    soundSetVolumeByNearestPlayer(9, (*(f32 *)((u8 *)(arg0) + 0x24)), (*(f32 *)((u8 *)(arg0) + 0x2C)));
                    if ((*(s32 *)((u8 *)(arg0) + 0x10)) == 0) {
                        (*(s32 *)((u8 *)(arg0) + 8)) = 0xF0;
                    }
                    (*(s32 *)((u8 *)(arg0) + 0x4B4)) = (s32) D_801B4AA8;
                }
                if ((*(u16 *)((u8 *)(arg0) + 0x14)) & 0x2000) {
                    (*(s16 *)((u8 *)(arg0) + 0x48A)) = 1;
                }
                goto block_139;
            case 6:
            case 7:
                local.sp160 = 0;
                local.sp168 = D_auto_8007233C;
                local.sp164 = D_auto_80072340;
                matrixTransformPoint(arg0 + 0x40C, &local.sp160, &local.sp170);
                local.sp150 = local.sp170;
                local.sp154 = local.sp174;
                local.sp158 = local.sp178;
                if ((*(f32 *)((u8 *)(arg0) + 0x42C)) < 0.0f) {
                    var_a1 = -angleFromRadiansLookup((*(f32 *)((u8 *)(arg0) + 0x434)));
                } else {
                    var_a1 = angleFromRadiansLookup((*(f32 *)((u8 *)(arg0) + 0x434)));
                }
                temp_v1_5 = (*(u32 *)((u8 *)(arg1) + 0));
                switch (temp_v1_5) {
                case 6:
                    if (effectSpawnKind0E(&local.sp150, var_a1 & 0xFFFF, (*(u8 *)((u8 *)(arg0) + 4)), (*(s32 *)((u8 *)(arg0) + 0x504))) >= 0) {
                        soundPlayEffectSlot(0x2D, 0);
                    }
                    break;
                case 7:
                    effectSpawnKind0F(&local.sp150, var_a1 & 0xFFFF, (*(u8 *)((u8 *)(arg0) + 4)), (*(s32 *)((u8 *)(arg0) + 0x504)));
                    break;
                }
                goto block_139;
            case 12:
                if ((*(u16 *)((u8 *)(arg0) + 0x14)) & 0x2000) {
                    temp_f0_3 = -(*(f32 *)((u8 *)(arg0) + 0x74)) * D_auto_80072344;
                    local.sp184 = temp_f0_3;
                    temp_f2_3 = -(*(f32 *)((u8 *)(arg0) + 0x7C)) * D_auto_80072344;
                    local.sp188 = -temp_f0_3;
                    local.sp180 = temp_f2_3;
                    local.sp18C = temp_f2_3;
                    local.spEC = (*(f32 *)((u8 *)(arg0) + 0x24));
                    local.spE8 = (*(f32 *)((u8 *)(arg0) + 0x2C));
                    effectSpawnKind1E(&local.spE8, &local.sp180, &local.sp188, (*(u8 *)((u8 *)(arg0) + 4)), 0, 0);
                    (*(s16 *)((u8 *)(arg0) + 0x498)) = 1;
                    goto block_139;
                }
                local.sp11C = (*(f32 *)((u8 *)(arg0) + 0x24));
                local.sp118 = (*(f32 *)((u8 *)(arg0) + 0x2C));
                if (effectSpawnKind1DMarker(&local.sp118, (*(u8 *)((u8 *)(arg0) + 4))) >= 0) {
                    soundSetVolumeByNearestPlayer(0x19, (*(f32 *)((u8 *)(arg0) + 0x24)), (*(f32 *)((u8 *)(arg0) + 0x2C)));
                    goto block_139;
                }
                break;
            case 13:
                local.sp190 = (*(s32 *)((u8 *)(&D_80072238) + 0));
                local.sp194 = (*(s32 *)((u8 *)(&D_80072238) + 4));
                local.sp198 = (*(s32 *)((u8 *)(&D_80072238) + 8));
                if ((*(u16 *)((u8 *)(arg0) + 0x14)) & 0x2000) {
                    temp_f0_4 = -(*(f32 *)((u8 *)(arg0) + 0x74)) * D_auto_80072348;
                    local.sp1B4 = temp_f0_4;
                    temp_f2_4 = -(*(f32 *)((u8 *)(arg0) + 0x7C)) * D_auto_80072348;
                    local.sp1B8 = -temp_f0_4;
                    local.sp1B0 = temp_f2_4;
                    local.sp1BC = temp_f2_4;
                    local.sp18C = (*(f32 *)((u8 *)(arg0) + 0x24));
                    local.sp188 = (*(f32 *)((u8 *)(arg0) + 0x2C));
                    temp_f2_5 = ((*(f32 *)((u8 *)(arg0) + 0x34)) * D_auto_8007234C) + D_auto_80072350;
                    if (!(D_auto_80072354 <= temp_f2_5)) {
                        var_v0_4 = (s32) temp_f2_5 & 0xFFFF;
                    } else {
                        var_v0_4 = ((s32) (temp_f2_5 - D_auto_80072354) | 0x80000000) & 0xFFFF;
                    }
                    effectSpawnKind1E(&local.sp188, &local.sp1B0, &local.sp1B8, (*(u8 *)((u8 *)(arg0) + 4)), var_v0_4, 1);
                    (*(s16 *)((u8 *)(arg0) + 0x49A)) = 1;
                    goto block_139;
                }
                temp_v1_6 = (*(s32 *)((u8 *)(arg0) + 0x18));
                if (temp_v1_6 != 1) {
                    if ((temp_v1_6 != 0) && (var_a0_4 = arg0 + 0x54, (temp_v1_6 != 2))) {

                    } else {
                        local.sp198 = D_auto_8007235C;
                        goto block_127;
                    }
                } else {
                    local.sp198 = D_auto_80072358;
block_127:
                    var_a0_4 = arg0 + 0x54;
                }
                matrixTransformPoint(var_a0_4, &local.sp190, &local.sp1A0);
                local.spEC = local.sp1A0;
                local.spE8 = local.sp1A8;
                local.sp184 = (*(f32 *)((u8 *)(arg0) + 0x24));
                local.sp180 = (*(f32 *)((u8 *)(arg0) + 0x2C));
                temp_f2_6 = ((*(f32 *)((u8 *)(arg0) + 0x34)) * D_auto_80072360) + D_auto_80072364;
                temp_a0_3 = (*(u8 *)((u8 *)(playerGetRecord((*(u8 *)((u8 *)(arg0) + 4)))) + 0x1AE));
                if (D_auto_80072368 <= temp_f2_6) {
                    var_a3_2 = (s32) (temp_f2_6 - D_auto_80072368) | 0x80000000;
                } else {
                    var_a3_2 = (s32) temp_f2_6;
                }
                if (effectSpawnKind1B(temp_a0_3, (*(u8 *)((u8 *)(arg0) + 4)), 0, var_a3_2 & 0xFFFF, &local.spE8, &local.sp180, arg0, 0, 0) >= 0) {
                    goto block_139;
                }
                break;
            case 14:
                temp_f20_4 = D_auto_80072370;
                local.sp1B4 = D_auto_8007236C;
                local.sp1B0 = (*(f32 *)((u8 *)(arg0) + 0x24)) + temp_f20_4;
                local.sp1B8 = (*(f32 *)((u8 *)(arg0) + 0x2C));
                effectSpawnKind26(&local.sp1B0, 0x11);
                local.sp1B0 = (*(f32 *)((u8 *)(arg0) + 0x24)) - temp_f20_4;
                effectSpawnKind26(&local.sp1B0, 0x11);
                local.sp1B8 = (*(f32 *)((u8 *)(arg0) + 0x2C)) + temp_f20_4;
                local.sp1B0 = (*(f32 *)((u8 *)(arg0) + 0x24));
                effectSpawnKind26(&local.sp1B0, 0x11);
                local.sp1B8 = (*(f32 *)((u8 *)(arg0) + 0x2C)) - temp_f20_4;
                effectSpawnKind26(&local.sp1B0, 0x11);
                (*(s32 *)((u8 *)(arg0) + 0x4B0)) = (s32) D_801B4AA8;
                goto block_139;
            case 15:
                temp_v0_3 = (*(s32 *)((u8 *)(arg0) + 0xC));
                var_v0_5 = temp_v0_3 + 0x384;
                if (temp_v0_3 == 0) {
                    var_v0_5 = D_801B4AA8 + 0x384;
                }
                (*(s32 *)((u8 *)(arg0) + 0xC)) = var_v0_5;
                (*(s32 *)((u8 *)(arg0) + 8)) = 0xF0;
                goto block_139;
            }
        } else if ((((*(s16 *)((u8 *)((((*(u32 *)((u8 *)(arg1) + 0)) * 2) + arg0)) + 0x480)) == 0) & (arg2 & 0xFF)) && (unitIsState2(arg0) == 0)) {
            soundSetVolumeByNearestPlayer(0x20, (*(f32 *)((u8 *)(arg0) + 0x24)), (*(f32 *)((u8 *)(arg0) + 0x2C)));
        }
    }
}

void unitUpdateShake(void *arg0) {
    f32 temp_f0;
    f32 temp_f10;
    f32 temp_f20;
    f32 temp_f20_2;
    f32 temp_f22;
    f32 temp_f22_2;
    f32 temp_f2;
    f32 temp_f4;
    f32 temp_f4_2;
    f32 temp_f6;
    f32 temp_f6_2;
    f32 var_f0;
    f32 var_f4;

    temp_f4 = (*(f32 *)((u8 *)(arg0) + 0x3E8));
    if ((f64) temp_f4 != 0.0) {
        (*(f32 *)((u8 *)(arg0) + 0x3E8)) = (f32) (temp_f4 - (*(f32 *)((u8 *)(arg0) + 0x3EC)));
        (*(f32 *)((u8 *)(arg0) + 0x3EC)) = (f32) ((f64) (*(f32 *)((u8 *)(arg0) + 0x3EC)) + D_80072378);
        if ((f64) (*(f32 *)((u8 *)(arg0) + 0x3E8)) < 0.0) {
            (*(f32 *)((u8 *)(arg0) + 0x3E8)) = 0.0f;
            (*(f32 *)((u8 *)(arg0) + 0x3EC)) = 0.0f;
        }
        if (D_auto_80072380 < (f64) (*(f32 *)((u8 *)(arg0) + 0x3E8))) {
            (*(f32 *)((u8 *)(arg0) + 0x3E8)) = (f32) D_auto_80072388;
        }
    }
    temp_f10 = D_auto_802D8150 - (((*(f32 *)((u8 *)(arg0) + 0x38C)) * (*(f32 *)((u8 *)(arg0) + 0x74))) + ((*(f32 *)((u8 *)(arg0) + 0x390)) * (*(f32 *)((u8 *)(arg0) + 0x7C))));
    temp_f4_2 = D_auto_802D8154 - (((*(f32 *)((u8 *)(arg0) + 0x38C)) * (*(f32 *)((u8 *)(arg0) + 0x7C))) + ((*(f32 *)((u8 *)(arg0) + 0x390)) * -(*(f32 *)((u8 *)(arg0) + 0x74))));
    D_auto_802D8150 = temp_f10;
    D_auto_802D8154 = temp_f4_2;
    (*(f32 *)((u8 *)(arg0) + 0x3D0)) = (f32) ((*(f32 *)((u8 *)(arg0) + 0x3D0)) + (temp_f10 / D_auto_8007238C));
    (*(f32 *)((u8 *)(arg0) + 0x3D4)) = (f32) ((*(f32 *)((u8 *)(arg0) + 0x3D4)) + (temp_f4_2 / D_auto_8007238C));
    if ((*(f32 *)((u8 *)(arg0) + 0x3B4)) != 0.0f) {
        temp_f20 = D_auto_80072390;
        temp_f22 = D_auto_80072394;
        (*(f32 *)((u8 *)(arg0) + 0x3C8)) = (f32) ((*(f32 *)((u8 *)(arg0) + 0x3C8)) + (randomFloatScaled(temp_f20) - temp_f22));
        (*(f32 *)((u8 *)(arg0) + 0x3CC)) = (f32) ((*(f32 *)((u8 *)(arg0) + 0x3CC)) + (randomFloatScaled(temp_f20) - temp_f22));
    }
    (*(f32 *)((u8 *)(arg0) + 0x3C8)) = (f32) ((*(f32 *)((u8 *)(arg0) + 0x3C8)) + (*(f32 *)((u8 *)(arg0) + 0x3D0)));
    (*(f32 *)((u8 *)(arg0) + 0x3CC)) = (f32) ((*(f32 *)((u8 *)(arg0) + 0x3CC)) + (*(f32 *)((u8 *)(arg0) + 0x3D4)));
    (*(f32 *)((u8 *)(arg0) + 0x3D0)) = (f32) ((*(f32 *)((u8 *)(arg0) + 0x3D0)) - ((*(f32 *)((u8 *)(arg0) + 0x3C8)) / D_auto_80072398));
    temp_f6 = (*(f32 *)((u8 *)(arg0) + 0x3D0));
    (*(f32 *)((u8 *)(arg0) + 0x3D4)) = (f32) ((*(f32 *)((u8 *)(arg0) + 0x3D4)) - ((*(f32 *)((u8 *)(arg0) + 0x3CC)) / D_auto_80072398));
    temp_f0 = (*(f32 *)((u8 *)(arg0) + 0x3D4));
    temp_f22_2 = D_auto_800723A0;
    var_f4 = (*(f32 *)((u8 *)(arg0) + 0x3C8));
    (*(f32 *)((u8 *)(arg0) + 0x3D0)) = (f32) (temp_f6 - (temp_f6 / D_auto_8007239C));
    (*(f32 *)((u8 *)(arg0) + 0x3D4)) = (f32) (temp_f0 - (temp_f0 / D_auto_8007239C));
    if (temp_f22_2 < var_f4) {
        var_f4 = temp_f22_2;
    }
    (*(f32 *)((u8 *)(arg0) + 0x3C8)) = var_f4;
    if (var_f4 < D_auto_800723A4) {
        var_f4 = D_auto_800723A4;
    }
    var_f0 = (*(f32 *)((u8 *)(arg0) + 0x3CC));
    (*(f32 *)((u8 *)(arg0) + 0x3C8)) = var_f4;
    if (temp_f22_2 < var_f0) {
        var_f0 = temp_f22_2;
    }
    (*(f32 *)((u8 *)(arg0) + 0x3CC)) = var_f0;
    if (var_f0 < D_auto_800723A4) {
        var_f0 = D_auto_800723A4;
    }
    (*(f32 *)((u8 *)(arg0) + 0x3CC)) = var_f0;
    temp_f20_2 = D_auto_800723A8;
    (*(f32 *)((u8 *)(arg0) + 0x3D8)) = (f32) (randomFloatScaled((*(f32 *)((u8 *)(arg0) + 0x3E0))) - ((*(f32 *)((u8 *)(arg0) + 0x3E0)) / temp_f20_2));
    temp_f6_2 = (*(f32 *)((u8 *)(arg0) + 0x3E0));
    temp_f2 = (*(f32 *)((u8 *)(arg0) + 0x3E4));
    (*(f32 *)((u8 *)(arg0) + 0x3DC)) = (f32) (randomFloatScaled((*(f32 *)((u8 *)(arg0) + 0x3E4))) - ((*(f32 *)((u8 *)(arg0) + 0x3E4)) / temp_f20_2));
    (*(f32 *)((u8 *)(arg0) + 0x3E0)) = (f32) (temp_f6_2 - (temp_f6_2 / temp_f22_2));
    (*(f32 *)((u8 *)(arg0) + 0x3E4)) = (f32) (temp_f2 - (temp_f2 / temp_f22_2));
}
#else
INCLUDE_ASM("span_1000", unitFireWeapon);
INCLUDE_ASM("span_1000", unitUpdateShake);
#endif


void unitPlayHitSound(CombatUnit *unit, s32 sound) {
    s32 handle;

    if (!unit->value464 && unit->value3B4 > D_800723B0 && unitIsState1(unit)) {
        handle = soundPlayEffectSlot(sound, 0);
        if (unit->value3B4 < D_auto_800723B8) {
            soundSetVolume(handle, (s16)((unit->value3B4 + unit->value3B4) * D_auto_800723BC));
        }
        unit->value464 = 32;
    }
}
#ifdef NON_MATCHING
s32 playerAddKill(s32, s32);

void unitAwardKillPoints(void *arg0, s32 arg1, s32 arg2) {
    s32 var_a3;
    s32 temp_a0;
    s32 temp_a1;
    s32 temp_a1_2;
    s32 temp_s2;
    s32 temp_v0;
    s32 temp_v0_3;
    s32 temp_v0_5;
    s32 temp_v1;
    s32 var_a0;
    s32 var_v0;
    s32 var_v0_3;
    s32 var_v1;
    s32 var_v1_2;
    u16 var_v0_2;
    u32 temp_v1_2;
    u32 temp_v1_5;
    void *temp_a0_2;
    void *temp_a0_3;
    void *temp_v0_2;
    void *temp_v0_4;
    void *temp_v1_3;
    void *temp_v1_4;
    void *temp_v1_6;

    temp_s2 = playerGetRecord((*(u8 *)((u8 *)(arg0) + 4)));
    var_v0 = arg1 < 0x14U;
    if ((value80137900Get() == 0) && (arg2 != 0)) {
        soundSetVolumeByNearestPlayer(0x2B, (*(f32 *)((u8 *)(arg0) + 0x24)), (*(f32 *)((u8 *)(arg0) + 0x2C)));
        playerShowTimedMessage(temp_s2, arg1 + 0xB, 0x40400000);
        playerRecordAddScore(temp_s2, 0x64);
        var_v0 = arg1 < 0x14U;
    }
    if (var_v0 != 0) {
        switch (arg1) {
        case 0:
            temp_a1 = (*(s32 *)((u8 *)(arg0) + 0x1C));
            temp_v1 = (*(s32 *)((u8 *)(arg0) + 0x20));
            if (temp_a1 >= temp_v1) {
                (*(u16 *)((u8 *)(arg0) + 0x4A0)) = (u16) ((*(u16 *)((u8 *)(arg0) + 0x4A0)) + 1);
                if ((*(s32 *)((u8 *)(arg0) + 0x474)) == 0) {
                    (*(s32 *)((u8 *)(arg0) + 0x474)) = 0x10;
                    return;
                }
            } else {
                temp_a0 = (*(s32 *)((u8 *)(arg0) + 0x20));
                temp_v0 = temp_a1 + (s32) ((f32) temp_v1 * D_auto_80072410);
                (*(s32 *)((u8 *)(arg0) + 0x1C)) = temp_v0;
                if (temp_a0 < temp_v0) {
                    (*(s32 *)((u8 *)(arg0) + 0x1C)) = temp_a0;
                    return;
                }
                return;
            }
            break;
        case 3:
            (*(u16 *)((u8 *)(arg0) + 0x48A)) = (u16) ((*(u16 *)((u8 *)(arg0) + 0x48A)) + 5);
            if ((*(s32 *)((u8 *)(arg0) + 0x474)) == 0) {
                (*(s32 *)((u8 *)(arg0) + 0x474)) = 5;
                return;
            }
            break;
        case 7:
            (*(u16 *)((u8 *)(arg0) + 0x496)) = (u16) ((*(u16 *)((u8 *)(arg0) + 0x496)) + 5);
            if ((*(s32 *)((u8 *)(arg0) + 0x474)) == 0) {
                (*(s32 *)((u8 *)(arg0) + 0x474)) = 0xB;
                return;
            }
            break;
        case 1:
            (*(u16 *)((u8 *)(arg0) + 0x48C)) = (u16) ((*(u16 *)((u8 *)(arg0) + 0x48C)) + 1);
            if ((*(s32 *)((u8 *)(arg0) + 0x474)) == 0) {
                (*(s32 *)((u8 *)(arg0) + 0x474)) = 6;
                return;
            }
            break;
        case 15:
            (*(u16 *)((u8 *)(arg0) + 0x48E)) = (u16) ((*(u16 *)((u8 *)(arg0) + 0x48E)) + 5);
            if ((*(s32 *)((u8 *)(arg0) + 0x474)) == 0) {
                (*(s32 *)((u8 *)(arg0) + 0x474)) = 7;
                return;
            }
            break;
        case 2:
            (*(u16 *)((u8 *)(arg0) + 0x488)) = (u16) ((*(u16 *)((u8 *)(arg0) + 0x488)) + 5);
            if ((*(s32 *)((u8 *)(arg0) + 0x474)) == 0) {
                (*(s32 *)((u8 *)(arg0) + 0x474)) = 4;
                return;
            }
            break;
        case 9:
            (*(u16 *)((u8 *)(arg0) + 0x498)) = (u16) ((*(u16 *)((u8 *)(arg0) + 0x498)) + 5);
            if ((*(s32 *)((u8 *)(arg0) + 0x474)) == 0) {
                (*(s32 *)((u8 *)(arg0) + 0x474)) = 0xC;
                return;
            }
            break;
        case 10:
            var_v0_2 = (*(u16 *)((u8 *)(arg0) + 0x49A)) + 2;
block_26:
            (*(u16 *)((u8 *)(arg0) + 0x49A)) = var_v0_2;
            if ((*(s32 *)((u8 *)(arg0) + 0x474)) == 0) {
                (*(s32 *)((u8 *)(arg0) + 0x474)) = 0xD;
                return;
            }
            break;
        case 19:
            var_v0_2 = (*(u16 *)((u8 *)(arg0) + 0x49A)) + 1;
            goto block_26;
        case 5:
            temp_v1_2 = (*(u32 *)((u8 *)(arg0) + 0x468));
            switch (temp_v1_2) {
            default:
                var_v1 = temp_v1_2 * 2;
                if (temp_v1_2 != 1) {
                    return;
                }
block_34:
                temp_v1_3 = var_v1 + arg0;
                (*(u16 *)((u8 *)(temp_v1_3) + 0x480)) = (u16) ((*(u16 *)((u8 *)(temp_v1_3) + 0x480)) + 0x1E);
                temp_v0_2 = ((*(u32 *)((u8 *)(arg0) + 0x468)) * 2) + arg0;
                (*(u16 *)((u8 *)(temp_v0_2) + 0x480)) = (u16) (*(u16 *)((u8 *)(temp_v0_2) + 0x480));
                return;
            case 3:
                var_v1 = (*(u32 *)((u8 *)(arg0) + 0x468)) * 2;
                goto block_34;
            case 2:
                temp_v1_4 = ((*(u32 *)((u8 *)(arg0) + 0x468)) * 2) + arg0;
                (*(u16 *)((u8 *)(arg0) + 0x484)) = (u16) ((*(u16 *)((u8 *)(arg0) + 0x484)) + 0x46);
                (*(u16 *)((u8 *)(temp_v1_4) + 0x480)) = (u16) (*(u16 *)((u8 *)(temp_v1_4) + 0x480));
                return;
            }
            break;
        case 11:
            temp_a1_2 = (*(s32 *)((u8 *)(arg0) + 0x20));
            temp_v0_3 = (*(s32 *)((u8 *)(arg0) + 0x1C)) + (s32) ((f32) (*(s32 *)((u8 *)(arg0) + 0x20)) * D_auto_80072414);
            (*(s32 *)((u8 *)(arg0) + 0x1C)) = temp_v0_3;
            if (temp_a1_2 < temp_v0_3) {
                (*(s32 *)((u8 *)(arg0) + 0x1C)) = temp_a1_2;
            }
            if (D_80134E69 == 0) {
                temp_v1_5 = (*(u32 *)((u8 *)(arg0) + 0x468));
                switch (temp_v1_5) {
                default:
                    var_v1_2 = temp_v1_5 * 2;
                    if (temp_v1_5 != 1) {
                        return;
                    }
block_45:
                    temp_v1_6 = var_v1_2 + arg0;
                    (*(u16 *)((u8 *)(temp_v1_6) + 0x480)) = (u16) ((*(u16 *)((u8 *)(temp_v1_6) + 0x480)) + 0xF);
                    return;
                case 3:
                    var_v1_2 = (*(u32 *)((u8 *)(arg0) + 0x468)) * 2;
                    goto block_45;
                case 2:
                    (*(u16 *)((u8 *)(arg0) + 0x484)) = (u16) ((*(u16 *)((u8 *)(arg0) + 0x484)) + 0x23);
                    return;
                }
            }
            break;
        case 4:
            (*(u16 *)((u8 *)(arg0) + 0x14)) = (u16) ((*(u16 *)((u8 *)(arg0) + 0x14)) | 0x80);
            return;
        case 8:
            temp_a0_2 = (*(void **)((u8 *)(arg0) + 0x4FC));
            if ((temp_a0_2 != NULL) && ((*(s32 *)((u8 *)(arg0) + 0x500)) == (*(s32 *)((u8 *)(temp_a0_2) + 4)))) {
                (*(s32 *)((u8 *)(temp_a0_2) + 0x18)) = (s32) ((*(s32 *)((u8 *)(temp_a0_2) + 0x18)) + 0x64);
                return;
            }
            var_a0 = (s32) (*(f32 *)((u8 *)(arg0) + 0x24));
            var_a3 = 0x64;
block_56:
            temp_v0_4 = effectSpawnKind17(var_a0, (s32) (*(f32 *)((u8 *)(arg0) + 0x2C)), (*(u8 *)((u8 *)(arg0) + 4)), var_a3, (*(s32 *)((u8 *)(arg0) + 0x504)));
            (*(void **)((u8 *)(arg0) + 0x4FC)) = temp_v0_4;
            if (temp_v0_4 != NULL) {
                (*(s32 *)((u8 *)(arg0) + 0x500)) = (s32) (*(s32 *)((u8 *)(temp_v0_4) + 4));
                return;
            }
            break;
        case 18:
            temp_a0_3 = (*(void **)((u8 *)(arg0) + 0x4FC));
            if ((temp_a0_3 != NULL) && ((*(s32 *)((u8 *)(arg0) + 0x500)) == (*(s32 *)((u8 *)(temp_a0_3) + 4)))) {
                (*(s32 *)((u8 *)(temp_a0_3) + 0x18)) = (s32) ((*(s32 *)((u8 *)(temp_a0_3) + 0x18)) + 0x19);
                return;
            }
            var_a0 = (s32) (*(f32 *)((u8 *)(arg0) + 0x24));
            var_a3 = 0x19;
            goto block_56;
        case 12:
            if (D_80134E68 != 0) {
                temp_v0_5 = (*(s32 *)((u8 *)(arg0) + 0xC));
                var_v0_3 = temp_v0_5 + 0x384;
                if (temp_v0_5 == 0) {
                    (*(s32 *)((u8 *)(arg0) + 8)) = 0xF0;
                    var_v0_3 = D_801B4AA8 + 0x384;
                }
                (*(s32 *)((u8 *)(arg0) + 0xC)) = var_v0_3;
                return;
            }
            (*(u16 *)((u8 *)(arg0) + 0x49E)) = (u16) ((*(u16 *)((u8 *)(arg0) + 0x49E)) + 1);
            if ((*(s32 *)((u8 *)(arg0) + 0x474)) == 0) {
                (*(s32 *)((u8 *)(arg0) + 0x474)) = 0xF;
                return;
            }
            break;
        case 13:
            playerAddKill(temp_s2, 0);
            return;
        case 16:
            (*(u16 *)((u8 *)(arg0) + 0x49C)) = (u16) ((*(u16 *)((u8 *)(arg0) + 0x49C)) + 3);
            if ((*(s32 *)((u8 *)(arg0) + 0x474)) == 0) {
                (*(s32 *)((u8 *)(arg0) + 0x474)) = 0xE;
                return;
            }
            break;
        case 14:
            playerAddScoreById((*(u8 *)((u8 *)(arg0) + 4)), 0x384);
            break;
        }
    }
}

#else
INCLUDE_ASM("span_1000", unitAwardKillPoints);
#endif

#include "game/sys_80076000.h"
#include "shared/bt_span_1000_code_800f29f0.h"
#include "shared/bt_span_1000_code_8010bfdc.h"
#include <ultra64.h>
#include "shared/bt_span_1000_code_80094704.h"

void unitDropRewardByKind(ButtonBinding *arg0, u32 arg1) {
    switch (arg1) {
    case 23:
        break;
    case 22:
        switch (randomNext() & 0x1F) {
        case 0:
            unitAwardKillPoints(arg0, 1, 0);
            break;
        case 1:
        case 2:
        case 3:
        case 4:
        case 5:
        case 6:
            unitAwardKillPoints(arg0, 2, 0);
            break;
        case 7:
        case 8:
        case 9:
        case 10:
        case 11:
        case 12:
            unitAwardKillPoints(arg0, 3, 0);
            break;
        case 13:
        case 14:
            unitAwardKillPoints(arg0, 4, 0);
            break;
        case 15:
        case 16:
        case 17:
        case 18:
        case 19:
            unitAwardKillPoints(arg0, 7, 0);
            break;
        case 20:
        case 21:
            unitAwardKillPoints(arg0, 9, 0);
            break;
        case 22:
        case 23:
            unitAwardKillPoints(arg0, 0xF, 0);
            break;
        case 24:
        case 25:
            unitAwardKillPoints(arg0, 0xC, 0);
            break;
        case 26:
        case 27:
        case 28:
        case 29:
            unitAwardKillPoints(arg0, 0x12, 0);
            break;
        case 30:
        case 31:
            unitAwardKillPoints(arg0, 0x13, 0);
            break;
        }
        break;
    case 1:
        if ((arg0->channel != 0) && (D_801B4AA8 <= 0)) {
            unitAwardKillPoints(arg0, 1, 0);
        }
        break;
    default:
        unitAwardKillPoints(arg0, arg1, 0);
        break;
    }
}
#ifndef NON_MATCHING
INCLUDE_ASM("span_1000", unitUpdateDriveControl);
#endif
#include "game/sys_80076000.h"
#include "shared/bt_player.h"
#include "shared/bt_menu_render.h"
#include "shared/bt_records.h"
#include "shared/bt_externs.h"

void unitStopSoundShowMessage(Unknown8009BB5C *unit)
{
    if (unit->value45C != -1) {
        soundStopSlot(unit->value45C);
        unit->value45C = -1;
    }
    playerShowTimedMessage(playerGetRecord(unit->value04), 0x24, 3.0f);
}
#ifdef NON_MATCHING
#include "game/vehicle_data.h"
#include "shared/bt_span_1000_code_800e3bc0.h"

typedef struct ContactHit {
    struct QueryResult *object;
    f32 x;
    s32 value08;
    f32 z;
    u8 reserved10[8];
} ContactHit;

typedef struct ContactProbe {
    f32 x;
    f32 y;
    f32 z;
    s16 angle;
    s32 kind;
    s32 player;
    u8 friendly;
} ContactProbe;

typedef struct DriveInput {
    f32 value00;
    f32 value04;
    f32 value08;
    u8 flagC;
    u8 valueD;
    u8 flagE;
    u8 valueF;
    u8 active;
    u8 value11;
} DriveInput;

#define ANGLE_UNITS(degrees) ((u16)(u32)((degrees) * 182.04445f))

s32 unitUpdateDriveAuto(void *self, f32 *rawInput) {
    CombatUnit *unit = self;
    DriveInput *input = (DriveInput *)rawInput;
    ContactHit hits[35];
    ContactProbe probe;
    s32 hitCount;
    s32 reply[4];
    f32 m1[4][4];
    f32 m2[4][4];
    f32 m3[4][4];
    f32 maxSpeed;
    f32 stepLimit;
    f32 speedCap;
    f32 delta;
    f32 whine;
    f32 prevPos;
    f32 savedX;
    f32 savedZ;
    f32 volume;
    s32 collided;
    s32 event;
    s32 i;
    s32 hitAngle;
    ContactHit *hit;
    QueryCallback callback;
    s32 *defaults;
    s32 pending;

    collided = 0;
    event = 0;
    if (unit->value464 != 0) {
        unit->value464--;
    }
    if (unit->visible == 0) {
        return 0;
    }
    if (unit->value08 > 0) {
        unit->value08 -= 0x20;
        if (unit->value08 < 0) {
            unit->value08 = 0;
        }
    }
    if (unit->value0C < D_801B4AA8) {
        unit->value0C = 0;
        unit->value10 = 0;
    } else if (unit->value0C - 7 < D_801B4AA8) {
        unit->value08 = (D_801B4AA8 - unit->value0C) << 5;
    }

    if (input->active != 0 && !unitIsState2(unit) && *(s32 *)gameGetCurrentState() != 7) {
        if (unit->value4EC == 0) {
            unit->value4EC = D_801B4AA8;
        } else if (unit->value4EC + 0x3C < D_801B4AA8) {
            if (*((u8 *)playerGetRecord(unit->player) + 0x204) == 0) {
                unit->value400 = unit->value3FC;
            }
            unit->flags &= 0xFFFB;
            unit->value384 = unit->position[0];
            unit->value388 = unit->position[2];
        } else if (unit->value4EC + 5 < D_801B4AA8) {
            if (unit->value4F0 == -1) {
                unit->value4F0 = soundPlayEffectSlot(0x15, 0);
            }
        }
    } else {
        if (unit->value4F0 != -1) {
            soundSetVolume(unit->value4F0, 0);
            unit->value4F0 = -1;
        }
        unit->value4EC = 0;
    }

    unit->reserved408[0] = 0;
    if (unit->value46C + ((u8 *)&D_80125EC0)[unit->value468] < D_801B4AA8) {
        unit->reserved408[0] = 1;
    }
    unit->reserved408[1] = 0;
    if (unit->value478 + ((u8 *)&D_80125EC0)[unit->value474] < D_801B4AA8) {
        unit->reserved408[1] = 1;
    }

    maxSpeed = (f32)(D_801257B0 * 0.15);
    if (1.0f < maxSpeed) {
        maxSpeed = 1.0f;
    }
    if (maxSpeed < 0.1f) {
        maxSpeed = 0.1f;
    }
    unit->value3FC -= (-input->value08 * 100.0f) * unit->value3C0 * maxSpeed * 1.98f;
    unit->value3F0 = 0;

    speedCap = 1.0f;
    if (*(s32 *)gameGetCurrentState() == 7) {
        speedCap = 1.4f;
    }
    stepLimit = speedCap * 26.5f;
    delta = ((-stepLimit * input->value04) / 100.0f - *(f32 *)&unit->value4E8) / (4.0f / speedCap);
    whine = speedCap * 8.06f;
    if (whine < delta) {
        delta = whine;
    } else if (delta < -whine) {
        delta = -whine;
    }
    *(f32 *)&unit->value4E8 += delta;
    if (stepLimit < *(f32 *)&unit->value4E8) {
        *(f32 *)&unit->value4E8 = stepLimit;
    }
    if (*(f32 *)&unit->value4E8 < -stepLimit) {
        *(f32 *)&unit->value4E8 = -stepLimit;
    }

    prevPos = unit->railPos;
    unit->railPos = prevPos + *(f32 *)&unit->value4E8;
    if (unit->railPos < 0.0f) {
        if (*(f32 *)&unit->value4E8 < -15.9) {
            soundSetVolumeByNearestPlayer(0x17, unit->position[0], unit->position[2]);
        }
        *(f32 *)&unit->value4E8 = -*(f32 *)&unit->value4E8 / 0.82f;
        unit->railPos = 0.0f;
    }
    if (unit->railLength < unit->railPos) {
        if (15.9 < *(f32 *)&unit->value4E8) {
            soundSetVolumeByNearestPlayer(0x17, unit->position[0], unit->position[2]);
        }
        *(f32 *)&unit->value4E8 = -*(f32 *)&unit->value4E8 / 0.82f;
        unit->railPos = unit->railLength;
    }

    savedX = unit->position[0];
    savedZ = unit->position[2];
    unit->position[0] = unit->railZ + unit->railDirZ * unit->railPos;
    unit->position[1] = 0.0f;
    unit->position[2] = unit->railX + unit->railDirX * unit->railPos;
    spatialSampleMotionAt(unit->value4A4, (s32)unit->position[0], (s32)unit->position[2], ANGLE_UNITS(unit->value400));

    if (spatialBodyCollidesAny(unit->value4A4, (struct ContactResult *)hits, &hitCount) != 0) {
        defaults = &D_80072498;
        reply[0] = defaults[0];
        reply[1] = defaults[1];
        reply[2] = defaults[2];
        reply[3] = defaults[3];
        if (hitCount > 0) {
            hit = hits;
            for (i = 0; i < hitCount; i++, hit++) {
                if ((u32)hit->object < 4) {
                    collided = 1;
                    event = 2;
                    if (unit->value464 == 0 && unit->value3B4 > 0.3) {
                        if (unitIsState1(unit)) {
                            pending = soundPlayEffectSlot(0x11, 0);
                            if (unit->value3B4 < 0.5f) {
                                soundSetVolume(pending, (s16)(s32)((unit->value3B4 + unit->value3B4) * 28672.0f));
                            }
                            unit->value464 = 0x20;
                        }
                    }
                } else {
                    hitAngle = angleFromRadiansLookup(unit->railDirX);
                    if (unit->railDirZ < 0.0f) {
                        hitAngle = -hitAngle;
                    }
                    if (!(0.0f <= *(f32 *)&unit->value4E8)) {
                        hitAngle += 0x8000;
                    }
                    probe.angle = hitAngle;
                    probe.x = hit->x;
                    probe.z = hit->z;
                    callback = D_802C3804[((s32 *)hit->object)[2]].callback;
                    if (callback != 0) {
                        callback(hit->object, unit->effect, 0, &probe, reply);
                    }
                    switch (reply[0]) {
                    case 0:
                        collided = 1;
                        event = 1;
                        break;
                    case 3:
                        unitAwardKillPoints(unit, reply[1], 1);
                        break;
                    case 4: {
                        f32 a = *(f32 *)&unit->reserved38C[0];
                        f32 b = *(f32 *)&unit->reserved38C[4];
                        if (a < 0.0f) {
                            a = -a;
                        }
                        if (0.1f < a) {
                            unit->value3D0 -= 1.2f;
                        } else {
                            if (b < 0.0f) {
                                b = -b;
                            }
                            if (0.1f < b) {
                                unit->value3D0 -= 1.2f;
                            }
                        }
                        break;
                    }
                    case 5:
                        unit->value3D0 = (f32)(unit->value3D0 - 6.0);
                        break;
                    }
                }
                *(f32 *)&unit->value4E8 = 0.0f;
            }
        }
    }

    if (collided) {
        unit->position[0] = savedX;
        unit->railPos = prevPos;
        unit->position[2] = savedZ;
        spatialSampleMotionAt(unit->value4A4, (s32)unit->position[0], (s32)unit->position[2], ANGLE_UNITS(unit->value400));
        ((void (*)(CombatUnit *, s32))unitHandlerEmptyA)(unit, event);
        *(f32 *)&unit->value4E8 = 0.0f;
    }

    unitUpdateShake(unit);
    matrixIdentity(m1);
    matrixIdentity(m2);
    matrixRotateZByAngle((void *)m2, (void *)m1, ANGLE_UNITS(*(f32 *)&unit->value3C8[1]));
    matrixRotateXByAngle(m1, m2, ANGLE_UNITS(*(f32 *)&unit->value3C8[0]));
    matrixRotateYByAngle(m2, m1, ANGLE_UNITS(unit->value400));
    matrixIdentity(m3);
    vec3CopyToUnk30(m3, unit->position);
    matrixMultiply4x4(m1, m3, (f32 (*)[4])&unit->matrix);

    matrixIdentity(m1);
    matrixIdentity(m2);
    matrixRotateZByAngle((void *)m2, (void *)m1, ANGLE_UNITS(*(f32 *)&unit->value3C8[1]));
    matrixRotateXByAngle(m1, m2, ANGLE_UNITS(*(f32 *)&unit->value3C8[0]));
    matrixRotateYByAngle(m2, m1, ANGLE_UNITS(unit->value3FC));
    matrixIdentity(m3);
    vec3CopyToUnk30(m3, unit->position);
    matrixMultiply4x4(m1, m3, (f32 (*)[4])&unit->savedMatrix);

    if (input->flagC) {
        unitFireWeapon(unit, &unit->value468, input->valueD, 0);
    }
    if (input->flagE) {
        unitFireWeapon(unit, &unit->value474, input->valueF, 0);
    }

    if (unit->primary != 0 && (D_80135834 == 0 || unitIsState1(unit))) {
        f32 speed = *(f32 *)&unit->value4E8;

        if (speed < 0.0f) {
            volume = -speed / 21.2f;
        } else {
            volume = speed / 21.2f;
        }
        if (volume > 1.0) {
            volume = 1.0f;
        }
        if (volume > 0.1) {
            if (unit->value45C == -1) {
                unit->value45C = soundPlayEffectSlot(0x18, 1);
            }
            soundSetPitch(unit->value45C, volume + 0.8f);
            soundSetVolume(unit->value45C, (s16)(s32)(volume * 28672.0f));
        } else if (unit->value45C != -1) {
            soundStopSlot(unit->value45C);
            unit->value45C = -1;
        }
    } else if (unit->value45C != -1) {
        soundStopSlot(unit->value45C);
        unit->value45C = -1;
    }

    if (unit->value4FC != 0) {
        if (((s32 *)unit->value4FC)[1] != unit->shieldSerial) {
            unit->value4FC = 0;
        } else {
            s32 probeMotion = unit->value4A4;

            callback = D_802C3804[((s32 *)unit->value4FC)[2]].callback;
            if (callback != 0) {
                callback((struct QueryResult *)unit->value4FC, unit->effect, 5, &probeMotion, 0);
            }
        }
    }

    if (!(unit->flags & 4)) {
        if (unit->value45C != -1) {
            soundStopSlot(unit->value45C);
            unit->value45C = -1;
        }
        playerShowTimedMessage(playerGetRecord(unit->player), 0x24, 3.0f);
    }
    return 0;
}
#define UNIT_F32(unit, offset) (*(f32 *)((u8 *)(unit) + (offset)))
#define UNIT_S32(unit, offset) (*(s32 *)((u8 *)(unit) + (offset)))

s32 unitUpdateDriveControl(void *self, f32 *rawInput, u8 mode) {
    CombatUnit *unit = self;
    DriveInput *input = (DriveInput *)rawInput;
    ContactHit hits[32];
    ContactProbe probe;
    ContactProbe contactProbe;
    Kinematics k;
    s32 hitCount;
    s32 reply[4];
    s32 contactReply[4];
    f32 m1[4][4];
    f32 m2[4][4];
    f32 m3[4][4];
    f32 impact[2];
    f32 pos[2];
    f32 target[2];
    f32 sweep[2];
    f32 point[2];
    f32 scratch;
    f32 maxSpeed;
    f32 savedHeading;
    f32 savedAim;
    f32 correction;
    f32 base;
    f32 spin;
    f32 turn;
    f32 sx;
    f32 sz;
    f32 sa;
    f32 sb;
    u8 motion[0x12];
    s32 objectOut;
    s32 attempt;
    s32 found;
    s32 blocked;
    s32 i;
    s32 pending;
    s32 probeMotion;
    ContactHit *hit;
    QueryCallback callback;
    s32 *defaults;
    u8 *snapshot;
    ButtonState *buttons;
    PlayerRecord *record;

    if (input->value00 > 200.0f) {
        input->value00 = 200.0f;
    }
    if (input->value00 < -200.0f) {
        input->value00 = -200.0f;
    }

    if (unit->value4F4 != 0) {
        if (unit->value4F4 == D_801B4AA0 - 0x1E) {
            unit->value4F4 = 0;
        } else if (unit->value4F4 == D_801B4AA0 - 0xF) {
            found = 0;
            for (i = 0; i < 5 && !found; i++) {
                s32 *entry = (s32 *)(UNIT_S32(unit, 0x4F8) + i * 12);

                if (unitUpdateSpatialBox(unit, entry[0], entry[1], ((u16 *)entry)[4]) >= 0) {
                    found = 1;
                    if (!unitIsState2(unit)) {
                        effectSpawnKind19(0xFF, 0xFF, 0xFF, 0xC, unit->player);
                    }
                }
            }
            if (!found) {
                unit->value4F4 = 0;
            }
        }
    }

    if (unit->value464 != 0) {
        unit->value464--;
    }
    if (unit->value08 > 0) {
        unit->value08 -= 0x20;
        if (unit->value08 < 0) {
            unit->value08 = 0;
        }
    }
    if (unit->value0C < D_801B4AA8) {
        unit->value0C = 0;
        unit->value10 = 0;
    } else if (unit->value0C - 7 < D_801B4AA8) {
        unit->value08 = (D_801B4AA8 - unit->value0C) << 5;
    }
    if (unit->visible == 0) {
        return 0;
    }

    unit->reserved408[0] = 0;
    unit->reserved408[1] = 0;
    if (unit->value46C + ((u8 *)&D_80125EC0)[unit->value468] < D_801B4AA8) {
        unit->reserved408[0] = 1;
    }
    if (unit->value478 + ((u8 *)&D_80125EC0)[unit->value474] < D_801B4AA8) {
        unit->reserved408[1] = 1;
    }

    maxSpeed = (f32)(D_801257B0 * 0.15);
    if (0.9f < maxSpeed) {
        maxSpeed = 0.9f;
    }
    if (maxSpeed < 0.1f) {
        maxSpeed = 0.1f;
    }

    unit->value3F0 = 0;
    unit->value406 += unit->value404;
    unit->value407 += unit->value405;
    UNIT_F32(unit, 0x3A4) = UNIT_F32(unit, 0x3A8);
    UNIT_S32(unit, 0x39C) = UNIT_S32(unit, 0x3AC);
    UNIT_S32(unit, 0x3A0) = UNIT_S32(unit, 0x3B0);
    UNIT_S32(unit, 0x3A8) = 0;
    UNIT_S32(unit, 0x3AC) = 0;
    UNIT_S32(unit, 0x3B0) = 0;
    if (UNIT_F32(unit, 0x38C) < 5.0f && UNIT_F32(unit, 0x390) < 5.0f) {
        input->value04 = (f32)(input->value04 * 1.5);
    }

    savedHeading = unit->value3FC;
    savedAim = unit->value400;

    if (mode == 1) {
        unit->value3FC = savedHeading - input->value04 * unit->value3C0 * maxSpeed;
        while (360.0f < unit->value3FC) {
            unit->value3FC -= 360.0f;
        }
        while (unit->value3FC < 0.0f) {
            unit->value3FC += 360.0f;
        }
        if (unit->kind == 1) {
            unit->value400 = unit->value3FC;
        }
        if (input->value11 == 0) {
            f32 diff = unit->value3FC - unit->value400;
            f32 fraction;

            if (180.0f < diff) {
                diff -= 360.0f;
            }
            if (diff < -180.0f) {
                diff += 360.0f;
            }
            if (input->value00 < 0.0f) {
                fraction = diff * diff / 200.0f * -input->value00 / 80.0f;
            } else {
                fraction = diff * diff / 200.0f * input->value00 / 80.0f;
            }
            if (4.0f < fraction) {
                fraction = 4.0f;
            }
            if (diff < 0.0f) {
                unit->value400 -= fraction;
            } else {
                unit->value400 += fraction;
            }
        }
    } else {
        if (mode == 2) {
            input->value04 /= 2.0f;
        } else if (mode == 3) {
            input->value08 /= 2.0f;
        }
        turn = input->value04 * unit->value3C0 * maxSpeed;
        unit->value400 -= turn;
        unit->value3FC -= turn;
        if (unit->kind != 1) {
            unit->value3FC += input->value08 * unit->value3C0 * maxSpeed;
        }
    }

    unit->value404 = (s32)(-input->value00 / 2.0f + input->value04 / 800.0f);
    unit->value405 = (s32)(-input->value00 / 2.0f - input->value04 / 800.0f);
    UNIT_F32(unit, 0x39C) += unit->value3B8 * input->value00 * UNIT_F32(unit, 0x74);
    sx = UNIT_F32(unit, 0x38C) * UNIT_F32(unit, 0x74) + UNIT_F32(unit, 0x390) * UNIT_F32(unit, 0x7C);
    sz = UNIT_F32(unit, 0x38C) * UNIT_F32(unit, 0x7C) + UNIT_F32(unit, 0x390) * -UNIT_F32(unit, 0x74);
    UNIT_F32(unit, 0x3A0) += unit->value3B8 * input->value00 * UNIT_F32(unit, 0x7C);
    D_802D8150 = sx;
    D_802D8154 = sz;
    UNIT_F32(unit, 0x39C) -= UNIT_F32(unit, 0x38C) * unit->value3C4;
    UNIT_F32(unit, 0x3A0) -= UNIT_F32(unit, 0x390) * unit->value3C4;

    k = *(Kinematics *)&unit->value378;
    correction = unit->value400;
    k.heading = correction;
    unitIntegrateMotion(&k, maxSpeed);
    base = k.value20;
    if (512.0f < k.velX) {
        k.velX = 512.0f;
    }
    if (k.velX < -512.0f) {
        k.velX = -512.0f;
    }
    if (512.0f < k.velZ) {
        k.velZ = 512.0f;
    }
    if (k.velZ < -512.0f) {
        k.velZ = -512.0f;
    }

    attempt = 0;
    if (UNIT_F32(unit, 0x3C) != k.posX || UNIT_F32(unit, 0x44) != k.posZ || UNIT_F32(unit, 0x4C) != k.heading) {
        UNIT_S32(target, 0) = UNIT_S32(unit, 0x384);
        UNIT_S32(target, 4) = UNIT_S32(unit, 0x388);
        sweep[1] = k.velX;
        sweep[0] = k.velZ;
        snapshot = (u8 *)&D_803B8254 + unit->value4A4 * 40;
        for (i = 0; i < 0x12; i++) {
            motion[i] = snapshot[i];
        }
        for (;;) {
            blocked = 0;
            objectOut = 0;
            recordSetThree(motion, (s32)target[0], (s32)target[1], (u16)(u32)(k.heading * 182.04444444));
            if (spatialQueryBodyHit(unit->value4A4, (void *)motion, unit->value40A, (s32 *)impact, &objectOut) & 0xFF) {
                blocked = 1;
                if (attempt == 1) {
                    base = 0.0f;
                    unit->value400 = savedAim;
                    correction = base;
                    if (mode != attempt) {
                        unit->value3FC = savedHeading;
                    }
                    pos[1] = UNIT_F32(unit, 0x384);
                    pos[0] = UNIT_F32(unit, 0x388);
                }
                if (attempt == 0) {
                    target[0] += impact[1] * 5.0f;
                    target[1] += impact[0] * 5.0f;
                    attempt = 1;
                    sweep[1] = 0.0f;
                    sweep[0] = 0.0f;
                    k.posX = target[0];
                    k.posZ = target[1];
                    continue;
                }
            }
            if (!blocked) {
                if (sweep[1] == 0.0f && sweep[0] == 0.0f) {
                    break;
                }
                blocked = spatialQuerySweep((void *)motion, unit->value4A4, unit->value40A, sweep, &scratch, (s32)pos,
                                        (s32)impact, &objectOut) & 0xFF;
                if (!blocked) {
                    break;
                }
                UNIT_F32(unit, 0x38C) = (f32)(UNIT_F32(unit, 0x38C) * -0.3);
                UNIT_F32(unit, 0x390) = (f32)(UNIT_F32(unit, 0x390) * -0.3);
                UNIT_F32(unit, 0x38C) += impact[1] * 5.0f;
                UNIT_F32(unit, 0x390) += impact[0] * 5.0f;
                correction -= k.heading;
            }

            while (360.0f < k.heading) {
                k.heading -= 360.0f;
            }
            while (k.heading < 0.0f) {
                k.heading += 360.0f;
            }
            if ((u32)objectOut >= 4) {
                defaults = &D_80072498;
                reply[0] = defaults[0];
                reply[1] = defaults[1];
                reply[2] = defaults[2];
                reply[3] = defaults[3];
                probe.angle = unitHeadingFromMotionVector(unit, &k);
                probe.x = pos[1];
                probe.y = 0.0f;
                probe.z = pos[0];
                if (unit->kind == 1) {
                    probe.kind = 0xA;
                } else if (unit->kind == 0) {
                    probe.kind = 0x11;
                } else if (unit->kind == 2) {
                    probe.kind = 0x11;
                }
                probe.player = unit->player;
                probe.friendly = !unitIsState2(unit);
                callback = D_802C3804[((s32 *)objectOut)[2]].callback;
                if (callback != 0) {
                    callback((struct QueryResult *)objectOut, unit->effect, 0, &probe, reply);
                }
                if (unitIsState2(unit)) {
                    if (((s32 *)objectOut)[2] == 0x1B) {
                        unitHandleContactWithEffect(unit, (struct QueryResult *)objectOut, 8, pos);
                    }
                    if (((s32 *)objectOut)[2] == 0) {
                        unitHandleContactWithEffect(unit, (struct QueryResult *)objectOut, 8, pos);
                    }
                }
            }
            if (unit->value3B4 > 0.2) {
                if ((u32)objectOut < 4) {
                    if (unit->value464 == 0 && unit->value3B4 > 0.3 && unitIsState1(unit)) {
                        pending = soundPlayEffectSlot(0x11, 0);
                        if (unit->value3B4 < 0.5f) {
                            soundSetVolume(pending, (s16)(s32)((unit->value3B4 + unit->value3B4) * 28672.0f));
                        }
                        unit->value464 = 0x20;
                    }
                } else if (((s32 *)objectOut)[2] != 6) {
                    if (unit->value464 == 0 && unit->value3B4 > 0.3 && unitIsState1(unit)) {
                        s32 sound = 0x11;

                        if (((s32 *)objectOut)[2] == 0) {
                            sound = 0xF;
                        } else if (((s32 *)objectOut)[2] == 0x10) {
                            sound = 0x23;
                        }
                        pending = soundPlayEffectSlot(sound, 0);
                        if (unit->value3B4 < 0.5f) {
                            soundSetVolume(pending, (s16)(s32)((unit->value3B4 + unit->value3B4) * 28672.0f));
                        }
                        unit->value464 = 0x20;
                    }
                }
                if ((u32)objectOut < 4 || ((s32 *)objectOut)[2] == 5) {
                    rumbleStart(unit->player, 0x10, 2, 2);
                }
            }
            goto settle;
        }

        UNIT_F32(unit, 0x3C) = unit->position[0];
        UNIT_F32(unit, 0x44) = unit->position[2];
        UNIT_F32(unit, 0x4C) = unit->heading;
        *(Kinematics *)&unit->value378 = k;
        unit->value400 = k.heading;
        unit->position[0] = UNIT_F32(unit, 0x384);
        unit->position[2] = UNIT_F32(unit, 0x388);
        unit->heading = unit->value394;
        spatialSampleMotionAt(unit->value4A4, (s32)unit->position[0], (s32)unit->position[2], ANGLE_UNITS(unit->value400));
        correction -= k.heading;

settle:
        unit->value3FC = unit->value3FC - correction + base;
        if (unit->kind == 1) {
            unit->value3FC = unit->value400;
        }
        if (spatialBodyCollidesAny(unit->value4A4, (struct ContactResult *)hits, &hitCount) & 0xFF) {
            defaults = &D_80072498;
            contactReply[0] = defaults[0];
            contactReply[1] = defaults[1];
            contactReply[2] = defaults[2];
            contactReply[3] = defaults[3];
            for (i = 0, hit = hits; i < hitCount; i++, hit++) {
                if ((u32)hit->object < 4) {
                    continue;
                }
                contactProbe.angle = unitHeadingFromMotionVector(unit, &k);
                contactProbe.x = hit->x;
                contactProbe.z = hit->z;
                callback = D_802C3804[((s32 *)hit->object)[2]].callback;
                if (callback != 0) {
                    callback(hit->object, unit->effect, 0, &contactProbe, contactReply);
                }
                point[1] = contactProbe.x;
                point[0] = contactProbe.z;
                unitHandleContactWithEffect(unit, hit->object, 0, point);
                switch (contactReply[0]) {
                case 3:
                    if (!unitIsState2(unit)) {
                        unitAwardKillPoints(unit, contactReply[1], 1);
                    }
                    break;
                case 4: {
                    f32 a = UNIT_F32(unit, 0x38C);
                    f32 b = UNIT_F32(unit, 0x390);

                    if (a < 0.0f) {
                        a = -a;
                    }
                    if (0.1f < a) {
                        unit->value3D0 -= 1.2f;
                    } else {
                        if (b < 0.0f) {
                            b = -b;
                        }
                        if (0.1f < b) {
                            unit->value3D0 -= 1.2f;
                        }
                    }
                    break;
                }
                case 5:
                    unit->value3D0 -= 6.0f;
                    break;
                case 8:
                    unitTakeDamage(unit, contactReply[1], contactReply[2], 0);
                    unit->value3D0 -= (f32)contactReply[1] * 0.2f;
                    break;
                case 9:
                    *(s32 *)((u8 *)playerGetRecord(unit->player) + 0x10) = 2;
                    break;
                case 10:
                    if (unit->value4F4 == 0) {
                        unit->value4F4 = D_801B4AA0;
                        UNIT_S32(unit, 0x4F8) = contactReply[1];
                    }
                    break;
                }
            }
        }
        sa = UNIT_F32(unit, 0x38C);
        sb = UNIT_F32(unit, 0x390);
        if (sa < 0.0f) {
            sa = -sa;
        }
        if (sb < 0.0f) {
            sb = -sb;
        }
        if (sa < sb) {
            spin = sa * 0.75f + sb;
        } else {
            spin = sb * 0.75f + sa;
        }
        unit->value3B4 = spin;
        if (100.0 < unit->value3B4) {
            unit->value3B4 = 1.0f;
        } else {
            unit->value3B4 = (f32)(unit->value3B4 / 100.0);
        }
        if (unit->value3B4 - UNIT_F32(unit, 0x4C0) > 0.1) {
            unit->flags |= 0x200;
        } else {
            unit->flags &= 0xFDFF;
        }
        UNIT_F32(unit, 0x4C0) = unit->value3B4;
    }

    unitUpdateShake(unit);
    matrixIdentity(m1);
    matrixIdentity(m2);
    matrixRotateZByAngle((void *)m2, (void *)m1, ANGLE_UNITS(*(f32 *)&unit->value3C8[1] + UNIT_F32(unit, 0x3DC)));
    matrixRotateXByAngle(m1, m2, ANGLE_UNITS(*(f32 *)&unit->value3C8[0] + UNIT_F32(unit, 0x3D8)));
    matrixRotateYByAngle(m2, m1, ANGLE_UNITS(unit->value400));
    matrixIdentity(m3);
    unit->position[1] += UNIT_F32(unit, 0x3EC);
    vec3CopyToUnk30(m3, unit->position);
    unit->position[1] -= UNIT_F32(unit, 0x3EC);
    matrixMultiply4x4(m1, m3, (f32 (*)[4])&unit->matrix);

    matrixIdentity(m1);
    matrixIdentity(m2);
    matrixRotateZByAngle((void *)m2, (void *)m1, ANGLE_UNITS(*(f32 *)&unit->value3C8[1] + UNIT_F32(unit, 0x3DC)));
    matrixRotateXByAngle(m1, m2, ANGLE_UNITS(*(f32 *)&unit->value3C8[0] + UNIT_F32(unit, 0x3D8)));
    matrixRotateYByAngle(m2, m1, ANGLE_UNITS(unit->value3FC));
    matrixIdentity(m3);
    unit->position[1] += UNIT_F32(unit, 0x3EC);
    vec3CopyToUnk30(m3, unit->position);
    unit->position[1] -= UNIT_F32(unit, 0x3EC);
    matrixMultiply4x4(m1, m3, (f32 (*)[4])&unit->savedMatrix);

    UNIT_S32(unit, 0x39C) = 0;
    UNIT_S32(unit, 0x3A0) = 0;
    UNIT_S32(unit, 0x3A4) = 0;
    if (D_80134E68 != 0) {
        if (input->flagC != 0) {
            if (unit->value474 != 0) {
                unitFireWeapon(unit, &unit->value474, input->valueD, 0);
            } else {
                unitFireWeapon(unit, &unit->value468, input->valueD, 0);
            }
        }
    } else {
        if (input->flagC != 0) {
            unitFireWeapon(unit, &unit->value468, input->valueD, 0);
        }
        if ((unit->flags & 0x2000) && (D_801B4AA0 & 3) == 0) {
            unitFireWeapon(unit, &unit->value474, 1, 1);
        }
        if (input->flagE != 0 && !(unit->flags & 0x2000)) {
            if (input->valueF != 0) {
                buttons = controllerReadMirrored(unit->player);
                record = playerGetRecord(unit->player);
                if ((buttons->pressed & record->controlFlags[2]) != 0) {
                    switch (unit->value474) {
                    case 4:
                    case 5:
                    case 11:
                    case 12:
                        if (unit->ammo[unit->value474] >= 15) {
                            unit->flags |= 0x2000;
                        }
                        break;
                    case 13:
                        if (unit->ammo[unit->value474] >= 6) {
                            unit->flags |= 0x2000;
                        }
                        break;
                    }
                }
            }
            unitFireWeapon(unit, &unit->value474, input->valueF, 0);
        }
    }

    if (unit->primary != 0 && (D_80135834 == 0 || unitIsState1(unit))) {
        if (unit->value458 == -1) {
            unit->value458 = soundPlayEffectSlot(0x10, 1);
        }
        soundSetPitch(unit->value458, (unit->value3B4 + 0.8f) * D_80125F94[unit->kind]);
        soundSetVolume(unit->value458, 0x3800);
        if (unit->value3B4 > 0.5) {
            if (unit->value45C == -1) {
                unit->value45C = soundPlayEffectSlot(0x12, 1);
            }
            soundSetVolume(unit->value45C, (s16)(s32)((unit->value3B4 - 0.5f) * 2.0f * 28672.0f));
            soundSetPitch(unit->value45C, D_80125F94[unit->kind]);
        } else if (unit->value45C != -1) {
            soundStopSlot(unit->value45C);
            unit->value45C = -1;
        }
    }

    if (unit->value4FC != 0) {
        if (((s32 *)unit->value4FC)[1] != unit->shieldSerial) {
            unit->value4FC = 0;
        } else {
            probeMotion = unit->value4A4;
            callback = D_802C3804[((s32 *)unit->value4FC)[2]].callback;
            if (callback != 0) {
                callback((struct QueryResult *)unit->value4FC, unit->effect, 5, &probeMotion, 0);
            }
        }
    }
    return 0;
}
#else
INCLUDE_ASM("span_1000", unitUpdateDriveAuto);
#endif

#ifdef NON_MATCHING
typedef struct Record8009C8C8A {
    u8 reserved00[0x24];
    f32 value24;
    u8 reserved28[0x4];
    f32 value2C;
    u8 reserved30[0x4];
    f32 value34;
    u8 reserved38[0x3CC];
    s8 value404;
    s8 value405;
} Record8009C8C8A;

void unitHeadingDeltaWrapped(void *arg0, f32 arg1, f32 arg2, s32 arg3) {
    Record8009C8C8A *arg0Record = arg0;
    f32 temp_f0;
    f32 temp_f22;
    f32 temp_f2;
    f32 temp_f2_2;
    f32 temp_f2_3;
    f32 temp_f4;
    f32 var_f20;
    s32 var_a0;
    s32 var_a0_2;

    temp_f2 = arg0Record->value34;
    var_f20 = ((f32) (arg3 & 0xFFFF) * D_80072710) - temp_f2;
    if (var_f20 < -1.8e+02f) {
        var_f20 += 3.6e+02f;
    }
    if (1.8e+02f < var_f20) {
        var_f20 -= 3.6e+02f;
    }
    temp_f2_2 = temp_f2 * 182.04445f;
    if (2.1474836e+09f <= temp_f2_2) {
        var_a0 = (s32) (temp_f2_2 - 2.1474836e+09f) | 0x80000000;
    } else {
        var_a0 = (s32) temp_f2_2;
    }
    temp_f4 = arg0Record->value34 * 182.04445f;
    temp_f22 = angleSin(var_a0 & 0xFFFF);
    if (!(2.1474836e+09f <= temp_f4)) {
        var_a0_2 = (s32) temp_f4;
    } else {
        var_a0_2 = (s32) (temp_f4 - 2.1474836e+09f) | 0x80000000;
    }
    temp_f2_3 = ((temp_f22 * (arg1 - arg0Record->value24)) + (angleCos(var_a0_2 & 0xFFFF) * (arg2 - arg0Record->value2C))) * 13.0f;
    temp_f0 = var_f20 * 0.0055555557f;
    arg0Record->value404 = (s8) (s32) (temp_f2_3 + temp_f0);
    arg0Record->value405 = (s8) (s32) (temp_f2_3 - temp_f0);
}

s32 soundSetPitch(s32, f32);
s32 demoEventValueForKind(u16);

void unitUpdateDriveDemo(CombatUnit *arg0, void *arg1) {
    f32 sp18[16], sp58[16], sp98[16];
    struct {
        u8 spD8;
        u8 reservedD9[383];
        s32 sp258;
        u8 reserved25C[4];
        u32 sp260;
        s32 sp264;
        s32 sp268;
        s32 sp26C;
        f32 sp270;
        u8 reserved274[4];
        f32 sp278;
        s16 sp27C;
        u8 tail[32];
    } local;
    s32 *var_s0;
    f32 temp_f0;
    f32 temp_f0_2;
    f32 temp_f20;
    f32 temp_f22;
    f32 temp_f24;
    f32 temp_f26;
    f32 temp_f2;
    f32 temp_f2_10;
    f32 temp_f2_11;
    f32 temp_f2_2;
    f32 temp_f2_3;
    f32 temp_f2_4;
    f32 temp_f2_5;
    f32 temp_f2_6;
    f32 temp_f2_7;
    f32 temp_f2_8;
    f32 temp_f2_9;
    f32 temp_f4;
    f32 temp_f8;
    f32 var_f0;
    f32 var_f20;
    s16 var_v0;
    s32 *var_a1;
    s32 temp_a0;
    s32 temp_a0_2;
    s32 temp_v0;
    s32 temp_v1;
    s32 var_a0;
    s32 var_a0_2;
    s32 var_a2;
    s32 var_a2_2;
    s32 var_a2_3;
    s32 var_a2_4;
    s32 var_a2_5;
    s32 var_a2_6;
    s32 var_a3;
    s32 var_s2;
    u16 var_v0_2;
    u32 temp_a1;

    if (arg0->visible != 0) {
        arg0->reserved408[0] = 0;
        if ((arg0->value46C + *(u8 *)((u8 *)&D_80125EC0 + arg0->value468)) < D_801B4AA8) {
            arg0->reserved408[0] = 1;
        }
        arg0->reserved408[1] = 0;
        if ((arg0->value478 + ((u8 *)&D_80125EC0)[arg0->value474]) < D_801B4AA8) {
            arg0->reserved408[1] = 1;
        }
        temp_f2 = arg0->heading;
        var_f20 = ((f32) (*(u16 *)((u8 *)(arg1) + 8)) * D_8007273C) - temp_f2;
        temp_f24 = (*(f32 *)((u8 *)(arg1) + 0));
        temp_f26 = (*(f32 *)((u8 *)(arg1) + 4));
        if (var_f20 < D_auto_80072740) {
            var_f20 += D_auto_80072744;
        }
        if (D_auto_80072748 < var_f20) {
            var_f20 -= D_auto_8007274C;
        }
        temp_f2_2 = temp_f2 * D_auto_80072750;
        if (D_auto_80072754 <= temp_f2_2) {
            var_a0 = (s32) (temp_f2_2 - D_auto_80072754) | 0x80000000;
        } else {
            var_a0 = (s32) temp_f2_2;
        }
        temp_f4 = arg0->heading * D_auto_80072758;
        temp_f22 = angleSin(var_a0 & 0xFFFF);
        if (!(D_auto_8007275C <= temp_f4)) {
            var_a0_2 = (s32) temp_f4;
        } else {
            var_a0_2 = (s32) (temp_f4 - D_auto_8007275C) | 0x80000000;
        }
        temp_f2_3 = ((temp_f22 * (temp_f24 - arg0->position[0])) + (angleCos(var_a0_2 & 0xFFFF) * (temp_f26 - arg0->position[2]))) * D_auto_80072760;
        temp_f0 = var_f20 * D_auto_80072764;
        arg0->value404 = (u8) (s32) (temp_f2_3 + temp_f0);
        arg0->value405 = (u8) (s32) (temp_f2_3 - temp_f0);
        arg0->value406 += arg0->value404;
        arg0->value407 += arg0->value405;
        arg0->position[0] = (*(f32 *)((u8 *)(arg1) + 0));
        arg0->position[2] = (*(f32 *)((u8 *)(arg1) + 4));
        arg0->heading = (f32) (*(u16 *)((u8 *)(arg1) + 8)) * D_auto_80072768;
        temp_f2_4 = arg0->heading;
        temp_f8 = temp_f2_4 * D_auto_8007276C;
        arg0->value400 = temp_f2_4;
        arg0->value3FC = (f32) (*(u16 *)((u8 *)(arg1) + 0xA)) * D_auto_80072768;
        if (D_auto_80072770 <= temp_f8) {
            var_a3 = (s32) (temp_f8 - D_auto_80072770) | 0x80000000;
        } else {
            var_a3 = (s32) temp_f8;
        }
        spatialSampleMotionAt(arg0->value4A4, (s32) arg0->position[0], (s32) arg0->position[2], var_a3 & 0xFFFF);
        var_s0 = &local.spD8;
        if (spatialBodyCollidesAny(arg0->value4A4, var_s0, &local.sp258) & 0xFF) {
            local.sp260 = (*(u32 *)((u8 *)(&D_80072498) + 0));
            local.sp264 = (*(s32 *)((u8 *)(&D_80072498) + 4));
            local.sp268 = (*(s32 *)((u8 *)(&D_80072498) + 8));
            local.sp26C = (*(s32 *)((u8 *)(&D_80072498) + 0xC));
            var_s2 = 0;
            if (local.sp258 > 0) {
                temp_f20 = D_auto_80072774;
                do {
                    if ((u32) (*(u32 *)((u8 *)(var_s0) + 0)) >= 4U) {
                        if (arg0->matrix.matrix[2][0] < 0.0f) {
                            var_v0 = -angleFromRadiansLookup(arg0->matrix.matrix[2][2]);
                        } else {
                            var_v0 = angleFromRadiansLookup(arg0->matrix.matrix[2][2]);
                        }
                        local.sp27C = var_v0;
                        local.sp270 = (*(f32 *)((u8 *)(var_s0) + 4));
                        local.sp278 = (*(f32 *)((u8 *)(var_s0) + 0xC));
                        temp_v1 = (*(s32 *)((u8 *)((*(u32 *)((u8 *)(var_s0) + 0))) + 8));
                        if (D_802C3804[temp_v1].callback != NULL) {
                            D_802C3804[temp_v1].callback((QueryResult *) (*(u32 *)((u8 *)(var_s0) + 0)), arg0->effect, 0, &local.sp270, &local.sp260);
                        }
                        switch (local.sp260) {
                        case 4:
                            var_f0 = (*(f32 *)((u8 *)(arg0) + 0x38C));
                            if (var_f0 < 0.0f) {
                                var_f0 = -var_f0;
                            }
                            if (!(temp_f20 < var_f0)) {
                                temp_f0_2 = (*(f32 *)((u8 *)(arg0) + 0x390));
                                if (temp_f0_2 < 0.0f) {
                                    if (temp_f20 < -temp_f0_2) {
                                        goto block_43;
                                    }
                                } else if (temp_f20 < temp_f0_2) {
                                    goto block_43;
                                }
                            } else {
block_43:
                                arg0->value3D0 -= D_auto_80072778;
                            }
                            break;
                        case 5:
                            arg0->value3D0 = (f32) ((f64) arg0->value3D0 - D_80072780);
                            break;
                        case 3:
                            unitAwardKillPoints(arg0, local.sp264, 1);
                            if (arg0->ammo[6] != 0) {
                                arg0->value474 = 0xA;
                                arg0->ammo[0xA] = 1;
                            }
                            break;
                        }
                    } else if ((arg0->value464 == 0) && (D_auto_80072788 < (f64) arg0->value3B4) && (unitIsState1(arg0) != 0)) {
                        temp_f2_5 = arg0->value3B4;
                        temp_a0 = soundPlayEffectSlot(0x11, 0);
                        if (temp_f2_5 < D_auto_80072790) {
                            soundSetVolume(temp_a0, (s16) (s32) (2.0f * temp_f2_5 * D_auto_80072794));
                        }
                        arg0->value464 = 0x20;
                    }
                    var_s2 += 1;
                    var_s0 += 0x18;
                } while (var_s2 < local.sp258);
            }
        }
        unitUpdateShake(arg0);
        matrixIdentity((f32 (*)[4]) &sp18[0]);
        matrixIdentity((f32 (*)[4]) &sp58[0]);
        temp_f2_6 = (*(f32 *)&arg0->value3C8[1]) * D_auto_80072798;
        if (!(D_auto_8007279C <= temp_f2_6)) {
            var_a2 = (s32) temp_f2_6;
        } else {
            var_a2 = (s32) (temp_f2_6 - D_auto_8007279C) | 0x80000000;
        }
        matrixRotateZByAngle((EffectMatrix16 *) &sp58[0], (EffectMatrix16 *) &sp18[0], var_a2 & 0xFFFF);
        temp_f2_7 = (*(f32 *)&arg0->value3C8[0]) * D_auto_800727A0;
        if (!(D_auto_800727A4 <= temp_f2_7)) {
            var_a2_2 = (s32) temp_f2_7;
        } else {
            var_a2_2 = (s32) (temp_f2_7 - D_auto_800727A4) | 0x80000000;
        }
        matrixRotateXByAngle((f32 (*)[4]) &sp18[0], (f32 (*)[4]) &sp58[0], var_a2_2 & 0xFFFF);
        temp_f2_8 = arg0->value400 * D_auto_800727A8;
        if (!(D_auto_800727AC <= temp_f2_8)) {
            var_a2_3 = (s32) temp_f2_8;
        } else {
            var_a2_3 = (s32) (temp_f2_8 - D_auto_800727AC) | 0x80000000;
        }
        matrixRotateYByAngle((f32 (*)[4]) &sp58[0], (f32 (*)[4]) &sp18[0], var_a2_3 & 0xFFFF);
        matrixIdentity((f32 (*)[4]) &sp98[0]);
        vec3CopyToUnk30(&sp98[0], arg0->position);
        matrixMultiply4x4((f32 (*)[4]) &sp18[0], (f32 (*)[4]) &sp98[0], (f32 (*)[4]) &arg0->matrix);
        matrixIdentity((f32 (*)[4]) &sp18[0]);
        matrixIdentity((f32 (*)[4]) &sp58[0]);
        temp_f2_9 = (*(f32 *)&arg0->value3C8[1]) * D_auto_800727B0;
        if (!(D_auto_800727B4 <= temp_f2_9)) {
            var_a2_4 = (s32) temp_f2_9;
        } else {
            var_a2_4 = (s32) (temp_f2_9 - D_auto_800727B4) | 0x80000000;
        }
        matrixRotateZByAngle((EffectMatrix16 *) &sp58[0], (EffectMatrix16 *) &sp18[0], var_a2_4 & 0xFFFF);
        temp_f2_10 = (*(f32 *)&arg0->value3C8[0]) * D_auto_800727B8;
        if (!(D_auto_800727BC <= temp_f2_10)) {
            var_a2_5 = (s32) temp_f2_10;
        } else {
            var_a2_5 = (s32) (temp_f2_10 - D_auto_800727BC) | 0x80000000;
        }
        matrixRotateXByAngle((f32 (*)[4]) &sp18[0], (f32 (*)[4]) &sp58[0], var_a2_5 & 0xFFFF);
        temp_f2_11 = arg0->value3FC * D_auto_800727C0;
        if (!(D_auto_800727C4 <= temp_f2_11)) {
            var_a2_6 = (s32) temp_f2_11;
        } else {
            var_a2_6 = (s32) (temp_f2_11 - D_auto_800727C4) | 0x80000000;
        }
        matrixRotateYByAngle((f32 (*)[4]) &sp58[0], (f32 (*)[4]) &sp18[0], var_a2_6 & 0xFFFF);
        matrixIdentity((f32 (*)[4]) &sp98[0]);
        vec3CopyToUnk30(&sp98[0], arg0->position);
        matrixMultiply4x4((f32 (*)[4]) &sp18[0], (f32 (*)[4]) &sp98[0], (f32 (*)[4]) &arg0->savedMatrix);
        temp_v0 = demoEventValueForKind((*(u16 *)((u8 *)(arg0->effect) + 0x12)));
        if (temp_v0 & 0x80) {
            unitAwardKillPoints(arg0, temp_v0 & ~0x80, 0);
            if (arg0->ammo[6] != 0) {
                arg0->value474 = 0xA;
                arg0->ammo[0xA] = 1;
            }
        } else {
            temp_a1 = temp_v0 - 1;
            if (temp_a1 < 9U) {
                switch (temp_v0) {
                case 1:
                    var_a1 = &arg0->value468;
block_79:
                    unitFireWeapon(arg0, var_a1, 1, 1);
                    break;
                case 2:
                    var_a1 = &arg0->value474;
                    goto block_79;
                case 3:
                    var_v0_2 = arg0->flags | 1;
block_87:
                    arg0->flags = var_v0_2;
                    break;
                case 4:
                    var_v0_2 = arg0->flags | 2;
                    goto block_87;
                case 6:
                    unitSpawnDebrisByType(arg0);
                    unitHandleKilled(arg0, -1, 0);
                    break;
                case 5:
                    arg0->kind = 2;
                    arg0->value468 = 3;
                    arg0->ammo[3] = 0x64;
                    break;
                case 7:
                    arg0->kind = 1;
                    arg0->value468 = 2;
                    arg0->ammo[2] = 0x1F4;
                    break;
                case 8:
                    var_v0_2 = arg0->flags | 0x4000;
                    goto block_87;
                case 9:
                    var_v0_2 = arg0->flags & 0xBFFF;
                    goto block_87;
                }
            }
        }
        if (arg0->flags & 0x4000) {
            unitFireWeapon(arg0, &arg0->value468, 0, 0);
        }
        if ((*(u16 *)((u8 *)(arg0->effect) + 0x12)) == 0) {
            if (arg0->value458 == -1) {
                arg0->value458 = soundPlayEffectSlot(0x10, 1);
            }
            soundSetPitch(arg0->value458, arg0->value3B4 + D_auto_800727EC);
            soundSetVolume(arg0->value458, 0x3800);
            if (D_auto_800727F0 < (f64) arg0->value3B4) {
                if (arg0->value45C == -1) {
                    arg0->value45C = soundPlayEffectSlot(0x12, 1);
                }
                soundSetVolume(arg0->value45C, (s16) (s32) (2.0f * (arg0->value3B4 - D_auto_800727F8) * D_auto_800727FC));
                return;
            }
            temp_a0_2 = arg0->value45C;
            if (temp_a0_2 != -1) {
                soundStopSlot(temp_a0_2);
                arg0->value45C = -1;
            }
        }
    }
}
#else
INCLUDE_ASM("span_1000", unitHeadingDeltaWrapped);
INCLUDE_ASM("span_1000", unitUpdateDriveDemo);
#endif

typedef struct Record8009D4B4A {
    u8 reserved00[0x94];
    s32 value94;
    u8 reserved98[0x3B4];
    s32 value44C;
    s32 value450;
} Record8009D4B4A;

void playerRecordSyncValue450(void *arg0) {
    Record8009D4B4A *arg0Record = arg0;
    if (arg0Record->value450 != D_801B4AA0) {
        arg0Record->value94 = 0;
        arg0Record->value44C = 0;
        arg0Record->value450 = (s32) D_801B4AA0;
    }
}

#ifdef NON_MATCHING
Scene *sceneGet(u32);
s32 sceneQueueBillboardParts(Scene *, s16, s32 *, f32, f32, s32, s32, s32, s32, s32);
#include "game/scene_resources.h"

void unitQueueDrawParts(void *member) {
    struct {
        f32 sp28;
        f32 sp2C;
        f32 sp30;
        f32 sp34;
        f32 sp38;
        f32 sp3C;
        f32 sp40;
        f32 sp44;
        s32 sp48;
        s32 sp4C;
        s32 sp50;
        f32 sp54;
        f32 sp58;
        u8 reserved5C[140];
        s32 spE8;
        u8 reservedEC[8];
        void *spF4;
        u8 reservedF8[4];
        u32 spFC;
        u8 reserved100[4];
        s32 sp104;
        u8 reserved108[4];
        f32 *sp10C;
        u8 reserved110[4];
        s32 sp114;
        u8 reserved118[4];
        s32 sp11C;
        u8 tail[32];
    } local;
    f32 transform[17];
    f32 spA8[4][4];
    s32 *var_a2_2;
    s32 *var_s7;
    s32 var_s4;
    PlayerRecord *temp_s1;
    Scene *temp_v0;
    f32 (*temp_s0_2)[4];
    f32 (*var_s1)[4];
    f32 (*var_s1_2)[4];
    f32 *var_a2;
    f32 *var_a3;
    f32 *var_a3_2;
    f32 temp_f20;
    f32 temp_f20_2;
    f32 var_f0;
    f32 var_f2;
    s16 var_a1;
    s16 var_a1_2;
    s32 *var_s5;
    s32 temp_a0;
    s32 temp_a0_2;
    s32 temp_a0_3;
    s32 temp_a0_4;
    s32 temp_a0_5;
    s32 temp_s0_3;
    s32 temp_s0_4;
    s32 temp_s0_5;
    s32 temp_t1;
    s32 temp_t3;
    s32 temp_v1_2;
    s32 var_s0_2;
    s32 var_s0_5;
    s32 var_s6;
    s8 var_fp;
    s8 var_s0_3;
    s8 var_s0_4;
    u8 temp_a1;
    u8 temp_a1_2;
    u8 temp_a1_3;
    u8 temp_a1_4;
    u8 temp_a1_5;
    u8 temp_s0;
    u8 temp_t0;
    void *temp_v1;
    void *var_s0;

    var_s4 = 1;
    temp_s1 = playerGetRecord((u16) (*(u8 *)((u8 *)(member) + 4)));
    temp_a0 = temp_s1->id;
    local.sp104 = 0;
    var_s5 = NULL;
    local.spF4 = tableEntry72Get(temp_a0);
    var_s6 = 0;
    var_s7 = NULL;
    local.spFC = (u32) temp_s1->soundClass;
    if ((*(u32 *)((u8 *)(member) + 0x450)) != D_801B4AA0) {
        (*(s32 *)((u8 *)(member) + 0x94)) = 0;
        (*(s32 *)((u8 *)(member) + 0x44C)) = 0;
        (*(u32 *)((u8 *)(member) + 0x450)) = (u32) D_801B4AA0;
    }
    local.sp2C = (*(f32 *)((u8 *)(member) + 0x24)) - D_80072884;
    local.sp28 = (*(f32 *)((u8 *)(member) + 0x2C)) - D_80072884;
    local.sp34 = (*(f32 *)((u8 *)(member) + 0x24)) - D_80072884;
    local.sp30 = (*(f32 *)((u8 *)(member) + 0x2C)) + D_80072884;
    local.sp3C = (*(f32 *)((u8 *)(member) + 0x24)) + D_80072884;
    local.sp38 = (*(f32 *)((u8 *)(member) + 0x2C)) + D_80072884;
    local.sp44 = (*(f32 *)((u8 *)(member) + 0x24)) + D_80072884;
    local.sp40 = (*(f32 *)((u8 *)(member) + 0x2C)) - D_80072884;
    temp_v0 = sceneGet(D_801B4AA0);
    var_fp = sceneQuadVisibleMask(temp_v0, &local.sp28);
    (*(s8 *)((u8 *)(member) + 0x370)) = var_fp;
    if (((*(s32 *)((u8 *)(member) + 0xC)) != 0) && (((*(void **)((u8 *)(member) + 0x98)) == NULL) || ((*(s32 *)((u8 *)(member) + 0x10)) != 0))) {
        local.sp104 = 1;
    }
    temp_v1 = (*(void **)((u8 *)(member) + 0x98));
    if (temp_v1 != NULL) {
        var_s0 = temp_v1;
        temp_a0_2 = (*(s32 *)((u8 *)(member) + 0x18));
        switch (temp_a0_2) {
        case 1:
            var_f2 = D_auto_80072888;
            var_f0 = (*(f32 *)((u8 *)(member) + 0x24)) + 0.0f;
block_14:
            local.sp50 = (*(s32 *)&var_f0);
            local.sp54 = (*(f32 *)((u8 *)(member) + 0x28)) + var_f2;
            local.sp58 = (*(f32 *)((u8 *)(member) + 0x2C)) + 0.0f;
            break;
        case 0:
            var_f2 = D_auto_8007288C;
            var_f0 = (*(f32 *)((u8 *)(member) + 0x24)) + 0.0f;
            goto block_14;
        case 2:
            var_f0 = (*(f32 *)((u8 *)(member) + 0x24)) + 0.0f;
            var_f2 = D_auto_80072890;
            goto block_14;
        }
        if (var_s0 != NULL) {
            temp_f20 = D_auto_80072894;
            local.sp10C = &transform[0];
            local.sp114 = var_fp & ~(1 << (*(u8 *)((u8 *)(member) + 4))) & 0xFF;
            do {
                var_a3 = &transform[0];
                if (D_auto_80135776 != 0) {
                    var_a2 = &D_80072800;
                    do {
                        (*(f32 *)((u8 *)(var_a3) + 0)) = (*(f32 *)((u8 *)(var_a2) + 0));
                        (*(s32 *)((u8 *)(var_a3) + 4)) = (s32) (*(s32 *)((u8 *)(var_a2) + 4));
                        (*(s32 *)((u8 *)(var_a3) + 8)) = (s32) (*(s32 *)((u8 *)(var_a2) + 8));
                        (*(s32 *)((u8 *)(var_a3) + 0xC)) = (s32) (*(s32 *)((u8 *)(var_a2) + 0xC));
                        var_a2 += 4;
                        var_a3 += 4;
                    } while (var_a2 != &D_80072800 + 16);
                    *var_a3 = *var_a2;
                    targetSetRotationBasis(local.sp10C, local.sp50, local.sp54, (*(s32 *)&local.sp58), (u16) (((D_801B4AA0 % 30) * 0x888) & 0xFFFF));
                    sceneSpawnForMaskedPlayers(temp_v0, (s32) D_auto_802D5A60, local.sp10C, 0, 0, (u8) local.sp114);
                } else {
                    sceneQueueBillboardParts(temp_v0, D_auto_802D5AAC, &local.sp50, temp_f20, temp_f20, 0, 0, 0, 0, local.sp114);
                }
                local.sp58 = (f32) ((f64) local.sp58 + D_auto_80072898);
                var_s0 = (*(void **)((u8 *)(var_s0) + 0x2C));
            } while (var_s0 != NULL);
        }
    }
    if (local.sp104 != 0) {
        if ((*(s32 *)((u8 *)(member) + 8)) != 0) {
            local.sp48 = 0xFA000000;
            local.sp4C = (temp_s1->value1BC << 0x18) | (temp_s1->value1BD << 0x10) | (temp_s1->value1BE << 8) | (*(u8 *)((u8 *)(member) + 0xB));
            goto block_28;
        }
        temp_s0 = (*(u8 *)((u8 *)(member) + 4));
        if ((s32) temp_s0 < gameModeGet()) {
            local.sp48 = 0xFA000000;
            local.sp4C = (temp_s1->value1BC << 0x18) | (temp_s1->value1BD << 0x10) | (temp_s1->value1BE << 8) | 0x18;
            var_fp = 1 << (*(u8 *)((u8 *)(member) + 4));
block_28:
            var_s5 = &local.sp48;
            var_s6 = 1;
            var_s7 = &D_80125808;
            var_s4 = 4;
            goto block_29;
        }
    } else {
block_29:
        temp_v1_2 = (*(s32 *)((u8 *)(member) + 0x18));
        switch (temp_v1_2) {
        case 1:
            if (local.sp104 == 0) {
                sceneSpawnForMaskedPlayers(temp_v0, (s32) D_auto_802D5AD6, member + 0x54, 5, 0, (u8) (var_fp & 0xFF));
            }
            temp_a0_3 = (*(s32 *)((u8 *)(member) + 0x1C));
            if (((s32) (*(s32 *)((u8 *)(member) + 0x20)) / 2) < temp_a0_3) {
                temp_a1 = (*(u8 *)((u8 *)(local.spF4) + 0x3D));
                if ((temp_a1 != 0xFF) & (local.sp104 == 0)) {
                    sceneSpawnForMaskedPlayers(temp_v0, (s32) *(&D_auto_802D5B0A + temp_a1), member + 0x54, 2, 0, (u8) (var_fp & 0xFF));
                }
                var_s1 = member + 0x54;
                var_s0_2 = var_fp & 0xFF;
                sceneQueueModelPartsMasked(temp_v0, D_auto_802D5A64, var_s1, var_s4, (u8) (*(u8 *)((u8 *)(member) + 0x406)) >> 4, var_s0_2, var_s5, var_s6, var_s7);
                sceneQueueModelPartsMasked(temp_v0, D_auto_802D5A66, var_s1, var_s4, (u8) (*(u8 *)((u8 *)(member) + 0x407)) >> 4, var_s0_2, var_s5, var_s6, var_s7);
                sceneQueueModelPartsMasked(temp_v0, D_auto_802D5A62, var_s1, var_s4, local.spFC, var_s0_2, var_s5, var_s6, var_s7);
                temp_t1 = (*(s32 *)((u8 *)(member) + 0x46C));
                temp_t0 = *(&D_80125EC0 + (*(s32 *)((u8 *)(member) + 0x468)));
                var_a3_2 = &transform[0];
                if (D_801B4AA8 < (temp_t1 + temp_t0)) {
                    var_a2_2 = &D_auto_80072844;
                    do {
                        (*(f32 *)((u8 *)(var_a3_2) + 0)) = (*(f32 *)((u8 *)(var_a2_2) + 0));
                        (*(s32 *)((u8 *)(var_a3_2) + 4)) = (s32) (*(s32 *)((u8 *)(var_a2_2) + 4));
                        (*(s32 *)((u8 *)(var_a3_2) + 8)) = (s32) (*(s32 *)((u8 *)(var_a2_2) + 8));
                        (*(s32 *)((u8 *)(var_a3_2) + 0xC)) = (s32) (*(s32 *)((u8 *)(var_a2_2) + 0xC));
                        var_a2_2 += 4;
                        var_a3_2 += 4;
                    } while (var_a2_2 != (&D_auto_80072844 + 16));
                    temp_s0_2 = member + 0x54;
                    var_s1 = (f32 (*)[4]) &spA8[0];
                    local.spE8 = 0;
                    transform[14] = ((f32) ((temp_t1 + temp_t0) - D_801B4AA8) * D_auto_800728A0) / (f32) temp_t0;
                    matrixMultiply4x4((f32 (*)[4]) &transform[0], temp_s0_2, var_s1);
                    if ((*(u8 *)((u8 *)(member) + 0x470)) & 1) {
                        var_s0_2 = var_fp & 0xFF;
                        sceneQueueModelPartsMasked(temp_v0, D_auto_802D5A68, temp_s0_2, var_s4, local.spFC, var_s0_2, var_s5, var_s6, var_s7);
                        var_a1 = D_auto_802D5A6A;
                    } else {
                        var_s0_2 = var_fp & 0xFF;
                        sceneQueueModelPartsMasked(temp_v0, D_auto_802D5A6A, temp_s0_2, var_s4, local.spFC, var_s0_2, var_s5, var_s6, var_s7);
                        var_a1 = D_auto_802D5A68;
                    }
                } else {
                    sceneQueueModelPartsMasked(temp_v0, D_auto_802D5A68, var_s1, var_s4, local.spFC, var_s0_2, var_s5, var_s6, var_s7);
                    var_a1 = D_auto_802D5A6A;
                }
                goto block_69;
            }
            if (temp_a0_3 > 0) {
                temp_a1_2 = (*(u8 *)((u8 *)(local.spF4) + 0x3D));
                if ((temp_a1_2 != 0xFF) & (local.sp104 == 0)) {
                    sceneSpawnForMaskedPlayers(temp_v0, (s32) *(&D_auto_802D5B5A + temp_a1_2), member + 0x54, 2, 0, (u8) (var_fp & 0xFF));
                }
                var_s1 = member + 0x54;
                var_s0_2 = var_fp & 0xFF;
                sceneQueueModelPartsMasked(temp_v0, D_auto_802D5A64, var_s1, var_s4, (u8) (*(u8 *)((u8 *)(member) + 0x406)) >> 4, var_s0_2, var_s5, var_s6, var_s7);
                sceneQueueModelPartsMasked(temp_v0, D_auto_802D5A66, var_s1, var_s4, (u8) (*(u8 *)((u8 *)(member) + 0x407)) >> 4, var_s0_2, var_s5, var_s6, var_s7);
                sceneQueueModelPartsMasked(temp_v0, D_auto_802D5A72, var_s1, var_s4, local.spFC, var_s0_2, var_s5, var_s6, var_s7);
                sceneQueueModelPartsMasked(temp_v0, D_auto_802D5A74, var_s1, var_s4, local.spFC, var_s0_2, var_s5, var_s6, var_s7);
                var_a1 = D_auto_802D5A6C;
block_69:
                sceneQueueModelPartsMasked(temp_v0, var_a1, var_s1, var_s4, local.spFC, var_s0_2, var_s5, var_s6, var_s7);
                return;
            }
            return;
        case 2:
            if (local.sp104 == 0) {
                temp_t3 = var_fp & 0xFF;
                local.sp11C = temp_t3;
                sceneSpawnForMaskedPlayers(temp_v0, (s32) D_auto_802D5AD8, member + 0x54, 5, 0, (u8) temp_t3);
                transform[0] = (*(f32 *)((u8 *)(member) + 0x24)) + 0.0f;
                transform[1] = (*(f32 *)((u8 *)(member) + 0x28)) + D_auto_800728A4;
                transform[2] = (*(f32 *)((u8 *)(member) + 0x2C)) + 0.0f;
                if ((gameStateModeIs3To6() != 0) && ((*(u8 *)((u8 *)(member) + 4)) != 0) && ((*(u16 *)((u8 *)(member) + 0x14)) & 4)) {
                    temp_f20_2 = D_auto_800728A8;
                    sceneQueueBillboardParts(temp_v0, D_auto_802D5AF2, (s32 *) &transform[0], temp_f20_2, temp_f20_2, 0, 0, 0, 0, local.sp11C);
                    sceneQueueBillboardParts(temp_v0, D_auto_802D5AF4, (s32 *) &transform[0], (f32) (*(s32 *)((u8 *)(member) + 0x1C)) / (f32) (*(s32 *)((u8 *)(member) + 0x20)), temp_f20_2, 0, 0, 0, 0, local.sp11C);
                }
            }
            temp_a0_4 = (*(s32 *)((u8 *)(member) + 0x1C));
            if (((s32) (*(s32 *)((u8 *)(member) + 0x20)) / 2) < temp_a0_4) {
                temp_a1_3 = (*(u8 *)((u8 *)(local.spF4) + 0x3D));
                if ((temp_a1_3 != 0xFF) & (local.sp104 == 0)) {
                    sceneSpawnForMaskedPlayers(temp_v0, (s32) *(&D_auto_802D5B1E + temp_a1_3), member + 0x40C, 2, 0, (u8) (var_fp & 0xFF));
                }
                sceneQueueModelPartsMasked(temp_v0, D_auto_802D5A82, member + 0x40C, var_s4, local.spFC, var_fp & 0xFF, var_s5, var_s6, var_s7);
                var_s0_3 = var_fp;
                if (temp_s1->value0EC == (*(s32 *)((u8 *)(member) + 0x504))) {
                    if ((temp_s1->value0F0 != 0) && (temp_s1->soundMode == 0)) {
                        var_s0_3 = var_fp & ~(1 << temp_s1->type);
                    }
                }
                var_s1 = member + 0x54;
                var_s0_2 = var_s0_3 & 0xFF;
                sceneQueueModelPartsMasked(temp_v0, D_auto_802D5A7E, var_s1, var_s4, (u8) (*(u8 *)((u8 *)(member) + 0x406)) >> 4, var_s0_2, var_s5, var_s6, var_s7);
                sceneQueueModelPartsMasked(temp_v0, D_auto_802D5A80, var_s1, var_s4, (u8) (*(u8 *)((u8 *)(member) + 0x407)) >> 4, var_s0_2, var_s5, var_s6, var_s7);
                var_a1 = D_auto_802D5A84;
                goto block_69;
            }
            if (temp_a0_4 > 0) {
                sceneQueueModelPartsMasked(temp_v0, D_auto_802D5A8A, member + 0x40C, var_s4, local.spFC, var_fp & 0xFF, var_s5, var_s6, var_s7);
                var_s0_4 = var_fp;
                if (temp_s1->value0EC == (*(s32 *)((u8 *)(member) + 0x504))) {
                    if ((temp_s1->value0F0 != 0) && (temp_s1->soundMode == 0)) {
                        var_s0_4 = var_fp & ~(1 << temp_s1->type);
                    }
                }
                var_s1 = member + 0x54;
                var_s0_2 = var_s0_4 & 0xFF;
                sceneQueueModelPartsMasked(temp_v0, D_auto_802D5A86, var_s1, var_s4, (u8) (*(u8 *)((u8 *)(member) + 0x406)) >> 4, var_s0_2, var_s5, var_s6, var_s7);
                sceneQueueModelPartsMasked(temp_v0, D_auto_802D5A88, var_s1, var_s4, (u8) (*(u8 *)((u8 *)(member) + 0x407)) >> 4, var_s0_2, var_s5, var_s6, var_s7);
                var_a1 = D_auto_802D5A8C;
                goto block_69;
            }
            break;
        default:
            if (local.sp104 == 0) {
                sceneSpawnForMaskedPlayers(temp_v0, (s32) D_auto_802D5AD4, member + 0x54, 5, 0, (u8) (var_fp & 0xFF));
            }
            temp_a0_5 = (*(s32 *)((u8 *)(member) + 0x1C));
            if (((s32) (*(s32 *)((u8 *)(member) + 0x20)) / 2) < temp_a0_5) {
                temp_a1_4 = (*(u8 *)((u8 *)(local.spF4) + 0x3D));
                if ((temp_a1_4 != 0xFF) & (local.sp104 == 0)) {
                    temp_s0_3 = var_fp & 0xFF;
                    sceneSpawnForMaskedPlayers(temp_v0, (s32) *(&D_auto_802D5B32 + temp_a1_4), member + 0x40C, 2, 0, (u8) temp_s0_3);
                    sceneSpawnForMaskedPlayers(temp_v0, (s32) *(&D_auto_802D5AF6 + ((*(u8 *)((u8 *)(local.spF4) + 0x3D)) * 2)), member + 0x54, 2, 0, (u8) temp_s0_3);
                }
                var_s1_2 = member + 0x54;
                var_s0_5 = var_fp & 0xFF;
                sceneQueueModelPartsMasked(temp_v0, D_auto_802D5A46, var_s1_2, var_s4, (u8) (*(u8 *)((u8 *)(member) + 0x406)) >> 4, var_s0_5, var_s5, var_s6, var_s7);
                sceneQueueModelPartsMasked(temp_v0, D_auto_802D5A48, var_s1_2, var_s4, (u8) (*(u8 *)((u8 *)(member) + 0x407)) >> 4, var_s0_5, var_s5, var_s6, var_s7);
                sceneQueueModelPartsMasked(temp_v0, D_auto_802D5A4A, member + 0x40C, var_s4, local.spFC, var_s0_5, var_s5, var_s6, var_s7);
                var_a1_2 = D_auto_802D5A4C;
                goto block_80;
            }
            if (temp_a0_5 > 0) {
                temp_a1_5 = (*(u8 *)((u8 *)(local.spF4) + 0x3D));
                if ((temp_a1_5 != 0xFF) & (local.sp104 == 0)) {
                    temp_s0_4 = var_fp & 0xFF;
                    sceneSpawnForMaskedPlayers(temp_v0, (s32) *(&D_auto_802D5B82 + temp_a1_5), member + 0x40C, 2, 0, (u8) temp_s0_4);
                    sceneSpawnForMaskedPlayers(temp_v0, (s32) *(&D_auto_802D5B46 + ((*(u8 *)((u8 *)(local.spF4) + 0x3D)) * 2)), member + 0x54, 2, 0, (u8) temp_s0_4);
                }
                var_s1_2 = member + 0x54;
                var_s0_5 = var_fp & 0xFF;
                sceneQueueModelPartsMasked(temp_v0, D_auto_802D5A46, var_s1_2, var_s4, (u8) (*(u8 *)((u8 *)(member) + 0x406)) >> 4, var_s0_5, var_s5, var_s6, var_s7);
                sceneQueueModelPartsMasked(temp_v0, D_auto_802D5A48, var_s1_2, var_s4, (u8) (*(u8 *)((u8 *)(member) + 0x407)) >> 4, var_s0_5, var_s5, var_s6, var_s7);
                sceneQueueModelPartsMasked(temp_v0, D_auto_802D5A56, member + 0x40C, var_s4, local.spFC, var_s0_5, var_s5, var_s6, var_s7);
                var_a1_2 = D_auto_802D5A58;
block_80:
                sceneQueueModelPartsMasked(temp_v0, var_a1_2, var_s1_2, var_s4, local.spFC, var_s0_5, var_s5, var_s6, var_s7);
            }
            if (value80137900Get() != 0) {
                temp_s0_5 = var_fp & 0xFF;
                sceneSpawnForMaskedPlayers(temp_v0, (s32) D_auto_802D5B9A, member + 0x40C, 1, 0, (u8) temp_s0_5);
                sceneSpawnForMaskedPlayers(temp_v0, (s32) D_auto_802D5B98, member + 0x54, 1, 0, (u8) temp_s0_5);
            }
            break;
        }
    }
}
#else
INCLUDE_ASM("span_1000", unitQueueDrawParts);
#endif
