#include "game/unit_actions.h"
#include "ultra64.h"
#include "game/sys_80076000.h"
#include "game/mapped_calls.h"
#include "game/mapped_data.h"
#include "include_asm.h"
#include "shared/bt_unit.h"
#include <ultra64.h>
#include "game/vehicle_data.h"
#include "game/data_records.h"
#include "game/navigation_calls.h"
#include "shared/bt_span_1000_code_8008011c.h"
#include "shared/bt_span_1000_code_800f29f0.h"
#include "shared/bt_menu_render.h"
#include "shared/bt_records.h"
#include "shared/bt_externs.h"
#include "game/object_calls.h"
#include "shared/bt_span_1000_code_80091a60.h"

s32 spatialRecordInsert(void *object, s32 x, s32 z, s32 minX, s32 maxX, s32 minZ, s32 maxZ, u16 mask, u16 heading);

/**
 * Sets the box a unit of one kind covers on the ground.
 * @param x the place of the box
 * @param y the place of the box on the other axis
 * @param flags what the box collides with
 * @param shape the kind of the unit
 * @param box the box to set
 * @param scale 1 for the unit's own size
 */
void areaBoxInitForShape(f32 x, f32 y, u16 flags, u32 shape, AreaBox *box, f32 scale)
{
    switch (shape) {
    case 0:
        areaBoxInit(box, x, y, scale * -35.0f, scale * 35.0f, scale * -73.0f, scale * 81.0f, flags);
        break;
    case 1:
        areaBoxInit(box, x, y, scale * -26.0f, scale * 26.0f, scale * -38.0f, scale * 26.0f, flags);
        break;
    case 2:
        areaBoxInit(box, x, y, scale * -60.0f, scale * 60.0f, scale * -75.0f, scale * 81.0f, flags);
        break;
    }
}

/**
 * Whether a player's unit of kind 2 can still start on the rail of the scene.
 * @param player the player that spawns
 * @param scene the running scene
 * @return 1 when the player's start has a rail nobody took yet and the game uses rails
 */
s32 viewObjectIsSelectable(PlayerRecord *player, Scene *scene) {
    if (scene->rails[D_801260A0[player->type]].present) {
        if (!(player->progressFlags & 2)) {
            if (gameGetCurrentState()->mode != 9U) {
                return 1;
            }
        }
    }
    return 0;
}


/* The degrees of one binary angle unit, and the way back. */
#define ANGLE_DEGREES(units) ((units) * 0.0054931640625)
#define DEGREES_ANGLE(degrees) ((degrees) * 182.04444444)

/**
 * Puts a unit into the world: its effect, its place, its motion, its weapons and its record in the spatial index.
 * @param id the unit to start
 * @param order where it starts, for which player and as what kind
 * @return 0, or -1 when no effect slot is free
 */
s32 unitSpawnDeathEffectSlot(s16 id, SpawnOrder *order) {
    CombatUnit *unit = unitGetRecord(id);
    PlayerRecord *player = playerGetRecord(order->request.player);
    SelectionEntry *entry = tableEntry72Get(player->id);
    EffectKind00 *effect = effectSlotFree(1, 0, sizeof(EffectKind00));
    u16 heading;
    s32 i;

    if (effect == NULL) {
        return -1;
    }
    unit->effect = effect;
    effect->unit = unit;
    effect->fromPointTable = order->request.fromPointTable;
    effect->pointIndex = order->request.pointIndex;
    unit->collisionMask = 0x80;
    unit->active = 1;
    unit->visible = 1;
    unit->enabled = 1;
    unit->primary = order->request.selected;
    unit->player = order->request.player;
    unit->team = player->team;
    unit->kind = order->request.unitKind;
    unit->flags = order->flags;
    unit->driveReset = 0;
    unit->visibleViews = 0;
    unit->pitch = unit->roll = 0.0f;
    if (effect->fromPointTable) {
        DemoPose *pose = (DemoPose *)tableEntryOrNull8033B61C(effect->pointIndex);

        unit->position[0] = pose->x;
        unit->position[2] = pose->z;
        unit->position[1] = 0.0f;
        unit->hullHeading = unit->heading = ANGLE_DEGREES(pose->heading);
        unit->turretHeading = ANGLE_DEGREES(pose->turretHeading);
    } else {
        *(Vec3f *)unit->position = *(Vec3f *)&order->request.x;
        unit->turretHeading = unit->heading = ANGLE_DEGREES(order->request.heading);
        unit->hullHeading = unit->heading;
    }
    unit->viewHeading = unit->heading;
    unit->matrixTick = 0;
    if (unit->kind == 2) {
        Scene *scene = sceneGet();

        if ((!unit->primary || player->isAi || gameGetCurrentState()->mode == 7)
            && scene->rails[D_801260A0[unit->player]].present && !(player->progressFlags & 2)
            && gameGetCurrentState()->mode != 9 && gameGetCurrentState()->mode != 2) {
            f32 deltaX, deltaZ, length;
            s32 angle;

            unit->flags |= 0x804;
            player->progressFlags |= 2;
            unit->railX = scene->rails[D_801260A0[unit->player]].startX;
            unit->railZ = scene->rails[D_801260A0[unit->player]].startZ;
            deltaX = scene->rails[D_801260A0[unit->player]].endX - scene->rails[D_801260A0[unit->player]].startX;
            deltaZ = scene->rails[D_801260A0[unit->player]].endZ - scene->rails[D_801260A0[unit->player]].startZ;
            length = sqrtf(deltaX * deltaX + deltaZ * deltaZ);
            unit->railDirX = deltaX / length;
            unit->railDirZ = deltaZ / length;
            unit->railLength = length;
            unit->railPos = (unit->position[0] - unit->railX) * unit->railDirX + (unit->position[2] - unit->railZ) * unit->railDirZ;
            if (unit->railPos < 0.0f) {
                unit->railPos = 0.0f;
            }
            if (unit->railPos > unit->railLength) {
                unit->railPos = unit->railLength;
            }
            unit->position[0] = unit->railX + unit->railPos * unit->railDirX;
            unit->position[2] = unit->railZ + unit->railPos * unit->railDirZ;
            unit->turretHeading = unit->heading = ANGLE_DEGREES((u16)(unit->railDirX < 0.0f ? -angleFromRadiansLookup(unit->railDirZ) : angleFromRadiansLookup(unit->railDirZ)) + 0xC000);
            unit->hullHeading = unit->heading;
            unit->viewHeading = unit->heading;
            unit->railVelocity = 0.0f;
            unit->derailTick = 0;
            unit->derailSound = -1;
        }
    }
    unit->tiltPitch = 0.0f;
    unit->tiltRoll = 0.0f;
    unit->pitchVelocity = 0.0f;
    unit->rollVelocity = 0.0f;
    unit->shakePitch = 0.0f;
    unit->shakeRoll = 0.0f;
    unit->pitchShock = 0.0f;
    unit->rollShock = 0.0f;
    unit->hopSpeed = 0.0f;
    unit->hopHeight = 0.0f;
    unit->speed = 0.0f;
    blockClear(&unit->motion);
    switch (unit->kind) {
    case 1:
        unit->maxHealth = 30;
        unit->thrust = D_80125F18[0];
        unit->motion.inverseMass = 1.0f / D_auto_80125F24[0];
        unit->motion.inverseInertia = 1.0f / (D_auto_80125F24[0] / 12.0f * 6554.0f);
        unit->motion.height = 1.0f;
        unit->spawnTuning = D_auto_80125EFC[0];
        unit->turnRate = D_80125EF0[0];
        unit->drag = D_auto_80125F08[0];
        break;
    case 0:
        unit->maxHealth = 100;
        unit->thrust = D_80125F18[1];
        unit->motion.inverseMass = 1.0f / D_auto_80125F24[1];
        unit->motion.inverseInertia = 1.0f / (D_auto_80125F24[1] / 12.0f * 6554.0f);
        unit->motion.height = 1.0f;
        unit->spawnTuning = D_auto_80125EFC[1];
        unit->turnRate = D_80125EF0[1];
        unit->drag = D_auto_80125F08[1];
        break;
    case 2:
        unit->maxHealth = 200;
        unit->thrust = D_80125F18[2];
        unit->motion.inverseMass = 1.0f / D_auto_80125F24[2];
        unit->motion.inverseInertia = 1.0f / (D_auto_80125F24[2] / 12.0f * 6554.0f);
        unit->motion.height = 1.0f;
        unit->spawnTuning = D_auto_80125EFC[2];
        unit->turnRate = D_80125EF0[2];
        unit->drag = D_auto_80125F08[2];
        break;
    }
    if (player->isAi && gameStateModeIs3To6() && unit->kind == 2) {
        if (unit->flags & 4) {
            unit->maxHealth = unit->maxHealth * 2;
        } else {
            unit->maxHealth = unit->maxHealth + (unit->maxHealth >> 1);
        }
    }
    unit->health = unit->maxHealth;
    unit->usedTick = -1000;
    unit->firedTick = -1000;
    unit->damagedTick = -1000;
    unit->spawnReset = 0;
    unit->thirdSound = -1;
    unit->engineSound = -1;
    unit->moveSound = -1;
    unit->hitSoundTicks = 0;
    unit->leftTreadOffset = 0;
    unit->rightTreadOffset = 0;
    unit->leftTreadSpeed = 0;
    unit->rightTreadSpeed = 0;
    matrixIdentity(unit->matrix.matrix);
    matrixFromEulerRadians(unit->matrix.matrix, &unit->pitch);
    vec3CopyToUnk30(unit->matrix.matrix, unit->position);
    unit->matrix.fixed = NULL;
    unit->savedMatrix = unit->matrix;
    unit->motion.posX = unit->position[0];
    unit->motion.posZ = unit->position[2];
    unit->motion.heading = unit->heading;
    unit->specialWeapon.kind = 0;
    unit->specialWeapon.firedTick = -1000;
    for (i = 0; i < 17; i++) {
        unit->ammo[i] = 0;
    }
    if (D_auto_80135765) {
        unit->specialWeapon.kind = 5;
        unit->ammo[5] = 50;
        unit->ammo[4] = 50;
        unit->ammo[6] = 1;
        unit->ammo[12] = 60;
        unit->ammo[13] = 3;
        unit->ammo[11] = 50;
        unit->ammo[7] = 99;
    }
    unit->protectedUntil = 0;
    if (D_auto_8013576A && unit->primary && unit->player == 0) {
        unit->protectedUntil = 1000000;
    }
    unit->protected = 0;
    unit->spawnOne = 1.0f;
    heading = DEGREES_ANGLE(unit->hullHeading);
    switch (unit->kind) {
    case 1:
        unit->mainWeapon.kind = 2;
        unit->mainWeapon.firedTick = -1000;
        unit->ammo[2] = 150;
        unit->record = spatialRecordInsert(unit->effect, unit->position[0], unit->position[2], -26, 26, -38, 26, 0x4D6, heading);
        break;
    case 0:
        unit->mainWeapon.kind = 1;
        unit->mainWeapon.firedTick = -1000;
        unit->ammo[1] = 70;
        unit->record = spatialRecordInsert(unit->effect, unit->position[0], unit->position[2], -35, 35, -73, 81, 0x4D6, heading);
        break;
    case 2:
        unit->mainWeapon.kind = 3;
        unit->mainWeapon.firedTick = -1000;
        unit->ammo[3] = 70;
        unit->record = spatialRecordInsert(unit->effect, unit->position[0], unit->position[2], -60, 60, -75, 81, 0x4D6, heading);
        break;
    }
    unit->carriedBoxes = NULL;
    unit->shield = 0;
    if (!effect->fromPointTable) {
        if (D_80135834 != NULL) {
            unitInitAiState(id, order->request.chosen == 0, order->role);
        } else {
            unit->mode = 0;
            unit->collisionMask = 0x10;
        }
    }
    if (D_80125FA0 == 0) {
        D_80125FA0 = 1;
    }
    if (unit->flags & 0x1000) {
        unit->hitGlow = 0;
        unit->protectedUntil = D_801B4AA8 + 60;
    }
    if (D_auto_80135761) {
        unit->flags |= 0x80;
    }
    unit->rewardKind = entry->firstDropReward;
    switch (gameGetCurrentState()->mode) {
    case 3:
    case 4:
    case 5:
    case 6:
        if (player->type == 0 && player->id != 9) {
            unitDropRewardByKind(unit, entry->firstDropReward);
            unitDropRewardByKind(unit, entry->secondDropReward);
        }
        break;
    case 0:
    case 1:
    case 2:
    case 9:
        if ((player->progressFlags & 4) && !(unit->flags & 0x100)) {
            player->progressFlags &= ~4;
        } else {
            unitDropRewardByKind(unit, entry->firstDropReward);
            unitDropRewardByKind(unit, entry->secondDropReward);
        }
        break;
    }
    unit->teleportTick = 0;
    player->count++;
    return 0;
}

void unitStopSounds(CombatUnit *arg0) {
    s32 temp_a0;
    s32 temp_a0_2;
    s32 temp_a0_3;

    temp_a0 = (arg0->engineSound);
    if (temp_a0 != -1) {
        soundStopSlot(temp_a0);
        (arg0->engineSound) = -1;
    }
    temp_a0_2 = (arg0->moveSound);
    if (temp_a0_2 != -1) {
        soundStopSlot(temp_a0_2);
        (arg0->moveSound) = -1;
    }
    temp_a0_3 = (arg0->derailSound);
    if (temp_a0_3 != -1) {
        soundStopSlot(temp_a0_3);
        (arg0->derailSound) = -1;
    }
}

/* Resets the active entries and releases their associated resources. */

void unitsStopAllSounds(void) {
    s32 temp_a0;
    s32 temp_a0_2;
    s32 temp_a0_3;
    s32 var_s1;
    CombatUnit *unit;

    var_s1 = 0;
    do {
        unit = unitGetRecord((s16)var_s1);
        if (unit->visible != 0) {
            temp_a0 = unit->engineSound;
            if (temp_a0 != -1) {
                soundStopSlot(temp_a0);
                unit->engineSound = -1;
            }
            temp_a0_2 = unit->moveSound;
            if (temp_a0_2 != -1) {
                soundStopSlot(temp_a0_2);
                unit->moveSound = -1;
            }
            temp_a0_3 = unit->derailSound;
            if (temp_a0_3 != -1) {
                soundStopSlot(temp_a0_3);
                unit->derailSound = -1;
            }
        }
        var_s1 += 1;
    } while (var_s1 < 0x14);
}
