#include "game/unit_actions.h"
#include "game/object_calls.h"
#include "include_asm.h"

#include "shared/bt_span_1000_code_800a27d0.h"
#include <ultra64.h>
#include "shared/bt_callback_state.h"
#include "game/sys_80076000.h"
#include "shared/bt_player.h"
u8 callbackWordFlagGet(PlayerRecord *arg0) {
    return arg0->paused;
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
#include "shared/bt_span_1000_code_800a27d0.h"
void callbackControlSetFF(s32 arg0) {
    ((PlayerRecord *)arg0)->selectedUnit = 0xFF;
}

#include "shared/bt_navigation_mesh.h"
#include "shared/bt_unit.h"
#include "shared/bt_externs.h"
static inline CombatUnit *makeUnitActive(PlayerRecord *squad, CombatUnit *unit, s16 *slot) {
    unit->primary = 1;
    unit->flags &= 0x7FFF;
    squad->selectedUnit = *slot;
    if (squad->isAi == 0 && D_80135834 != 0) {
        unitSetModeFromVisibility(unit, 0);
    }
    return unit;
}


#include "game/mapped_calls.h"
#include "game/mapped_data.h"
#include "shared/bt_navigation_mesh.h"
#include "shared/bt_span_1000_code_8008011c.h"

/**
 * Pick the unit a player drives next: first a free unit of the squad, then any unit that is not held back.
 * @param squad the player record
 * @param mode 2 for the unit marked to be taken, 0 to leave marked units while spares are left
 * @return the unit, or NULL
 */
void *squadSetModesFromVisibility(PlayerRecord *squad, u8 mode) {
    CombatUnit *unit;
    s32 i;

    if (mode != 2) {
        for (i = 0; i < 5; i++) {
            unit = unitGetRecord(squad->unitIds[i]);
            if (unit->visible && !(*(u32 *)&unit->flags & 0x09000000)) {
                return makeUnitActive(squad, unit, &squad->unitIds[i]);
            }
        }
    }
    for (i = 0; i < 5; i++) {
        unit = unitGetRecord(squad->unitIds[i]);
        if (!unit->visible || (unit->flags & 0x100)) {
            continue;
        }
        if (mode == 0 && (unit->flags & 0x800) && ((s16)squad->reserves || squad->endlessReserves)) {
            continue;
        }
        if (mode == 2 && !(unit->flags & 0x800)) {
            continue;
        }
        return makeUnitActive(squad, unit, &squad->unitIds[i]);
    }
    return NULL;
}

#include "shared/bt_navigation_mesh.h"
#include "shared/bt_span_1000_code_80091a60.h"
#include "shared/bt_unit.h"
#include "shared/bt_unit.h"
#include "shared/bt_records.h"
#include "shared/bt_externs.h"
CombatUnit *squadFindActiveUnit(PlayerRecord *squad) {
    CombatUnit *unit;
    s32 i;

    for (i = 0; i < 5; i++) {
        unit = unitGetRecord(squad->unitIds[i]);
        if (unit->visible & unitQueryNearbyByKind(unit)) {
            return makeUnitActive(squad, unit, &squad->unitIds[i]);
        }
    }
    for (i = 0; i < 5; i++) {
        unit = unitGetRecord(squad->unitIds[i]);
        if (unit->visible != 0 && entityFindReachablePoint(unit) > 0) {
            return makeUnitActive(squad, unit, &squad->unitIds[i]);
        }
    }
    return 0;
}

#include "game/mapped_calls.h"

s32 unitRouteSelectNextA(s16 *arg0) {
    s16 *p;
    s16 *slot;
    s32 i;
    s32 cur;
    CombatUnit *next;
    CombatUnit *prev;

    cur = -1;
    for (i = 0; i < 5; i++) {
        if (arg0[i] == ((PlayerRecord *)arg0)->selectedUnit) {
            cur = i;
        }
    }
    if (cur != -1) {
        for (i = 1; i < 5; i++) {
            slot = (s16 *)(((cur + i) % 5) * 2 + (s32)arg0);
            next = unitGetRecord(*slot);
            if (next->visible != 0 && (*(u32 *)&next->flags & 0x09000000) == 0x08000000) {
                prev = unitGetRecord(((PlayerRecord *)arg0)->selectedUnit);
                prev->primary = 0;
                prev->flags = (u16)(prev->flags | 8);
                unitStopSounds(prev);
                next->primary = 1;
                ((CombatUnit *)next)->flags = ((CombatUnit *)next)->flags & 0x7FFF;
                ((PlayerRecord *)arg0)->selectedUnit = (s16)(u16)*slot;
                if (((PlayerRecord *)arg0)->isAi == 0) {
                    if (D_80135834 != 0) {
                        unitSetModeFromVisibility(prev, 1);
                        unitSetModeFromVisibility(next, 0);
                    }
                    if ((((PlayerRecord *)arg0)->locked == 0) && !(((CombatUnit *)next)->flags & 4)) {
                        next->turretHeading = (f32)next->hullHeading;
                    }
                    cameraAttachEffect(arg0, next->effect);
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

/**
 * Give a player the bunker an object marks, when the player takes part and has none yet.
 * @param owner the number of the player
 * @param point the place of the bunker
 * @param scene the scene
 * @param object the object
 */
static inline void playerAddStation(s32 owner, f32 *point, Scene *scene, SceneObject *object) {
    PlayerRecord *player;
    PlayerStation *station;

    if (owner < playerGetCount()) {
        player = playerGetRecord(owner);
        if (player->pointCount != 1) {
            player->points[player->pointCount].x = object->x;
            player->points[player->pointCount].z = object->z;
            station = (PlayerStation *)effectSpawnKind14Station(owner, point, scene, object);
            if (player->pointCount == 0) {
                player->pointId = (s32)station;
            }
            player->pointCount++;
        }
    }
}

/**
 * Make a bunker for each player from the marked objects of the scene.
 */
void effectSpawnStationsForPlayers(void) {
    Scene *scene = sceneGet();
    SceneBound *bound;
    SceneObject *object;
    PlayerRecord *player;
    PlayerStation *station;
    s32 i, j;
    s32 owner;

    for (i = 0; i < scene->boundCount; i++) {
        bound = &scene->bounds[i];
        for (j = 0; j < bound->count; j++) {
            object = &scene->objects[bound->object + j];
            if (object->flags == 0) {
                continue;
            }
            switch (object->kind) {
            case 11:
                playerAddStation(D_801260A4[0], &object->z, scene, object);
                break;
            case 12:
                playerAddStation(D_auto_801260A5, &object->z, scene, object);
                break;
            case 13:
                playerAddStation(D_auto_801260A6, &object->z, scene, object);
                break;
            case 14:
                playerAddStation(D_auto_801260A7, &object->z, scene, object);
                break;
            }
        }
    }
}
