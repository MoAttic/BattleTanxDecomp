#include "game/unit_actions.h"
#include "game/object_calls.h"
#include "include_asm.h"

#include "shared/bt_span_1000_code_800a27d0.h"
#include <ultra64.h>
#include "shared/bt_callback_state.h"
#include "game/sys_80076000.h"
#include "shared/bt_player.h"
u8 callbackWordFlagGet(CallbackWord *arg0) {
    return arg0->flag;
}

void playerCameraSetUnitOffset(PlayerRecord *player, s32 unused, CombatUnit *unit)
{
    Vec3f **table;
    if (player->soundMode == 1) {
        table = D_80126140[gameModeGet() >= 3];
    } else {
        table = D_80126128[gameModeGet() >= 3];
    }
    cameraSetEyeOffset(&player->camera, table[unit->kind]);
    cameraSetAnchorMode(&player->camera, 2);
}

#include "shared/bt_span_1000_code_800a27d0.h"
#include "shared/bt_callback_control.h"
void callbackControlSetFF(s32 arg0) {
    ((CallbackControl *)arg0)->value = 0xFF;
}

#ifdef NON_MATCHING
#include "game/mapped_calls.h"
#include "game/mapped_data.h"
#include "span_1000/code_800e9538.h"
#include "shared/bt_navigation_mesh.h"
#include "shared/bt_span_1000_code_8008011c.h"
void *squadSetModesFromVisibility(s16 *arg0, s32 arg1) {
    s16 *var_s1;
    s32 temp_s2;
    s32 var_s2;
    u16 temp_v1;
    void *temp_s4;
    void *var_s0;

    if ((arg1 & 0xFF) != 2) {
        var_s2 = 0;
        var_s1 = arg0;
loop_2:
        var_s0 = unitGetRecord(*var_s1);
        if ((*(u8 *)((u8 *)(var_s0) + 1)) == 0) {
            var_s2 += 1;
            goto block_9;
        }
        if ((*(s32 *)((u8 *)(var_s0) + 0x14)) & 0x09000000) {
            var_s2 += 1;
block_9:
            var_s1 += 2;
            if (var_s2 >= 5) {
                goto block_10;
            }
            goto loop_2;
        }
        (*(s8 *)((u8 *)(var_s0) + 3)) = 1;
        (*(s32 *)((u8 *)(var_s0) + 0x14)) = (s16) ((u16) (*(s32 *)((u8 *)(var_s0) + 0x14)) & 0x7FFF);
        goto block_30;
    }
block_10:
    temp_s2 = arg1 & 0xFF;
    var_s1 = arg0;
    temp_s4 = var_s1 + 0xA;
loop_11:
    var_s0 = unitGetRecord(*var_s1);
    if ((*(u8 *)((u8 *)(var_s0) + 1)) == 0) {
        var_s1 += 2;
        goto block_34;
    }
    temp_v1 = (*(u16 *)((u8 *)(var_s0) + 0x14));
    if (temp_v1 & 0x100) {
        var_s1 += 2;
        goto block_34;
    }
    if ((temp_s2 == 0) && (temp_v1 & 0x800)) {
        if ((*(s16 *)((u8 *)(arg0) + 0x3A)) != 0) {
            var_s1 += 2;
            goto block_34;
        }
        if ((*(u8 *)((u8 *)(arg0) + 0x308)) != 0) {
            var_s1 += 2;
            goto block_34;
        }
        goto block_25;
    }
block_25:
    if (temp_s2 == 2) {
        if (!((*(u16 *)((u8 *)(var_s0) + 0x14)) & 0x800)) {
            var_s1 += 2;
block_34:
            if ((s32) var_s1 >= (s32) temp_s4) {
                return 0;
            }
            goto loop_11;
        }
        goto block_29;
    }
block_29:
    (*(s8 *)((u8 *)(var_s0) + 3)) = 1;
    (*(u16 *)((u8 *)(var_s0) + 0x14)) = (u16) ((*(u16 *)((u8 *)(var_s0) + 0x14)) & 0x7FFF);
block_30:
    (*(u16 *)((u8 *)(arg0) + 0x20)) = (u16) *var_s1;
    if (((*(u8 *)((u8 *)(arg0) + 0x1A6)) == 0) && (D_80135834 != 0)) {
        unitSetModeFromVisibility(var_s0, 0);
    }
    return var_s0;
}
#else
INCLUDE_ASM("span_1000", squadSetModesFromVisibility);
#endif

#include "shared/bt_navigation_mesh.h"
#include "span_1000/code_80097038.h"
#include "shared/bt_unit.h"
#include "shared/bt_records.h"
#include "shared/bt_externs.h"
static inline CombatUnit *makeUnitActive(Unknown800A4500 *squad, CombatUnit *unit, s16 *slot) {
    unit->primary = 1;
    unit->flags &= 0x7FFF;
    squad->value20 = *slot;
    if (squad->value1A6 == 0 && D_80135834 != 0) {
        unitSetModeFromVisibility(unit, 0);
    }
    return unit;
}

CombatUnit *squadFindActiveUnit(Unknown800A4500 *squad) {
    CombatUnit *unit;
    s32 i;

    for (i = 0; i < 5; i++) {
        unit = unitGetRecord(squad->value00[i]);
        if (unit->visible & unitQueryNearbyByKind(unit)) {
            return makeUnitActive(squad, unit, &squad->value00[i]);
        }
    }
    for (i = 0; i < 5; i++) {
        unit = unitGetRecord(squad->value00[i]);
        if (unit->visible != 0 && entityFindReachablePoint(unit) > 0) {
            return makeUnitActive(squad, unit, &squad->value00[i]);
        }
    }
    return 0;
}

#include "game/mapped_calls.h"

typedef struct Record800A4610A {
    u8 reserved00[0x20];
    s16 value20;
    u8 reserved22[0x184];
    u8 value1A6;
    u8 reserved1A7[0x5D];
    u8 value204;
} Record800A4610A;

typedef struct Record800A4610B {
    u8 reserved00[0x1];
    u8 value01;
    u8 reserved02[0x1];
    s8 value03;
    u8 reserved04[0x10];
    s32 value14;
    u8 reserved18[0x3E4];
    f32 value3FC;
    f32 value400;
    u8 reserved404[0x100];
    s32 value504;
} Record800A4610B;

typedef struct Record800A4610C {
    u8 reserved00[0x3];
    s8 value03;
    u8 reserved04[0x10];
    u16 value14;
} Record800A4610C;

s32 unitRouteSelectNextA(s16 *arg0) {
    s16 *p;
    s16 *slot;
    s32 i;
    s32 cur;
    Record800A4610B *next;
    Record800A4610C *prev;

    cur = -1;
    for (i = 0; i < 5; i++) {
        if (arg0[i] == ((Record800A4610A *)arg0)->value20) {
            cur = i;
        }
    }
    if (cur != -1) {
        for (i = 1; i < 5; i++) {
            slot = (s16 *)(((cur + i) % 5) * 2 + (s32)arg0);
            next = unitGetRecord(*slot);
            if (next->value01 != 0 && (next->value14 & 0x09000000) == 0x08000000) {
                prev = unitGetRecord(((Record800A4610A *)arg0)->value20);
                prev->value03 = 0;
                prev->value14 = (u16)(prev->value14 | 8);
                unitStopSounds(prev);
                next->value03 = 1;
                ((Record800A4610C *)next)->value14 = ((Record800A4610C *)next)->value14 & 0x7FFF;
                ((Record800A4610A *)arg0)->value20 = (s16)(u16)*slot;
                if (((Record800A4610A *)arg0)->value1A6 == 0) {
                    if (D_80135834 != 0) {
                        unitSetModeFromVisibility(prev, 1);
                        unitSetModeFromVisibility(next, 0);
                    }
                    if ((((Record800A4610A *)arg0)->value204 == 0) && !(((Record800A4610C *)next)->value14 & 4)) {
                        next->value3FC = (f32)next->value400;
                    }
                    cameraAttachEffect(arg0, next->value504);
                }
                return 0;
            }
        }
    }
    return -1;
}
#ifdef NON_MATCHING

s32 unitRouteSelectNextB(s16 *arg0) {
    s16 *temp_s3;
    s16 *temp_s3_2;
    s16 *var_v1;
    s32 var_s1;
    s32 var_s1_2;
    s32 var_s1_3;
    s32 var_s4;
    s32 var_v0;
    s32 var_v0_2;
    void *temp_v0;
    void *temp_v0_2;
    void *var_a0;
    void *var_s0;

    var_s4 = -1;
    var_s1 = 0;
    var_v1 = arg0;
    do {
        if (*var_v1 == (*(s16 *)((u8 *)(arg0) + 0x20))) {
            var_s4 = var_s1;
        }
        var_s1 += 1;
        var_v1 += 2;
    } while (var_s1 < 5);
    var_s1_2 = 1;
    if (var_s4 != -1) {
loop_6:
        temp_s3 = (((var_s4 + var_s1_2) % 5) * 2) + arg0;
        var_s0 = unitGetRecord(*temp_s3);
        var_s1_2 += 1;
        if ((*(u8 *)((u8 *)(var_s0) + 1)) != 0) {
            var_v0 = var_s1_2 < 5;
            if (((*(s32 *)((u8 *)(var_s0) + 0x14)) & 0x01080000) == 0x80000) {
                temp_v0 = unitGetRecord((*(s16 *)((u8 *)(arg0) + 0x20)));
                (*(s8 *)((u8 *)(temp_v0) + 3)) = 0;
                unitStopSounds(temp_v0);
                (*(s8 *)((u8 *)(var_s0) + 3)) = 1;
                (*(s32 *)((u8 *)(var_s0) + 0x14)) = (s16) ((u16) (*(s32 *)((u8 *)(var_s0) + 0x14)) & 0x7FF7);
                (*(s16 *)((u8 *)(arg0) + 0x20)) = (s16) (u16) *temp_s3;
                if ((*(u8 *)((u8 *)(arg0) + 0x1A6)) == 0) {
                    if (D_80135834 != 0) {
                        var_a0 = temp_v0;
                        goto block_18;
                    }
                    goto block_19;
                }
                goto block_23;
            }
            goto block_12;
        }
        var_v0 = var_s1_2 < 5;
block_12:
        if (var_v0 == 0) {
            var_s1_3 = 1;
loop_14:
            temp_s3_2 = (((var_s4 + var_s1_3) % 5) * 2) + arg0;
            var_s0 = unitGetRecord(*temp_s3_2);
            var_s1_3 += 1;
            if ((*(u8 *)((u8 *)(var_s0) + 1)) != 0) {
                var_v0_2 = var_s1_3 < 5;
                if (!((*(u16 *)((u8 *)(var_s0) + 0x14)) & 0x100)) {
                    temp_v0_2 = unitGetRecord((*(s16 *)((u8 *)(arg0) + 0x20)));
                    (*(s8 *)((u8 *)(temp_v0_2) + 3)) = 0;
                    unitStopSounds(temp_v0_2);
                    (*(s8 *)((u8 *)(var_s0) + 3)) = 1;
                    (*(u16 *)((u8 *)(var_s0) + 0x14)) = (u16) ((*(u16 *)((u8 *)(var_s0) + 0x14)) & 0x7FF7);
                    (*(s16 *)((u8 *)(arg0) + 0x20)) = (s16) (u16) *temp_s3_2;
                    if ((*(u8 *)((u8 *)(arg0) + 0x1A6)) == 0) {
                        var_a0 = temp_v0_2;
                        if (D_80135834 != 0) {
block_18:
                            unitSetModeFromVisibility(var_a0, 1);
                            unitSetModeFromVisibility(var_s0, 0);
block_19:
                            if (((*(u8 *)((u8 *)(arg0) + 0x204)) == 0) && !((*(u16 *)((u8 *)(var_s0) + 0x14)) & 4)) {
                                (*(f32 *)((u8 *)(var_s0) + 0x3FC)) = (f32) (*(f32 *)((u8 *)(var_s0) + 0x400));
                            }
                        }
                        cameraAttachEffect(arg0, (*(s32 *)((u8 *)(var_s0) + 0x504)));
                    }
block_23:
                    return 0;
                }
                goto block_25;
            }
            var_v0_2 = var_s1_3 < 5;
block_25:
            if (var_v0_2 == 0) {
                return -1;
            }
            goto loop_14;
        }
        goto loop_6;
    }
    return -1;
}
#else
INCLUDE_ASM("span_1000", unitRouteSelectNextB);
#endif

s32 unitResolveTargetRoute(void *arg0) {
    s16 temp_a0;
    s32 var_v0;

    temp_a0 = (*(s16 *)((u8 *)(arg0) + 0x20));
    var_v0 = -1;
    if (temp_a0 != 0xFF) {
        if ((*(s32 *)((u8 *)(unitGetRecord(temp_a0)) + 0x18)) != 2) {
            return unitRouteSelectNextA(arg0);
        }
        var_v0 = unitRouteSelectNextB(arg0);

        return var_v0;
    }
    return var_v0;
}
#include "shared/bt_span_1000_code_800a27d0.h"
#include "shared/bt_span_1000_code_8007a470.h"
#include "span_1000/code_8007eba0.h"
#include "span_1000/code_800a27d0.h"
/* playerAddPoint -- appends the point arg1 to the player's one-entry point list and keeps the
 * first point's id from effectSpawnKind14Station. */



void playerAddPoint(s32 arg0, f32 *arg1, s32 arg2, s32 arg3) {
    PlayerRecord *player;
    s32 id;

    if (arg0 < playerGetCount()) {
        player = playerGetRecord(arg0 & 0xFFFF);
        if (player->pointCount != 1) {
            player->points[player->pointCount].x = arg1[1];
            player->points[player->pointCount].z = arg1[0];
            id = effectSpawnKind14Station(arg0 & 0xFF, arg1, arg2, arg3);
            if (player->pointCount == 0) {
                player->pointId = id;
            }
            player->pointCount = player->pointCount + 1;
        }
    }
}

#ifdef NON_MATCHING
void effectSpawnStationsForPlayers(void) {
    s32 sp24;
    PlayerRecord *temp_v0_2;
    s32 temp_v0_4;
    s32 var_s5;
    s32 var_s7;
    u32 temp_v1;
    u8 temp_v0_3;
    u8 var_s1;
    void *temp_s2;
    void *temp_s6;
    void *temp_v0;

    temp_v0 = sceneGet();
    var_s7 = 0;
    if ((*(s32 *)((u8 *)(temp_v0) + 0x634)) > 0) {
        sp24 = 0;
        do {
            temp_s6 = (*(s32 *)((u8 *)(temp_v0) + 0x564)) + sp24;
            var_s5 = 0;
            if ((s32) (*(u8 *)((u8 *)(temp_s6) + 0)) > 0) {
                do {
                    temp_s2 = (*(s32 *)((u8 *)(temp_v0) + 0x568)) + (((*(u16 *)((u8 *)(temp_s6) + 2)) + var_s5) * 0x58);
                    if ((*(u8 *)((u8 *)(temp_s2) + 0)) != 0) {
                        temp_v1 = (*(u32 *)((u8 *)(temp_s2) + 4));
                        switch (temp_v1) {
                        case 11:
                            var_s1 = *D_801260A4;
block_15:
                            if ((s32) var_s1 < playerGetCount()) {
                                temp_v0_2 = playerGetRecord((u16) var_s1);
                                temp_v0_3 = temp_v0_2->pointCount;
                                if (temp_v0_3 != 1) {
                                    temp_v0_2->points[temp_v0_3].x = (*(f32 *)((u8 *)(temp_s2) + 0x4C));
                                    temp_v0_2->points[temp_v0_2->pointCount].z = (*(f32 *)((u8 *)(temp_s2) + 0x48));
                                    temp_v0_4 = effectSpawnKind14Station((s32) var_s1, temp_s2 + 0x48, temp_v0, temp_s2);
                                    if (temp_v0_2->pointCount == 0) {
                                        temp_v0_2->pointId = temp_v0_4;
                                    }
                                    temp_v0_2->pointCount += 1;
                                }
                            }
                            break;
                        case 12:
                            var_s1 = D_auto_801260A5;
                            goto block_15;
                        case 13:
                            var_s1 = D_auto_801260A6;
                            goto block_15;
                        case 14:
                            var_s1 = D_auto_801260A7;
                            goto block_15;
                        }
                    }
                    var_s5 += 1;
                } while (var_s5 < (s32) (*(u8 *)((u8 *)(temp_s6) + 0)));
            }
            var_s7 += 1;
            sp24 += 0x18;
        } while (var_s7 < (*(s32 *)((u8 *)(temp_v0) + 0x634)));
    }
}
#else
INCLUDE_ASM("span_1000", effectSpawnStationsForPlayers);
#endif
