#include "game/scene_visibility.h"
#include "game/unit_actions.h"
#include "game/scene_records.h"
#include "game/object_calls.h"
#include "ultra64.h"
#include "game/sys_80076000.h"
#include "game/mapped_calls.h"
#include "game/mapped_data.h"
#include "shared/bt_externs.h"
#include "shared/bt_span_1000_code_800f29f0.h"
#include <ultra64.h>
#include "game/mapped_data.h"
#include "game/sys_80076000.h"
#include "shared/bt_span_1000_code_800f29f0.h"

#include "include_asm.h"

/**
 * The size of a number without its sign.
 * @param value the number
 * @return the size
 */
static inline f32 absFloat(f32 value) {
    return value < 0 ? -value : value;
}

/**
 * Move a body on by its forces for a while, and stop it when it hardly moves.
 * @param motion the motion
 * @param time how long
 */
void unitIntegrateMotion(Kinematics *motion, f32 time) {
    motion->velX += motion->inverseMass * motion->forceX * time;
    motion->velZ += motion->inverseMass * motion->forceZ * time;
    motion->velX = absFloat(motion->velX) < 0.5 ? 0.0f : motion->velX;
    motion->velZ = absFloat(motion->velZ) < 0.5 ? 0.0f : motion->velZ;
    motion->spin += motion->inverseInertia * motion->torque * time;
    motion->posX += motion->velX * time;
    motion->posZ += motion->velZ * time;
    motion->heading += motion->spin * time;
    while (motion->heading > 360.0f) {
        motion->heading -= 360.0f;
    }
    while (motion->heading < 0.0f) {
        motion->heading += 360.0f;
    }
}

#include "shared/bt_unit.h"
#include "shared/bt_player.h"
#include "shared/bt_menu_render.h"
#include "shared/bt_span_1000_code_800a27d0.h"
#include "span_1000/code_8008f4ec.h"

/**
 * Stop a sound of a unit, when it plays one.
 * @param handle the sound handle, -1 for none
 */
static inline void unitStopSound(s32 *handle) {
    if (*handle != -1) {
        soundStopSlot(*handle);
        *handle = -1;
    }
}

/**
 * Blow a unit up: book the loss and the points, show what is left of the enemy, drop its boxes and start its
 * explosion.
 * @param unit the unit
 * @param attacker the player who hit it, 4 or more for nobody
 * @param spawn whether its wreck flies off as a shot
 */
void unitHandleKilled(CombatUnit *unit, u32 attacker, s32 spawn) {
    PlayerRecord *player = playerGetRecord(unit->player);
    char text[32];
    char label[32];
    struct PolygonPoint point;
    EffectKind15 *box;
    EffectKind15 *next;
    void *camera;
    s32 count;
    s32 i;

    if (!unit->visible) {
        return;
    }
    switch ((u32)D_8012578C) {
    case 6:
    case 7:
        unit->health = 1;
        return;
    }
    if (!gameStateModeIs3To6() || !(unit->flags & 0x900)) {
        player->losses++;
    }
    if (attacker < 4) {
        if (player->team != playerGetRecord(attacker)->team) {
            playerAdjustTeamCounter(attacker, 1);
            switch (unit->kind) {
            case 1:
                playerAddScoreById(attacker, 500);
                break;
            case 0:
                if (gameGetCurrentState()->mode == 7) {
                    playerAddScoreById(attacker, ((gameGetCurrentState()->level - 5) / 3 + 1) * 1000);
                } else {
                    playerAddScoreById(attacker, 1000);
                }
                break;
            case 2:
                if (unit->flags & 4) {
                    playerAddScoreById(attacker, 5000);
                } else {
                    playerAddScoreById(attacker, 3000);
                }
                break;
            }
        } else {
            player->friendlyKills++;
        }
    }
    if (unit->flags & 0x10) {
        soundSetVolumeByNearestPlayer(31, unit->position[0], unit->position[2]);
    } else {
        soundPlayEffectByNearestPlayerDistance(13, unit->position[0], unit->position[2], 0.75f);
    }
    effectSpawnKind26((Vec3f *)unit->position, unit->kind == 1 ? 5 : 14);
    if (!(unit->flags & 0x100) && !player->isAi) {
        if (unit->flags & 0x800) {
            player->extraUnitAlive = 0;
        } else {
            player->mainUnitAlive = 0;
        }
    }
    player->count--;
    if ((gameGetCurrentState()->mode == 5 || gameGetCurrentState()->mode == 7) && unit->player) {
        count = playerSumValues22And208();
        if (count > 0) {
            if (count == 1) {
                formatString(text, "1 ENEMY");
                formatString(label, "TANK REMAINS");
            } else {
                formatString(text, "%d ENEMY", count);
                formatString(label, "TANKS REMAIN");
            }
            playerSetTwoLineMessage(playerGetRecord(0), text, label, 3.0f);
        }
    }
    if ((unit->flags & 0x800) && player->maxUnits >= 2) {
        player->maxUnits--;
    }
    player->count = player->count < 6 ? player->count : 0;
    unitStopSound(&unit->engineSound);
    unitStopSound(&unit->moveSound);
    unitStopSound(&unit->derailSound);
    if (unit->shield && D_802C3804[((QueryResult *)unit->shield)->kind].callback) {
        D_802C3804[((QueryResult *)unit->shield)->kind].callback(unit->shield, unit->effect, 4, NULL, NULL);
    }
    if (unit->carriedBoxes) {
        i = 0;
        do {
            box = unit->carriedBoxes;
            next = box->next;
            effectNodeCancel(box, unit->position[0], unit->position[2], i++);
            unit->carriedBoxes = next;
        } while (next);
    }
    unit->visible = 0;
    unitStopAndIdle(unit);
    if (!value80137900Get()) {
        playerGetCamera(player);
        if (unit->primary) {
            callbackControlSetFF((s32)player);
            if (!player->isAi) {
                if (player->count || player->reserves || player->endlessReserves) {
                    camera = cameraEffectCreate(unit->position[0], unit->position[2],
                                                (u32)(unit->turretHeading * 182.04445f), 3, unit->player);
                } else {
                    camera = cameraEffectCreate(unit->position[0], unit->position[2],
                                                (u32)(unit->turretHeading * 182.04445f), 2, unit->player);
                }
                if (camera) {
                    cameraAttachEffect(player, camera);
                }
            }
        }
    }
    if (!spawn || effectSpawnShot(unit->kind, unit->position, (u32)(unit->heading * 182.04445f), unit->player,
                                  unit->record, unit->flags & 0x10) < 0) {
        spatialRecordRemove(unit->record);
    }
    point.x = unit->position[0];
    point.y = unit->position[2];
    pickupEffectSpawn(&point, 11, 210, unitGetTeam(unit));
}

#include "span_1000/code_8008f4ec.h"
#include "shared/bt_externs.h"

static inline s32 unitImpactStrength(s32 damage) {
    s32 strength = damage / 3 + 20;

    if (strength > 40) {
        strength = 40;
    }
    return strength;
}

s32 unitTakeDamage(CombatUnit *unit, s32 amount, s32 entityId, s32 friendly) {
    PlayerRecord *player;
    EffectKind17 *shield;
    s32 damage;

    if (D_80135762) {
        return 0;
    }
    if (D_80135763 && !unitIsState2(unit)) {
        return 0;
    }
    if (!unit->visible || (unit->flags & 0x8001)) {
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
    if ((unit->flags & 0x100) && gameStateModeIs3To6()) {
        player = playerGetRecord(1);
    } else {
        player = playerGetRecord(unit->player);
    }
    damage = amount * (player->defense / 100.0f);
    if ((u32)entityId < 4) {
        damage = damage / (playerGetRecord(entityId)->offense / 100.0f);
    }
    player = playerGetRecord(unit->player);
    if (damage == 0) {
        damage = 1;
    }
    if (!unitIsState2(unit)) {
        rumbleStart(unit->player, unitImpactStrength(damage), 6, 4);
    }
    shield = (EffectKind17 *)unit->shield;
    if (shield && unit->shieldSerial == shield->header.serial) {
        if (shield->strength >= damage) {
            shield->strength -= damage;
            damage = 0;
        } else {
            damage -= shield->strength;
            shield->strength = 0;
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
    if (unit->protected == 0) {
        unit->hitGlow = 240;
    }
    unit->damagedTick = D_801B4AA8;
    if (unit->health <= 0) {
        if (!unitIsState2(unit)) {
            s32 strength = unitImpactStrength(damage);

            rumbleStart(unit->player, (u32)(strength * 1.5f), 2, 1);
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
#include "game/collision_tables.h"

/**
 * Set a point in front of a matrix.
 * @param point receives the point
 * @param ahead how far ahead
 * @param height how high
 */
static inline void pointSetAhead(Vec3f *point, f32 ahead, f32 height) {
    point->x = 0.0f;
    point->z = ahead;
    point->y = height;
}

/**
 * Find the end of the gun of a unit, seen from its turret.
 * @param kind the kind of the unit
 * @param offset receives the point
 */
static inline void barrelOffset(u32 kind, Vec3f *offset) {
    if (kind == 1) {
        pointSetAhead(offset, 19.0f, 25.0f);
    } else {
        pointSetAhead(offset, 45.0f, 36.0f);
    }
}

/**
 * Read the heading out of a matrix.
 * @param matrix the matrix
 * @return the heading, 65536 to the full circle
 */
static inline s32 headingOfMatrix(f32 (*matrix)[4]) {
    if (matrix[2][0] < 0.0f) {
        return -angleFromRadiansLookup(matrix[2][2]);
    }
    return angleFromRadiansLookup(matrix[2][2]);
}

/**
 * Let a unit glow as it fires, and note the tick.
 * @param unit the unit
 */
static inline void unitMarkFired(CombatUnit *unit) {
    if (!unit->protected) {
        unit->hitGlow = 240;
    }
    unit->firedTick = D_801B4AA8;
}

/**
 * Take the next special weapon a unit has shots for, or none when it has no more.
 * @param unit the unit
 * @param weapon the weapon to change
 */
static inline void weaponSelectNext(CombatUnit *unit, WeaponSlot *weapon) {
    u32 next = weapon->kind + 1;

    if (next == 17) {
        next = 4;
    }
    while (unit->ammo[next] == 0 && next != weapon->kind) {
        next++;
        if (next == 17) {
            next = 4;
        }
    }
    if (next == weapon->kind) {
        weapon->kind = 0;
    } else {
        weapon->kind = next;
    }
}

/**
 * Fire a weapon of a unit once it has loaded: spawn its shot or effect, take one from its ammunition and go on to
 * the next weapon when it is empty.
 * @param unit the unit
 * @param weapon the weapon
 * @param pressed whether the button went down just now
 * @param forced whether to fire without waiting
 */
void unitFireWeapon(CombatUnit *unit, WeaponSlot *weapon, u8 pressed, s8 forced) {
    s32 reload;

    if ((D_auto_80125ED4[weapon->kind] == 0) & (pressed == 0)) {
        return;
    }
    if (D_80134E68) {
        if (weapon->kind >= 4) {
            reload = 20;
        } else {
            reload = D_80125EC0[weapon->kind];
        }
    } else if ((unit->flags & 4) && weapon->kind == 3) {
        reload = (u8)(D_80125EC0[3] / 3);
    } else {
        reload = D_80125EC0[weapon->kind];
    }
    if (((weapon->firedTick + reload < D_801B4AA8) | (forced != 0)) && unit->ammo[weapon->kind] > 0) {
        switch (weapon->kind) {
        case 16:
            unit->health += (s32)(unit->maxHealth * 0.3f);
            if (unit->health > unit->maxHealth) {
                unit->health = unit->maxHealth;
            }
            break;
        case 1:
        case 3: {
            Vec3f origin;
            PointZX velocity;
            Vec3f offset;
            Vec3f point;
            f32 speed;
            s32 heading;

            offset.x = 0.0f;
            offset.z = 45.0f;
            offset.y = 36.0f;
            matrixTransformPoint(unit->savedMatrix.matrix, &offset, &point);
            unit->pitchVelocity += -2.5;
            speed = 110.0f;
            origin.x = point.x;
            origin.y = point.y;
            origin.z = point.z;
            velocity.x = unit->savedMatrix.matrix[2][0] * speed;
            velocity.z = unit->savedMatrix.matrix[2][2] * speed;
            heading = headingOfMatrix(unit->savedMatrix.matrix);
            if (effectSpawnRay(&origin, &velocity, speed, heading, unit->player, unit->kind == 2 ? 40 : 17, 0, 15,
                               unit->effect, unitIsState2(unit) == 0) >= 0) {
                if (unitIsState2(unit) == 0) {
                    soundPlayEffectSlot(weapon->kind == 1 ? 1 : 22, 0);
                } else {
                    soundPlayEffectByNearestPlayerDistance(weapon->kind == 1 ? 1 : 22, unit->position[0],
                                                           unit->position[2], 1.2f);
                }
                effectSpawnProfile42Muzzle(unit, 29);
                unitMarkFired(unit);
                if (unitIsState2(unit) == 0) {
                    rumbleStart(unit->player, 5, 5, 0);
                }
            }
            break;
        }
        case 11: {
            PlayerRecord *player = playerGetRecord(unit->player);
            Vec3f origin;
            PointZX velocity;
            Vec3f offset;
            Vec3f point;
            EffectKind16 *missile;
            f32 speed;
            s32 heading;

            barrelOffset(unit->kind, &offset);
            matrixTransformPoint(unit->savedMatrix.matrix, &offset, &point);
            unit->pitchVelocity += -2.5;
            speed = 40.0f;
            if (player->skill == 0) {
                speed = 30.0f;
            }
            origin.x = point.x;
            origin.y = point.y;
            origin.z = point.z;
            velocity.x = unit->savedMatrix.matrix[2][0] * speed;
            velocity.z = unit->savedMatrix.matrix[2][2] * speed;
            heading = headingOfMatrix(unit->savedMatrix.matrix);
            if (unitIsState2(unit)) {
                missile = effectSpawnKind16(&origin, speed, heading, unit->player, 40, 16, 0, NULL, NULL,
                                            unit->effect, 0);
            } else {
                missile = effectSpawnKind16(&origin, speed, heading, unit->player, 40, 16, 1, &player->camera.eye,
                                            &player->camera.at, unit->effect,
                                            unit->flags & 0x2000 ? unit->ammo[11] : 0);
            }
            if (missile) {
                soundSetVolumeByNearestPlayer(10, unit->position[0], unit->position[2]);
                effectSpawnProfile42Muzzle(unit, 29);
                unitMarkFired(unit);
                if (unit->flags & 0x2000) {
                    unit->ammo[11] = 1;
                }
                if (unitIsState2(unit) == 0) {
                    entityResetValueF0SetAnchor(player, missile);
                    cameraSetEyeOffsetBlended(&player->camera, &D_auto_801256F0);
                    cameraSetTargetOffset(&player->camera, &missile->localStart);
                }
            }
            break;
        }
        case 2: {
            Vec3f origin;
            PointZX velocity;
            Vec3f offset;
            Vec3f point;
            f32 speed;
            s32 heading;

            offset.z = 19.0f;
            offset.y = 25.0f;
            offset.x = weapon->barrel & 1 ? 11.1f : -11.1f;
            weapon->barrel ^= 1;
            matrixTransformPoint(unit->matrix.matrix, &offset, &point);
            unit->pitchVelocity += -2.0;
            speed = 110.0f;
            origin.x = point.x;
            origin.y = point.y;
            origin.z = point.z;
            velocity.x = unit->matrix.matrix[2][0] * speed;
            velocity.z = unit->matrix.matrix[2][2] * speed;
            heading = headingOfMatrix(unit->matrix.matrix);
            if (effectSpawnRay(&origin, &velocity, speed, heading, unit->player, 2, 1, 0, unit->effect,
                               unitIsState2(unit) == 0) >= 0) {
                soundSetVolumeByNearestPlayer(34, unit->position[0], unit->position[2]);
                unitMarkFired(unit);
            }
            break;
        }
        case 4: {
            Vec3f origin;
            PointZX velocity;
            PointZX right;
            PointZX push;
            Vec3f offset;
            Vec3f point;
            f32 speed;
            s32 heading;
            s32 i;

            barrelOffset(unit->kind, &offset);
            matrixTransformPoint(unit->savedMatrix.matrix, &offset, &point);
            unit->pitchVelocity += 3.0;
            speed = 50.0f;
            origin.x = point.x;
            origin.y = point.y;
            origin.z = point.z;
            velocity.x = unit->savedMatrix.matrix[2][0] * speed;
            velocity.z = unit->savedMatrix.matrix[2][2] * speed;
            right.z = -velocity.x;
            right.x = velocity.z;
            heading = headingOfMatrix(unit->savedMatrix.matrix);
            if (unit->flags & 0x2000) {
                for (i = 0; i < 3; i++) {
                    PointZX spread;
                    f32 jitter = randomFloatScaled(6.0f) - 3.0f;

                    spread.x = velocity.x + right.x * jitter / 10.0f;
                    spread.z = velocity.z + right.z * jitter / 10.0f;
                    push.x = -right.x * jitter / 200.0f;
                    push.z = -right.z * jitter / 200.0f;
                    if (effectSpawnKind02(&origin, &spread, &push, heading, unit->player, 14, 0, 16, unit->effect,
                                          unitIsState2(unit) == 0) >= 0 && i == 0) {
                        soundSetVolumeByNearestPlayer(10, unit->position[0], unit->position[2]);
                        weapon->firedTick = D_801B4AA8;
                        unitMarkFired(unit);
                    }
                }
            } else {
                push.x = 0.0f;
                push.z = 0.0f;
                effectSpawnKind02(&origin, &velocity, &push, heading, unit->player, 14, 0, 16, unit->effect,
                                  unitIsState2(unit) == 0);
                velocity.x += right.x / 10.0f;
                velocity.z += right.z / 10.0f;
                push.x = -right.x / 200.0f;
                push.z = -right.z / 200.0f;
                if (effectSpawnKind02(&origin, &velocity, &push, heading, unit->player, 14, 0, 16, unit->effect,
                                      unitIsState2(unit) == 0) >= 0) {
                    soundSetVolumeByNearestPlayer(10, unit->position[0], unit->position[2]);
                    weapon->firedTick = D_801B4AA8;
                    unitMarkFired(unit);
                }
                velocity.x -= right.x / 5.0f;
                velocity.z -= right.z / 5.0f;
                push.x = right.x / 200.0f;
                push.z = right.z / 200.0f;
                effectSpawnKind02(&origin, &velocity, &push, heading, unit->player, 14, 0, 16, unit->effect,
                                  unitIsState2(unit) == 0);
            }
            break;
        }
        case 5:
        case 10: {
            Vec3f origin;
            Vec3f offset;
            Vec3f point;
            s32 heading;

            barrelOffset(unit->kind, &offset);
            matrixTransformPoint(unit->savedMatrix.matrix, &offset, &point);
            origin.x = point.x;
            origin.y = point.y;
            origin.z = point.z;
            heading = (u32)(unit->turretHeading * 182.04445f);
            if (effectKind0CSpawn(&origin, heading, unit->player,
                                  weapon->kind == 5 ? 18 : 8, 38, unit->flags & 0x2000 ? 22 : 4, unit->effect,
                                  unitIsState2(unit) == 0) == 0) {
                soundSetVolumeByNearestPlayer(9, unit->position[0], unit->position[2]);
                unitMarkFired(unit);
            }
            if (unit->flags & 0x2000) {
                unit->ammo[5] = 1;
            }
            break;
        }
        case 6:
        case 7: {
            Vec3f origin;
            Vec3f offset;
            Vec3f point;
            s32 heading;

            offset.x = 0.0f;
            offset.z = 45.0f;
            offset.y = 36.0f;
            matrixTransformPoint(unit->savedMatrix.matrix, &offset, &point);
            origin.x = point.x;
            origin.y = point.y;
            origin.z = point.z;
            heading = headingOfMatrix(unit->savedMatrix.matrix);
            switch (weapon->kind) {
            case 6:
                if (effectSpawnKind0E(&origin, heading, unit->player, unit->effect) >= 0) {
                    soundPlayEffectSlot(45, 0);
                }
                break;
            case 7:
                effectSpawnKind0F(&origin, heading, unit->player, unit->effect);
                break;
            }
            break;
        }
        case 12: {
            PointZX spot;
            if (unit->flags & 0x2000) {

                PointZX point;
                PointZX velocity;
                PointZX right;
                velocity.x = -unit->matrix.matrix[2][0] * 100.0f;
                velocity.z = -unit->matrix.matrix[2][2] * 100.0f;
                right.z = -velocity.x;
                right.x = velocity.z;
                point.x = unit->position[0];
                point.z = unit->position[2];
                effectSpawnKind1E(&point, &velocity, &right, unit->player, 0, 0);
                unit->ammo[12] = 1;
            } else {
                spot.x = unit->position[0];
                spot.z = unit->position[2];
                if (effectSpawnKind1DMarker(&spot, unit->player) < 0) {
                    return;
                }
                soundSetVolumeByNearestPlayer(25, unit->position[0], unit->position[2]);
            }
            break;
        }
        case 13: {
            PointZX from;
            PointZX to;
            PointZX point;
            Vec3f offset = {0.0f, 0.0f, 0.0f};
            Vec3f place;

            if (unit->flags & 0x2000) {

                PointZX velocity;
                PointZX right;
                velocity.x = -unit->matrix.matrix[2][0] * 100.0f;
                velocity.z = -unit->matrix.matrix[2][2] * 100.0f;
                right.z = -velocity.x;
                right.x = velocity.z;
                point.x = unit->position[0];
                point.z = unit->position[2];
                effectSpawnKind1E(&point, &velocity, &right, unit->player,
                                  (u16)(u32)(unit->heading * 182.04445f + 32768.0f), 1);
                unit->ammo[13] = 1;
            } else {

                switch (unit->kind) {
                case 1:
                    offset.z = -82.0f;
                    break;
                case 0:
                case 2:
                    offset.z = -145.0f;
                    break;
                }
                matrixTransformPoint(unit->matrix.matrix, &offset, &place);
                from.x = place.x;
                from.z = place.z;
                to.x = unit->position[0];
                to.z = unit->position[2];
                if (effectSpawnKind1B(playerGetRecord(unit->player)->team, unit->player, 0,
                                      (u32)(unit->heading * 182.04445f + 32768.0f), &from, &to, unit, 0, 0) < 0) {
                    return;
                }
            }
            break;
        }
        case 14: {
            Vec3f point;

            point.y = 50.0f;
            point.x = unit->position[0] + 90.0f;
            point.z = unit->position[2];
            effectSpawnKind26(&point, 17);
            point.x = unit->position[0] - 90.0f;
            effectSpawnKind26(&point, 17);
            point.z = unit->position[2] + 90.0f;
            point.x = unit->position[0];
            effectSpawnKind26(&point, 17);
            point.z = unit->position[2] - 90.0f;
            effectSpawnKind26(&point, 17);
            unit->usedTick = D_801B4AA8;
            break;
        }
        case 15:
            unit->protectedUntil = unit->protectedUntil ? unit->protectedUntil + 900 : D_801B4AA8 + 900;
            unit->hitGlow = 240;
            break;
        }
        weapon->firedTick = D_801B4AA8;
        if (D_80134E68) {
            if (weapon->kind >= 4) {
                unit->ammo[weapon->kind]--;
            }
        } else if (!unitIsState2(unit)) {
            if (weapon->kind >= 4 || (!D_80135760 && !D_80134E69 && !(unit->flags & 0x40))) {
                unit->ammo[weapon->kind]--;
            }
        }
        if (unit->ammo[weapon->kind] == 0 && weapon->kind >= 4) {
            unit->flags &= ~0x2000;
            weaponSelectNext(unit, weapon);
        }
    } else if (((unit->ammo[weapon->kind] == 0) & (pressed != 0)) && !unitIsState2(unit)) {
        soundSetVolumeByNearestPlayer(32, unit->position[0], unit->position[2]);
    }
}

/**
 * Rock the body of a unit by its speed, its shots and the hits it took.
 * @param unit the unit
 */
void unitUpdateShake(CombatUnit *unit) {
    f32 forward;
    f32 sideways;
    f32 pitchChange;
    f32 rollChange;

    if (unit->hopSpeed != 0.0) {
        unit->hopSpeed -= unit->hopHeight;
        unit->hopHeight += 0.75;
        if (unit->hopSpeed < 0.0) {
            unit->hopSpeed = 0.0f;
            unit->hopHeight = 0.0f;
        }
        if (unit->hopSpeed > 8.0) {
            unit->hopSpeed = 8.0f;
        }
    }
    D_auto_802D8150 -= unit->motion.velX * unit->matrix.matrix[2][0] + unit->motion.velZ * unit->matrix.matrix[2][2];
    D_auto_802D8154 -= unit->motion.velX * unit->matrix.matrix[2][2] + unit->motion.velZ * -unit->matrix.matrix[2][0];
    unit->pitchVelocity += D_auto_802D8150 / 30.0f;
    unit->rollVelocity += D_auto_802D8154 / 30.0f;
    if (unit->speed != 0.0f) {
        unit->tiltPitch += randomFloatScaled(0.5f) - 0.25f;
        unit->tiltRoll += randomFloatScaled(0.5f) - 0.25f;
    }
    unit->tiltPitch += unit->pitchVelocity;
    unit->tiltRoll += unit->rollVelocity;
    unit->pitchVelocity -= unit->tiltPitch / 1.3f;
    unit->rollVelocity -= unit->tiltRoll / 1.3f;
    unit->pitchVelocity -= unit->pitchVelocity / 2.5f;
    unit->rollVelocity -= unit->rollVelocity / 2.5f;
    unit->tiltPitch = unit->tiltPitch > 10.0f ? 10.0f : unit->tiltPitch;
    unit->tiltPitch = unit->tiltPitch < -10.0f ? -10.0f : unit->tiltPitch;
    unit->tiltRoll = unit->tiltRoll > 10.0f ? 10.0f : unit->tiltRoll;
    unit->tiltRoll = unit->tiltRoll < -10.0f ? -10.0f : unit->tiltRoll;
    unit->shakePitch = randomFloatScaled(unit->pitchShock) - unit->pitchShock / 2.0f;
    unit->shakeRoll = randomFloatScaled(unit->rollShock) - unit->rollShock / 2.0f;
    unit->pitchShock -= unit->pitchShock / 10.0f;
    unit->rollShock -= unit->rollShock / 10.0f;
}


inline void unitPlayHitSound(CombatUnit *unit, s32 sound) {
    s32 handle;

    if (!unit->hitSoundTicks && unit->speed > 0.3 && unitIsState1(unit)) {
        handle = soundPlayEffectSlot(sound, 0);
        if (unit->speed < 0.5f) {
            soundSetVolume(handle, (s16)((unit->speed + unit->speed) * 28672.0f));
        }
        unit->hitSoundTicks = 32;
    }
}
s32 playerAddKill(s32, s32);

/* Give a unit ammunition for a special weapon. A unit without a special weapon takes it up. */
#define UNIT_ADD_SPECIAL(unit, weapon, count)  \
    {                                          \
        (unit)->ammo[weapon] += (count);       \
        if ((unit)->specialWeapon.kind == 0) {      \
            (unit)->specialWeapon.kind = (weapon);  \
        }                                      \
    }

/**
 * Mend a unit by a part of its full health.
 * @param unit the combat unit
 * @param part the part from 0 to 1
 */
static inline void unitMend(CombatUnit *unit, f32 part) {
    unit->health += (s32)(unit->maxHealth * part);
    if (unit->health > unit->maxHealth) {
        unit->health = unit->maxHealth;
    }
}

/**
 * Give a unit a shield, or make the one it has stronger.
 * @param unit the combat unit
 * @param strength the strength
 */
static inline void unitAddShield(CombatUnit *unit, s32 strength) {
    EffectKind17 *shield = (EffectKind17 *)unit->shield;

    if (shield != NULL && unit->shieldSerial == shield->header.serial) {
        shield->strength += strength;
        return;
    }
    unit->shield = (s32)effectSpawnKind17((s32)unit->position[0], (s32)unit->position[2], unit->player, strength, (s32)unit->effect);
    if (unit->shield) {
        unit->shieldSerial = ((EffectKind17 *)unit->shield)->header.serial;
    }
}

/**
 * Give a unit what a pickup holds: health, ammunition, a shield, points or an extra unit, with a sound and a message
 * for a player at the pad.
 * @param arg0 the combat unit
 * @param arg1 the kind of the pickup
 * @param arg2 0 to give it without points and message
 */
void unitAwardKillPoints(void *arg0, s32 arg1, s32 arg2) {
    CombatUnit *unit = arg0;
    PlayerRecord *player = playerGetRecord(unit->player);

    if (value80137900Get() == 0 && arg2 != 0) {
        soundSetVolumeByNearestPlayer(0x2B, unit->position[0], unit->position[2]);
        playerShowTimedMessage(player, arg1 + 11, 3.0f);
        playerRecordAddScore(player, 100);
    }
    switch (arg1) {
    case 0:
        if (unit->health >= unit->maxHealth) {
            UNIT_ADD_SPECIAL(unit, 16, 1);
        } else {
            unitMend(unit, 0.3f);
        }
        break;
    case 3:
        UNIT_ADD_SPECIAL(unit, 5, 5);
        break;
    case 7:
        UNIT_ADD_SPECIAL(unit, 11, 5);
        break;
    case 1:
        UNIT_ADD_SPECIAL(unit, 6, 1);
        break;
    case 15:
        UNIT_ADD_SPECIAL(unit, 7, 5);
        break;
    case 2:
        UNIT_ADD_SPECIAL(unit, 4, 5);
        break;
    case 9:
        UNIT_ADD_SPECIAL(unit, 12, 5);
        break;
    case 10:
        UNIT_ADD_SPECIAL(unit, 13, 2);
        break;
    case 19:
        UNIT_ADD_SPECIAL(unit, 13, 1);
        break;
    case 5:
        switch ((u32)unit->mainWeapon.kind) {
        case 1:
        case 3:
            unit->ammo[unit->mainWeapon.kind] += 30;
            unit->ammo[unit->mainWeapon.kind] = unit->ammo[unit->mainWeapon.kind];
            break;
        case 2:
            unit->ammo[2] += 70;
            unit->ammo[unit->mainWeapon.kind] = unit->ammo[unit->mainWeapon.kind];
            break;
        }
        break;
    case 11:
        unitMend(unit, 0.2f);
        if (D_80134E69 == 0) {
            switch ((u32)unit->mainWeapon.kind) {
            case 1:
            case 3:
                unit->ammo[unit->mainWeapon.kind] += 15;
                break;
            case 2:
                unit->ammo[2] += 35;
                break;
            }
        }
        break;
    case 4:
        unit->flags |= 0x80;
        break;
    case 8:
        unitAddShield(unit, 100);
        break;
    case 18:
        unitAddShield(unit, 25);
        break;
    case 12:
        if (D_80134E68) {
            if (unit->protectedUntil == 0) {
                unit->hitGlow = 240;
                unit->protectedUntil = D_801B4AA8 + 900;
            } else {
                unit->protectedUntil += 900;
            }
        } else {
            UNIT_ADD_SPECIAL(unit, 15, 1);
        }
        break;
    case 13:
        playerAddKill(player, 0);
        break;
    case 16:
        UNIT_ADD_SPECIAL(unit, 14, 3);
        break;
    case 14:
        playerAddScoreById(unit->player, 900);
        break;
    }
}

#include "game/sys_80076000.h"
#include "shared/bt_span_1000_code_800f29f0.h"
#include "shared/bt_externs.h"
#include <ultra64.h>
#include "shared/bt_span_1000_code_80094704.h"

void unitDropRewardByKind(CombatUnit *unit, u32 kind) {
    switch (kind) {
    case 23:
        break;
    case 22:
        switch (randomNext() & 0x1F) {
        case 0:
            unitAwardKillPoints(unit, 1, 0);
            break;
        case 1:
        case 2:
        case 3:
        case 4:
        case 5:
        case 6:
            unitAwardKillPoints(unit, 2, 0);
            break;
        case 7:
        case 8:
        case 9:
        case 10:
        case 11:
        case 12:
            unitAwardKillPoints(unit, 3, 0);
            break;
        case 13:
        case 14:
            unitAwardKillPoints(unit, 4, 0);
            break;
        case 15:
        case 16:
        case 17:
        case 18:
        case 19:
            unitAwardKillPoints(unit, 7, 0);
            break;
        case 20:
        case 21:
            unitAwardKillPoints(unit, 9, 0);
            break;
        case 22:
        case 23:
            unitAwardKillPoints(unit, 0xF, 0);
            break;
        case 24:
        case 25:
            unitAwardKillPoints(unit, 0xC, 0);
            break;
        case 26:
        case 27:
        case 28:
        case 29:
            unitAwardKillPoints(unit, 0x12, 0);
            break;
        case 30:
        case 31:
            unitAwardKillPoints(unit, 0x13, 0);
            break;
        }
        break;
    case 1:
        if ((unit->primary != 0) && (D_801B4AA8 <= 0)) {
            unitAwardKillPoints(unit, 1, 0);
        }
        break;
    default:
        unitAwardKillPoints(unit, kind, 0);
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

void unitStopSoundShowMessage(CombatUnit *unit)
{
    if (unit->moveSound != -1) {
        soundStopSlot(unit->moveSound);
        unit->moveSound = -1;
    }
    playerShowTimedMessage(playerGetRecord(unit->player), 0x24, 3.0f);
}
#ifdef NON_MATCHING
#include "game/vehicle_data.h"
#include "shared/bt_span_1000_code_800e3bc0.h"
#include "shared/bt_span_1000_code_8007963c.h"
#include "shared/bt_span_1000_code_800e21e4.h"

#define ANGLE_UNITS(degrees) ((u16)(u32)((degrees) * 182.04445f))
#define UNIT_F32(unit, offset) (*(f32 *)((u8 *)(unit) + (offset)))
#define UNIT_S32(unit, offset) (*(s32 *)((u8 *)(unit) + (offset)))

/* A pair of the motion record. */
typedef struct GroundPoint {
    f32 x;
    f32 z;
} GroundPoint;

/* What the other side of a contact answers a unit: a code, the points or the damage, and who did it. */
typedef struct DriveReply {
    u32 code;
    s32 value;
    s32 player;
    s32 unused;
} DriveReply;

/**
 * The heading a unit moves in on its rail.
 * @param unit the unit
 * @return the binary angle
 */
static inline s32 unitRailHeading(CombatUnit *unit) {
    s32 angle = unit->railDirX < 0.0f ? -angleFromRadiansLookup(unit->railDirZ) : angleFromRadiansLookup(unit->railDirZ);

    return unit->railVelocity >= 0.0f ? angle : angle + 0x8000;
}

/* Sends an event to an effect whose kind answers events. */
#define EFFECT_SEND(target, sender, event, data, answer) \
    do { \
        if (D_802C3804[(target)->kind].callback != NULL) { \
            D_802C3804[(target)->kind].callback(target, sender, event, data, answer); \
        } \
    } while (0)

/**
 * Lets the glow of a hit fade and ends the protection of a unit that just came back.
 * @param unit the unit
 */
static inline void unitFadeGlow(CombatUnit *unit) {
    if (unit->hitGlow > 0) {
        unit->hitGlow -= 32;
        if (unit->hitGlow < 0) {
            unit->hitGlow = 0;
        }
    }
    if (unit->protectedUntil < D_801B4AA8) {
        unit->protectedUntil = 0;
        unit->protected = 0;
    } else if (unit->protectedUntil - 7 < D_801B4AA8) {
        unit->hitGlow = (D_801B4AA8 - unit->protectedUntil) << 5;
    }
}

/**
 * Helper.
 */
static inline u8 isWall(void *object) {
    return (u32)object < 4;
}

void unitUpdateDriveControl(CombatUnit *unit, DriveCommand *input, s32 mode) {
    f32 m1[4][4];
    f32 m2[4][4];
    f32 m3[4][4];
    SegmentHit hits[32];
    Kinematics next;
    signed long long unset;
    f32 step;
    f32 savedTurret;
    f32 savedHull;
    f32 turned;
    f32 turn;
    s32 hitCount;
    s32 tries;
    u8 hold;
    s32 i;

    if (input->drive > 200.0f) {
        input->drive = 200.0f;
    }
    if (input->drive < -200.0f) {
        input->drive = -200.0f;
    }
    if (unit->teleportTick) {
        if (unit->teleportTick == D_801B4AA0 - 30) {
            unit->teleportTick = 0;
        } else if (unit->teleportTick == D_801B4AA0 - 15) {
            s32 k;
            s32 found = 0;

            for (k = 0; k < 5 && !found; k++) {
                if (unitUpdateSpatialBox(unit, ((StartPoint *)unit->teleportSource)[k].x, ((StartPoint *)unit->teleportSource)[k].z,
                                         ((StartPoint *)unit->teleportSource)[k].heading) >= 0) {
                    found = 1;
                    if (!unitIsState2(unit)) {
                        effectSpawnKind19(255, 255, 255, 12, unit->player);
                    }
                }
            }
            if (!found) {
                unit->teleportTick = 0;
            }
        }
    }
    if (unit->hitSoundTicks) {
        unit->hitSoundTicks--;
    }
    unitFadeGlow(unit);
    if (!unit->visible) {
        return;
    }
    unit->weaponReady[0] = 0;
    unit->weaponReady[1] = 0;
    if (unit->mainWeapon.firedTick + D_80125EC0[unit->mainWeapon.kind] < D_801B4AA8) {
        unit->weaponReady[0] = 1;
    }
    if (unit->specialWeapon.firedTick + D_80125EC0[unit->specialWeapon.kind] < D_801B4AA8) {
        unit->weaponReady[1] = 1;
    }
    step = D_801257B0 * 0.15;
    step = step > 0.9f ? 0.9f : step;
    step = step < 0.1f ? 0.1f : step;
    unit->driveReset = unset;
    unit->leftTreadOffset += unit->leftTreadSpeed;
    unit->rightTreadOffset += unit->rightTreadSpeed;
    unit->motion.torque = unit->motion.nextTorque;
    *(GroundPoint *)&unit->motion.forceX = *(GroundPoint *)&unit->motion.nextForceX;
    unit->motion.nextTorque = 0.0f;
    unit->motion.nextForceX = 0.0f;
    unit->motion.nextForceZ = 0.0f;
    if (unit->motion.velX < 5.0f && unit->motion.velZ < 5.0f) {
        input->turn *= 1.5;
    }
    savedTurret = unit->turretHeading;
    savedHull = unit->hullHeading;
    hold = input->holdHull;
    if (mode == 1) {
        turn = input->turn * unit->turnRate * step;
        unit->turretHeading -= turn;
        while (unit->turretHeading > 360.0f) {
            unit->turretHeading -= 360.0f;
        }
        while (unit->turretHeading < 0.0f) {
            unit->turretHeading += 360.0f;
        }
        if (unit->kind == 1) {
            unit->hullHeading = unit->turretHeading;
        }
        if (!hold) {
            f32 follow;

            turn = unit->turretHeading - unit->hullHeading;
            if (turn > 180.0f) {
                turn -= 360.0f;
            }
            if (turn < -180.0f) {
                turn += 360.0f;
            }
            follow = turn * turn / 200.0f;
            if (input->drive < 0.0f) {
                follow = follow * -input->drive / 80.0f;
            } else {
                follow = follow * input->drive / 80.0f;
            }
            if (follow > 4.0f) {
                follow = 4.0f;
            }
            if (turn < 0.0f) {
                unit->hullHeading -= follow;
            } else {
                unit->hullHeading += follow;
            }
        }
    } else {
        if (mode == 2) {
            input->turn /= 2.0f;
        } else if (mode == 3) {
            input->turretTurn /= 2.0f;
        }
        turn = input->turn * unit->turnRate * step;
        unit->hullHeading -= turn;
        unit->turretHeading -= turn;
        if (unit->kind != 1) {
            turn = input->turretTurn * unit->turnRate * step;
            unit->turretHeading += turn;
        }
    }
    unit->leftTreadSpeed = (s32)(-input->drive / 2.0f + input->turn / 800.0f);
    unit->rightTreadSpeed = (s32)(-input->drive / 2.0f - input->turn / 800.0f);
    unit->motion.forceX += unit->thrust * input->drive * unit->matrix.matrix[2][0];
    unit->motion.forceZ += unit->thrust * input->drive * unit->matrix.matrix[2][2];
    D_auto_802D8150 = unit->motion.velX * unit->matrix.matrix[2][0] + unit->motion.velZ * unit->matrix.matrix[2][2];
    D_auto_802D8154 = unit->motion.velX * unit->matrix.matrix[2][2] + unit->motion.velZ * -unit->matrix.matrix[2][0];
    unit->motion.forceX -= unit->motion.velX * unit->drag;
    unit->motion.forceZ -= unit->motion.velZ * unit->drag;
    next = unit->motion;
    turned = next.heading = unit->hullHeading;
    unitIntegrateMotion(&next, step);
    tries = 0;
    if (next.velX > 512.0f) {
        next.velX = 512.0f;
    }
    if (next.velX < -512.0f) {
        next.velX = -512.0f;
    }
    if (next.velZ > 512.0f) {
        next.velZ = 512.0f;
    }
    if (next.velZ < -512.0f) {
        next.velZ = -512.0f;
    }
    if (unit->lastPosition.x != next.posX || unit->lastPosition.z != next.posZ || unit->lastHeading != next.heading) {
        PointZX rest;
        PointZX normal;
        PointZX contact;
        PointZX way;
        PointZX unusedPoint;
        QueryBox body;
        GroundPoint place;
        QueryResult *object;
        f32 spin;
        u8 blocked;
        f32 speedX, speedZ;
        u16 angle;

        place = *(GroundPoint *)&unit->motion.posX;
        way.x = next.velX;
        way.z = next.velZ;
        spin = next.spin;
        body = D_803B8254[unit->record].box;
    retry:
        blocked = 0;
        object = NULL;
        recordSetThree(&body, (s32)place.x, (s32)place.z, (u16)(u32)(next.heading * 182.04444444));
        if ((u8)spatialQueryBodyHit(unit->record, &body, unit->collisionMask, (s32 *)&normal, (s32 *)&object)) {
            blocked = 1;
            if (tries == 1) {
                spin = 0.0f;
                turned = 0.0f;
                unit->hullHeading = savedHull;
                if (mode != 1) {
                    unit->turretHeading = savedTurret;
                }
                contact.x = unit->motion.posX;
                contact.z = unit->motion.posZ;
            }
            if (tries == 0) {
                place.x += normal.x * 5.0f;
                place.z += normal.z * 5.0f;
                way.x = 0.0f;
                way.z = 0.0f;
                next.posX = place.x;
                next.posZ = place.z;
                tries = 1;
                goto retry;
            }
        }
        if (!blocked) {
            if (way.x != 0.0f || way.z != 0.0f) {
                blocked = spatialQuerySweep(&body, unit->record, unit->collisionMask, (f32 *)&way, (f32 *)&rest, (s32)&contact, (s32)&normal,
                                            (s32 *)&object);
                if (blocked) {
                    unit->motion.velX *= -0.3;
                    unit->motion.velZ *= -0.3;
                    unit->motion.posX = unit->motion.posX;
                    unit->motion.posZ = unit->motion.posZ;
                    unit->motion.velX += normal.x * 5.0f;
                    unit->motion.velZ += normal.z * 5.0f;
                    turned -= next.heading;
                }
            }
        }
        if (blocked) {
            while (next.heading > 360.0f) {
                next.heading -= 360.0f;
            }
            while (next.heading < 0.0f) {
                next.heading += 360.0f;
            }
            if ((u32)object >= 4) {
                HitReport report;
                DriveReply reply = {1, 0, 0, 0};

                report.heading = unitHeadingFromMotionVector(unit, &next);
                report.position.x = contact.x;
                report.position.y = 0.0f;
                report.position.z = contact.z;
                switch (unit->kind) {
                case 1:
                    report.damage = 10;
                    break;
                case 0:
                    report.damage = 17;
                    break;
                case 2:
                    report.damage = 17;
                    break;
                }
                report.player = unit->player;
                report.direct = !unitIsState2(unit);
                if (D_802C3804[object->kind].callback != NULL) {
                    D_802C3804[object->kind].callback(object, unit->effect, 0, &report, &reply);
                }
                if (unitIsState2(unit)) {
                    if (object->kind == 0x1B) {
                        unitHandleContactWithEffect(unit, object, 8, (f32 *)&contact);
                    }
                    if (object->kind == 0) {
                        unitHandleContactWithEffect(unit, object, 8, (f32 *)&contact);
                    }
                }
            }
            if (unit->speed > 0.2) {
                if ((u32)object < 4) {
                    unitPlayHitSound(unit, 0x11);
                } else {
                    switch (object->kind) {
                    case 6:
                        break;
                    case 0:
                        unitPlayHitSound(unit, 0xF);
                        break;
                    case 0x10:
                        unitPlayHitSound(unit, 0x23);
                        break;
                    default:
                        unitPlayHitSound(unit, 0x11);
                        break;
                    }
                }
                if ((u32)object < 4 || object->kind == 5) {
                    rumbleStart(unit->player, 16, 2, 2);
                }
            }
        } else {
            unit->lastPosition.x = unit->position[0];
            unit->lastPosition.z = unit->position[2];
            unit->lastHeading = unit->heading;
            unit->motion = next;
            unit->hullHeading = next.heading;
            unit->position[0] = unit->motion.posX;
            unit->position[2] = unit->motion.posZ;
            unit->heading = unit->motion.heading;
            angle = ANGLE_UNITS(unit->hullHeading);
            spatialSampleMotionAt(unit->record, unit->position[0], unit->position[2], angle);
            turned -= next.heading;
        }
        unit->turretHeading = unit->turretHeading - turned + spin;
        if (unit->kind == 1) {
            unit->turretHeading = unit->hullHeading;
        }
        if (spatialBodyCollidesAny(unit->record, hits, &hitCount)) {
            DriveReply reply = {1, 0, 0, 0};
            HitReport report;
            PointZX point;
            s32 j;

            for (j = 0; j < hitCount; j++) {
                if (!isWall(hits[j].object)) {
                    report.heading = unitHeadingFromMotionVector(unit, &next);
                    report.position.x = hits[j].x;
                    report.position.z = hits[j].z;
                    EFFECT_SEND((QueryResult *)hits[j].object, unit->effect, 0, &report, &reply);
                    point.x = report.position.x;
                    point.z = report.position.z;
                    unitHandleContactWithEffect(unit, hits[j].object, 0, (f32 *)&point);
                    switch (reply.code) {
                    case 4:
                        if ((unit->motion.velX < 0.0f ? -unit->motion.velX : unit->motion.velX) > 0.1f || (unit->motion.velZ < 0.0f ? -unit->motion.velZ : unit->motion.velZ) > 0.1f) {
                            unit->pitchVelocity -= 1.2f;
                        }
                        break;
                    case 5:
                        unit->pitchVelocity -= 6.0f;
                        break;
                    case 3:
                        if (!unitIsState2(unit)) {
                            unitAwardKillPoints(unit, reply.value, 1);
                        }
                        break;
                    case 8:
                        unitTakeDamage(unit, reply.value, reply.player, 0);
                        unit->pitchVelocity -= reply.value * 0.2f;
                        break;
                    case 9:
                        playerGetRecord(unit->player)->state = 2;
                        break;
                    case 10:
                        if (unit->teleportTick == 0) {
                            unit->teleportTick = D_801B4AA0;
                            unit->teleportSource = (void *)reply.value;
                        }
                        break;
                    }
                }
            }
        }
        speedX = absFloat(unit->motion.velX);
        speedZ = absFloat(unit->motion.velZ);
        unit->speed = speedX < speedZ ? speedX * 0.75f + speedZ : speedZ * 0.75f + speedX;
        if (unit->speed > 100.0) {
            unit->speed = 1.0f;
        } else {
            unit->speed = unit->speed / 100.0;
        }
        if (unit->speed - unit->lastSpeed > 0.1) {
            unit->flags |= 0x200;
        } else {
            unit->flags &= ~0x200;
        }
        unit->lastSpeed = unit->speed;
    }
    unitUpdateShake(unit);
    matrixIdentity(m1);
    matrixIdentity(m2);
    matrixRotateZByAngle((EffectMatrix16 *)m2, (EffectMatrix16 *)m1, ANGLE_UNITS(unit->tiltRoll + unit->shakeRoll));
    matrixRotateXByAngle(m1, m2, ANGLE_UNITS(unit->tiltPitch + unit->shakePitch));
    matrixRotateYByAngle(m2, m1, ANGLE_UNITS(unit->hullHeading));
    matrixIdentity(m3);
    unit->position[1] += unit->hopHeight;
    vec3CopyToUnk30(m3, unit->position);
    unit->position[1] -= unit->hopHeight;
    matrixMultiply4x4(m1, m3, unit->matrix.matrix);
    matrixIdentity(m1);
    matrixIdentity(m2);
    matrixRotateZByAngle((EffectMatrix16 *)m2, (EffectMatrix16 *)m1, ANGLE_UNITS(unit->tiltRoll + unit->shakeRoll));
    matrixRotateXByAngle(m1, m2, ANGLE_UNITS(unit->tiltPitch + unit->shakePitch));
    matrixRotateYByAngle(m2, m1, ANGLE_UNITS(unit->turretHeading));
    matrixIdentity(m3);
    unit->position[1] += unit->hopHeight;
    vec3CopyToUnk30(m3, unit->position);
    unit->position[1] -= unit->hopHeight;
    matrixMultiply4x4(m1, m3, unit->savedMatrix.matrix);
    unit->motion.forceX = 0.0f;
    unit->motion.forceZ = 0.0f;
    unit->motion.torque = 0.0f;
    if (D_80134E68) {
        if (input->fireMain) {
            if (unit->specialWeapon.kind) {
                unitFireWeapon(unit, &unit->specialWeapon, input->mainPressed, 0);
            } else {
                unitFireWeapon(unit, &unit->mainWeapon, input->mainPressed, 0);
            }
        }
    } else {
        if (input->fireMain) {
            unitFireWeapon(unit, &unit->mainWeapon, input->mainPressed, 0);
        }
        if ((unit->flags & 0x2000) && !(D_801B4AA0 & 3)) {
            unitFireWeapon(unit, &unit->specialWeapon, 1, 1);
        }
        if (input->fireSpecial && !(unit->flags & 0x2000)) {
            if (input->specialPressed) {
                ButtonState *pad = controllerReadMirrored(unit->player);

                if (pad->pressed & playerGetRecord(unit->player)->controlFlags[2]) {
                    switch (unit->specialWeapon.kind) {
                    case 4:
                    case 5:
                    case 11:
                    case 12:
                        if (unit->ammo[unit->specialWeapon.kind] >= 15) {
                            unit->flags |= 0x2000;
                        }
                        break;
                    case 13:
                        if (unit->ammo[unit->specialWeapon.kind] >= 6) {
                            unit->flags |= 0x2000;
                        }
                        break;
                    }
                }
            }
            unitFireWeapon(unit, &unit->specialWeapon, input->specialPressed, 0);
        }
    }
    if (unit->primary && (D_80135834 == NULL || unitIsState1(unit))) {
        if (unit->engineSound == -1) {
            unit->engineSound = soundPlayEffectSlot(0x10, 1);
        }
        soundSetPitch(unit->engineSound, (unit->speed + 0.8f) * D_80125F94[unit->kind]);
        soundSetVolume(unit->engineSound, 0x3800);
        if (unit->speed > 0.5) {
            if (unit->moveSound == -1) {
                unit->moveSound = soundPlayEffectSlot(0x12, 1);
            }
            soundSetVolume(unit->moveSound, (unit->speed - 0.5f) * 2.0f * 28672.0f);
            soundSetPitch(unit->moveSound, D_80125F94[unit->kind]);
        } else {
            unitStopSound(&unit->moveSound);
        }
    }
    if (unit->shield) {
        if (((EffectHeader *)unit->shield)->serial != unit->shieldSerial) {
            unit->shield = 0;
        } else {
            s32 record = unit->record;

            EFFECT_SEND((QueryResult *)unit->shield, unit->effect, 5, &record, NULL);
        }
    }
}

void unitUpdateDriveAuto(CombatUnit *unit, DriveCommand *input) {
    f32 m1[4][4];
    f32 m2[4][4];
    f32 m3[4][4];
    SegmentHit hits[32];
    Kinematics motion;
    PointZX saved;
    s32 hitCount;
    signed long long unset;
    f32 savedPos;
    f32 step;
    f32 turn;
    f32 power;
    f32 topSpeed;
    f32 change;
    f32 volume;
    s32 collided = 0;
    s32 event = 0;
    s32 angle;
    s32 sound;
    s32 i;

    if (unit->hitSoundTicks) {
        unit->hitSoundTicks--;
    }
    if (!unit->visible) {
        return;
    }
    unitFadeGlow(unit);
    if (input->leaveRail && !unitIsState2(unit) && gameGetCurrentState()->mode != 7) {
        if (unit->derailTick == 0) {
            unit->derailTick = D_801B4AA8;
        } else if (unit->derailTick + 60 < D_801B4AA8) {
            if (!playerGetRecord(unit->player)->locked) {
                unit->hullHeading = unit->turretHeading;
            }
            unit->flags &= ~4;
            unit->motion.posX = unit->position[0];
            unit->motion.posZ = unit->position[2];
        } else if (unit->derailTick + 5 < D_801B4AA8) {
            if (unit->derailSound == -1) {
                unit->derailSound = soundPlayEffectSlot(0x15, 0);
            }
        }
    } else {
        if (unit->derailSound != -1) {
            soundSetVolume(unit->derailSound, 0);
            unit->derailSound = -1;
        }
        unit->derailTick = 0;
    }
    unit->weaponReady[0] = 0;
    if (unit->mainWeapon.firedTick + D_80125EC0[unit->mainWeapon.kind] < D_801B4AA8) {
        unit->weaponReady[0] = 1;
    }
    unit->weaponReady[1] = 0;
    if (unit->specialWeapon.firedTick + D_80125EC0[unit->specialWeapon.kind] < D_801B4AA8) {
        unit->weaponReady[1] = 1;
    }
    step = D_801257B0 * 0.15;
    turn = -input->turretTurn * 100.0f;
    if (step > 1.0f) {
        step = 1.0f;
    }
    if (step < 0.1f) {
        step = 0.1f;
    }
    unit->turretHeading -= turn * unit->turnRate * step * 1.98f;
    unit->driveReset = unset;
    power = gameGetCurrentState()->mode == 7 ? 1.4f : 1.0f;
    topSpeed = power * 26.5f;
    change = (-topSpeed * input->turn / 100.0f - unit->railVelocity) / (4.0f / power);
    if (change > power * 8.06f) {
        change = power * 8.06f;
    } else if (change < -(power * 8.06f)) {
        change = -(power * 8.06f);
    }
    unit->railVelocity += change;
    if (unit->railVelocity > topSpeed) {
        unit->railVelocity = topSpeed;
    }
    if (unit->railVelocity < -topSpeed) {
        unit->railVelocity = -topSpeed;
    }
    savedPos = unit->railPos;
    unit->railPos = savedPos + unit->railVelocity;
    if (unit->railPos < 0.0f) {
        if (unit->railVelocity < -15.9) {
            soundSetVolumeByNearestPlayer(0x17, unit->position[0], unit->position[2]);
        }
        unit->railVelocity = -unit->railVelocity / 0.82f;
        unit->railPos = 0.0f;
    }
    if (unit->railPos > unit->railLength) {
        if (unit->railVelocity > 15.9) {
            soundSetVolumeByNearestPlayer(0x17, unit->position[0], unit->position[2]);
        }
        unit->railVelocity = -unit->railVelocity / 0.82f;
        unit->railPos = unit->railLength;
    }
    saved.x = unit->position[0];
    saved.z = unit->position[2];
    unit->position[0] = unit->railX + unit->railDirX * unit->railPos;
    unit->position[2] = unit->railZ + unit->railDirZ * unit->railPos;
    unit->position[1] = 0.0f;
    spatialSampleMotionAt(unit->record, unit->position[0], unit->position[2], ANGLE_UNITS(unit->hullHeading));
    if (spatialBodyCollidesAny(unit->record, hits, &hitCount)) {
        DriveReply reply = {1, 0, 0, 0};
        HitReport report;

        for (i = 0; i < hitCount; i++) {
            if ((u32)hits[i].object >= 4) {
                report.heading = unitRailHeading(unit);
                report.position.x = hits[i].x;
                report.position.z = hits[i].z;
                EFFECT_SEND((QueryResult *)hits[i].object, unit->effect, 0, &report, &reply);
                switch (reply.code) {
                case 0:
                    collided = 1;
                    event = 1;
                    break;
                case 4:
                    if (absFloat(unit->motion.velX) > 0.1f || (unit->motion.velZ < 0.0f ? -unit->motion.velZ : unit->motion.velZ) > 0.1f) {
                        unit->pitchVelocity -= 1.2f;
                    }
                    break;
                case 5:
                    unit->pitchVelocity -= 6.0;
                    break;
                case 3:
                    unitAwardKillPoints(unit, reply.value, 1);
                    break;
                }
            } else {
                collided = 1;
                event = 2;
                if (!unit->hitSoundTicks && unit->speed > 0.3 && unitIsState1(unit)) {
                    sound = soundPlayEffectSlot(0x11, 0);
                    if (unit->speed < 0.5f) {
                        soundSetVolume(sound, unit->speed * 2.0f * 28672.0f);
                    }
                    unit->hitSoundTicks = 32;
                }
            }
            motion.velX = 0.0f;
            motion.velZ = 0.0f;
            unit->railVelocity = 0.0f;
        }
    }
    if (collided) {
        unit->position[0] = saved.x;
        unit->position[2] = saved.z;
        unit->railPos = savedPos;
        spatialSampleMotionAt(unit->record, unit->position[0], unit->position[2], ANGLE_UNITS(unit->hullHeading));
        unitHandlerEmptyA(unit, event);
        unit->railVelocity = 0.0f;
    }
    unitUpdateShake(unit);
    matrixIdentity(m1);
    matrixIdentity(m2);
    matrixRotateZByAngle((EffectMatrix16 *)m2, (EffectMatrix16 *)m1, ANGLE_UNITS(unit->tiltRoll));
    matrixRotateXByAngle(m1, m2, ANGLE_UNITS(unit->tiltPitch));
    matrixRotateYByAngle(m2, m1, ANGLE_UNITS(unit->hullHeading));
    matrixIdentity(m3);
    vec3CopyToUnk30(m3, unit->position);
    matrixMultiply4x4(m1, m3, unit->matrix.matrix);
    matrixIdentity(m1);
    matrixIdentity(m2);
    matrixRotateZByAngle((EffectMatrix16 *)m2, (EffectMatrix16 *)m1, ANGLE_UNITS(unit->tiltRoll));
    matrixRotateXByAngle(m1, m2, ANGLE_UNITS(unit->tiltPitch));
    matrixRotateYByAngle(m2, m1, ANGLE_UNITS(unit->turretHeading));
    matrixIdentity(m3);
    vec3CopyToUnk30(m3, unit->position);
    matrixMultiply4x4(m1, m3, unit->savedMatrix.matrix);
    if (input->fireMain) {
        unitFireWeapon(unit, &unit->mainWeapon, input->mainPressed, 0);
    }
    if (input->fireSpecial) {
        unitFireWeapon(unit, &unit->specialWeapon, input->specialPressed, 0);
    }
    if (unit->primary && (D_80135834 == NULL || unitIsState1(unit))) {
        volume = (unit->railVelocity < 0.0f ? -unit->railVelocity : unit->railVelocity) / 21.2f;
        if (volume > 1.0) {
            volume = 1.0f;
        }
        if (volume > 0.1) {
            if (unit->moveSound == -1) {
                unit->moveSound = soundPlayEffectSlot(0x18, 1);
            }
            soundSetPitch(unit->moveSound, volume + 0.8f);
            soundSetVolume(unit->moveSound, volume * 28672.0f);
        } else {
            unitStopSound(&unit->moveSound);
        }
    } else {
        unitStopSound(&unit->moveSound);
    }
    if (unit->shield) {
        if (((EffectHeader *)unit->shield)->serial != unit->shieldSerial) {
            unit->shield = 0;
        } else {
            s32 record = unit->record;

            EFFECT_SEND((QueryResult *)unit->shield, unit->effect, 5, &record, NULL);
        }
    }
    if (!(unit->flags & 4)) {
        unitStopSound(&unit->moveSound);
        playerShowTimedMessage(playerGetRecord(unit->player), 0x24, 3.0f);
    }
}
#else
INCLUDE_ASM("span_1000", unitUpdateDriveAuto);
#endif

#ifdef NON_MATCHING
#include "game/render_calls.h"
#include "game/data_records.h"

/**
 * Gives a unit of a demo one shot of special weapon 10 for the ammunition of weapon 6.
 * @param unit the unit
 */
static inline void unitDemoReload(CombatUnit *unit) {
    if (unit->ammo[6]) {
        unit->specialWeapon.kind = 10;
        unit->ammo[10] = 1;
    }
}

/**
 * Turns the treads of a unit to fit a step to a place, forward and around.
 * @param unit the unit
 * @param x the place
 * @param z the place on the other axis
 * @param heading the heading there, as a binary angle
 */
inline void unitHeadingDeltaWrapped(CombatUnit *unit, f32 x, f32 z, u16 heading) {
    f32 around = heading * (360.0f / 65536.0f) - unit->heading;
    f32 ahead;
    f32 turn, dx, dz, sine, cosine, move;
    s32 left, right;

    if (around < -180.0f) {
        around += 360.0f;
    }
    if (around > 180.0f) {
        around -= 360.0f;
    }
    ahead = (angleSin(ANGLE_UNITS(unit->heading)) * (x - unit->position[0]) + angleCos(ANGLE_UNITS(unit->heading)) * (z - unit->position[2])) * 13.0f;
    turn = around * (1.0f / 180.0f);
    unit->leftTreadSpeed = (s8)(ahead + turn);
    unit->rightTreadSpeed = (s8)(ahead - turn);
}

/**
 * Moves a unit the way a recorded demo holds it, and plays the events of the demo.
 * @param unit the unit
 * @param pose where the demo has the unit now
 */
void unitUpdateDriveDemo(CombatUnit *unit, DemoPose *pose) {
    f32 m1[4][4];
    f32 m2[4][4];
    f32 m3[4][4];
    SegmentHit hits[16];
    s32 hitCount;
    s32 event;
    s32 i;

    if (!unit->visible) {
        return;
    }
    unit->weaponReady[0] = 0;
    if (unit->mainWeapon.firedTick + D_80125EC0[unit->mainWeapon.kind] < D_801B4AA8) {
        unit->weaponReady[0] = 1;
    }
    unit->weaponReady[1] = 0;
    if (unit->specialWeapon.firedTick + D_80125EC0[unit->specialWeapon.kind] < D_801B4AA8) {
        unit->weaponReady[1] = 1;
    }
    unitHeadingDeltaWrapped(unit, pose->x, pose->z, pose->heading);
    unit->leftTreadOffset += unit->leftTreadSpeed;
    unit->rightTreadOffset += unit->rightTreadSpeed;
    unit->position[0] = pose->x;
    unit->position[2] = pose->z;
    unit->heading = pose->heading * (360.0f / 65536.0f);
    unit->turretHeading = pose->turretHeading * (360.0f / 65536.0f);
    unit->hullHeading = unit->heading;
    spatialSampleMotionAt(unit->record, unit->position[0], unit->position[2], ANGLE_UNITS(unit->hullHeading));
    if (spatialBodyCollidesAny(unit->record, hits, &hitCount)) {
        DriveReply reply = {1, 0, 0, 0};
        HitReport report;

        for (i = 0; i < hitCount; i++) {
            if ((u32)hits[i].object >= 4) {
                report.heading = unit->matrix.matrix[2][0] < 0.0f ? -angleFromRadiansLookup(unit->matrix.matrix[2][2])
                                                                  : angleFromRadiansLookup(unit->matrix.matrix[2][2]);
                report.position.x = hits[i].x;
                report.position.z = hits[i].z;
                EFFECT_SEND((QueryResult *)hits[i].object, unit->effect, 0, &report, &reply);
                switch (reply.code) {
                case 0:
                    break;
                case 4:
                    if ((unit->motion.velX < 0.0f ? -unit->motion.velX : unit->motion.velX) > 0.1f || (unit->motion.velZ < 0.0f ? -unit->motion.velZ : unit->motion.velZ) > 0.1f) {
                        unit->pitchVelocity -= 1.2f;
                    }
                    break;
                case 5:
                    unit->pitchVelocity -= 6.0;
                    break;
                case 3:
                    unitAwardKillPoints(unit, reply.value, 1);
                    unitDemoReload(unit);
                    break;
                }
            } else {
                unitPlayHitSound(unit, 0x11);
            }
        }
    }
    unitUpdateShake(unit);
    matrixIdentity(m1);
    matrixIdentity(m2);
    matrixRotateZByAngle((EffectMatrix16 *)m2, (EffectMatrix16 *)m1, ANGLE_UNITS(unit->tiltRoll));
    matrixRotateXByAngle(m1, m2, ANGLE_UNITS(unit->tiltPitch));
    matrixRotateYByAngle(m2, m1, ANGLE_UNITS(unit->hullHeading));
    matrixIdentity(m3);
    vec3CopyToUnk30(m3, unit->position);
    matrixMultiply4x4(m1, m3, unit->matrix.matrix);
    matrixIdentity(m1);
    matrixIdentity(m2);
    matrixRotateZByAngle((EffectMatrix16 *)m2, (EffectMatrix16 *)m1, ANGLE_UNITS(unit->tiltRoll));
    matrixRotateXByAngle(m1, m2, ANGLE_UNITS(unit->tiltPitch));
    matrixRotateYByAngle(m2, m1, ANGLE_UNITS(unit->turretHeading));
    matrixIdentity(m3);
    vec3CopyToUnk30(m3, unit->position);
    matrixMultiply4x4(m1, m3, unit->savedMatrix.matrix);
    event = demoEventValueForKind(((EffectKind00 *)unit->effect)->pointIndex);
    if (event & 0x80) {
        unitAwardKillPoints(unit, event & ~0x80, 0);
        unitDemoReload(unit);
    } else {
        switch (event) {
        case 1:
            unitFireWeapon(unit, &unit->mainWeapon, 1, 1);
            break;
        case 2:
            unitFireWeapon(unit, &unit->specialWeapon, 1, 1);
            break;
        case 3:
            unit->flags |= 1;
            break;
        case 4:
            unit->flags |= 2;
            break;
        case 6:
            unitSpawnDebrisByType(unit);
            unitHandleKilled(unit, -1, 0);
            break;
        case 5:
            unit->kind = 2;
            unit->mainWeapon.kind = 3;
            unit->ammo[3] = 100;
            break;
        case 7:
            unit->kind = 1;
            unit->mainWeapon.kind = 2;
            unit->ammo[2] = 500;
            break;
        case 8:
            unit->flags |= 0x4000;
            break;
        case 9:
            unit->flags &= ~0x4000;
            break;
        }
    }
    if (unit->flags & 0x4000) {
        unitFireWeapon(unit, &unit->mainWeapon, 0, 0);
    }
    if (((EffectKind00 *)unit->effect)->pointIndex == 0) {
        if (unit->engineSound == -1) {
            unit->engineSound = soundPlayEffectSlot(0x10, 1);
        }
        soundSetPitch(unit->engineSound, unit->speed + 0.8f);
        soundSetVolume(unit->engineSound, 0x3800);
        if (unit->speed > 0.5) {
            if (unit->moveSound == -1) {
                unit->moveSound = soundPlayEffectSlot(0x12, 1);
            }
            soundSetVolume(unit->moveSound, (unit->speed - 0.5f) * 2.0f * 28672.0f);
        } else {
            unitStopSound(&unit->moveSound);
        }
    }
}
#else
INCLUDE_ASM("span_1000", unitHeadingDeltaWrapped);
INCLUDE_ASM("span_1000", unitUpdateDriveDemo);
#endif

void playerRecordSyncValue450(void *arg0) {
    CombatUnit *arg0Record = arg0;
    if (arg0Record->matrixTick != D_801B4AA0) {
        arg0Record->matrix.fixed = 0;
        arg0Record->savedMatrix.fixed = 0;
        arg0Record->matrixTick = (s32) D_801B4AA0;
    }
}

#ifdef NON_MATCHING
#include "game/scene_resources.h"
#include "game/model_calls.h"

/* A matrix that changes nothing. */
#define MATRIX_IDENTITY {{1.0f, 0.0f, 0.0f, 0.0f}, {0.0f, 1.0f, 0.0f, 0.0f}, {0.0f, 0.0f, 1.0f, 0.0f}, {0.0f, 0.0f, 0.0f, 1.0f}}
#define VIEW_IDENTITY {MATRIX_IDENTITY, NULL}

/**
 * Sets a point beside another one.
 * @param out the point to set
 * @param from the other point
 * @param x how far on the first axis
 * @param y how far up
 * @param z how far on the last axis
 */
static inline void pointBeside(Vec3f *out, f32 *from, f32 x, f32 y, f32 z) {
    out->x = from[0] + x;
    out->y = from[1] + y;
    out->z = from[2] + z;
}

/**
 * The views that see the hull of a unit: the view that sits in the unit does not.
 * @param unit the unit
 * @param player its player
 * @param mask the views that see the place of the unit
 * @return one bit for each view
 */
static inline u8 unitHullMask(CombatUnit *unit, PlayerRecord *player, u8 mask) {
    if (player->cameraEffect == (s32)unit->effect && player->cameraAttached && player->soundMode == 0) {
        mask &= ~(1 << player->type);
    }
    return mask;
}

/**
 * Queues the models of a unit: its shadow, its hull and turret by its health, the boxes it carries, and a glow when it is hit
 * or just came back.
 * @param unit the unit
 */
void unitQueueDrawParts(CombatUnit *unit) {
    PointZX corners[4];
    Gfx color[1];
    Vec3f place;
    PlayerRecord *player;
    SelectionEntry *entry;
    s32 frame;
    s32 glows;
    s32 layer;
    Gfx *source;
    s32 count;
    Gfx *override;
    Scene *scene;
    EffectKind15 *box;
    u8 mask;

    layer = 1;
    player = playerGetRecord(unit->player);
    glows = 0;
    entry = tableEntry72Get(player->id);
    source = NULL;
    count = 0;
    override = NULL;
    frame = player->soundClass;
    if (unit->matrixTick != D_801B4AA0) {
        unit->matrix.fixed = NULL;
        unit->savedMatrix.fixed = NULL;
        unit->matrixTick = D_801B4AA0;
    }
    corners[0].x = unit->position[0] - 80.0f;
    corners[0].z = unit->position[2] - 80.0f;
    corners[1].x = unit->position[0] - 80.0f;
    corners[1].z = unit->position[2] + 80.0f;
    corners[2].x = unit->position[0] + 80.0f;
    corners[2].z = unit->position[2] + 80.0f;
    corners[3].x = unit->position[0] + 80.0f;
    corners[3].z = unit->position[2] - 80.0f;
    scene = sceneGet();
    mask = sceneQuadVisibleMask(scene, (f32 (*)[2])corners);
    unit->visibleViews = mask;
    if (unit->protectedUntil && (!unit->carriedBoxes || unit->protected)) {
        glows = 1;
    }
    if (unit->carriedBoxes) {
        u8 others = mask & ~(1 << unit->player);

        box = unit->carriedBoxes;
        switch (unit->kind) {
        case 1:
            pointBeside(&place, unit->position, 0.0f, 50.0f, 0.0f);
            break;
        case 0:
            pointBeside(&place, unit->position, 0.0f, 50.0f, 0.0f);
            break;
        case 2:
            pointBeside(&place, unit->position, 0.0f, 100.0f, 0.0f);
            break;
        }
        for (; box != NULL; box = box->next) {
            if (D_auto_80135776) {
                ViewMatrix turned = VIEW_IDENTITY;

                targetSetRotationBasis(&turned, place.x, place.y, place.z, D_801B4AA0 % 30 * 0x888);
                sceneSpawnForMaskedPlayers(scene, D_auto_802D5A60, &turned, 0, 0, others);
            } else {
                sceneQueueBillboardParts(scene, D_auto_802D5AAC, &place, 1.0f, 1.0f, 0, NULL, 0, 0, others);
            }
            place.z += -20.0;
        }
    }
    if (glows) {
        if (unit->hitGlow) {
            gDPSetPrimColor(&color[0], 0, 0, player->red, player->green, player->blue, unit->hitGlow);
        } else {
            if (unit->player >= gameModeGet()) {
                return;
            }
            gDPSetPrimColor(&color[0], 0, 0, player->red, player->green, player->blue, 24);
            mask = 1 << unit->player;
        }
        source = color;
        count = 1;
        override = (Gfx *)&D_80125808;
        layer = 4;
    }
    switch (unit->kind) {
    case 1:
        if (!glows) {
            sceneSpawnForMaskedPlayers(scene, D_auto_802D5AD6, &unit->matrix, 5, 0, mask);
        }
        if (unit->health > unit->maxHealth / 2) {
            if ((entry->extraModel != 0xFF) & (glows == 0)) {
                sceneSpawnForMaskedPlayers(scene, D_auto_802D5B0A[entry->extraModel], &unit->matrix, 2, 0, mask);
            }
            sceneQueueModelPartsMasked(scene, D_auto_802D5A64, &unit->matrix, layer, unit->leftTreadOffset >> 4, mask, source, count, override);
            sceneQueueModelPartsMasked(scene, D_auto_802D5A66, &unit->matrix, layer, unit->rightTreadOffset >> 4, mask, source, count, override);
            sceneQueueModelPartsMasked(scene, D_auto_802D5A62, &unit->matrix, layer, frame, mask, source, count, override);
            {
                s32 fired = unit->mainWeapon.firedTick;
                s32 delay = D_80125EC0[unit->mainWeapon.kind];

                if (D_801B4AA8 < fired + delay) {
                    f32 recoil[4][4] = MATRIX_IDENTITY;
                    ViewMatrix barrel;

                    recoil[3][2] = (fired + delay - D_801B4AA8) * -10.0f / delay;
                    barrel.fixed = NULL;
                    matrixMultiply4x4(recoil, unit->matrix.matrix, barrel.matrix);
                    if (unit->mainWeapon.barrel & 1) {
                        sceneQueueModelPartsMasked(scene, D_auto_802D5A68, &unit->matrix, layer, frame, mask, source, count, override);
                        sceneQueueModelPartsMasked(scene, D_auto_802D5A6A, &barrel, layer, frame, mask, source, count, override);
                    } else {
                        sceneQueueModelPartsMasked(scene, D_auto_802D5A6A, &unit->matrix, layer, frame, mask, source, count, override);
                        sceneQueueModelPartsMasked(scene, D_auto_802D5A68, &barrel, layer, frame, mask, source, count, override);
                    }
                } else {
                    sceneQueueModelPartsMasked(scene, D_auto_802D5A68, &unit->matrix, layer, frame, mask, source, count, override);
                    sceneQueueModelPartsMasked(scene, D_auto_802D5A6A, &unit->matrix, layer, frame, mask, source, count, override);
                }
            }
        } else if (unit->health > 0) {
            if ((entry->extraModel != 0xFF) & (glows == 0)) {
                sceneSpawnForMaskedPlayers(scene, D_auto_802D5B5A[entry->extraModel], &unit->matrix, 2, 0, mask);
            }
            sceneQueueModelPartsMasked(scene, D_auto_802D5A64, &unit->matrix, layer, unit->leftTreadOffset >> 4, mask, source, count, override);
            sceneQueueModelPartsMasked(scene, D_auto_802D5A66, &unit->matrix, layer, unit->rightTreadOffset >> 4, mask, source, count, override);
            sceneQueueModelPartsMasked(scene, D_auto_802D5A72, &unit->matrix, layer, frame, mask, source, count, override);
            sceneQueueModelPartsMasked(scene, D_auto_802D5A74, &unit->matrix, layer, frame, mask, source, count, override);
            sceneQueueModelPartsMasked(scene, D_auto_802D5A6C, &unit->matrix, layer, frame, mask, source, count, override);
        }
        break;
    case 2:
        if (!glows) {
            Vec3f bar;

            sceneSpawnForMaskedPlayers(scene, D_auto_802D5AD8, &unit->matrix, 5, 0, mask);
            pointBeside(&bar, unit->position, 0.0f, 100.0f, 0.0f);
            if (gameStateModeIs3To6() && unit->player && (unit->flags & 4)) {
                sceneQueueBillboardParts(scene, D_auto_802D5AF2, &bar, 1.0f, 1.0f, 0, NULL, 0, 0, mask);
                sceneQueueBillboardParts(scene, D_auto_802D5AF4, &bar, (f32)unit->health / (f32)unit->maxHealth, 1.0f, 0, NULL, 0, 0, mask);
            }
        }
        if (unit->health > unit->maxHealth / 2) {
            u8 hull;

            if ((entry->extraModel != 0xFF) & (glows == 0)) {
                sceneSpawnForMaskedPlayers(scene, D_auto_802D5B1E[entry->extraModel], &unit->savedMatrix, 2, 0, mask);
            }
            sceneQueueModelPartsMasked(scene, D_auto_802D5A82, &unit->savedMatrix, layer, frame, mask, source, count, override);
            hull = unitHullMask(unit, player, mask);
            sceneQueueModelPartsMasked(scene, D_auto_802D5A7E, &unit->matrix, layer, unit->leftTreadOffset >> 4, hull, source, count, override);
            sceneQueueModelPartsMasked(scene, D_auto_802D5A80, &unit->matrix, layer, unit->rightTreadOffset >> 4, hull, source, count, override);
            sceneQueueModelPartsMasked(scene, D_auto_802D5A84, &unit->matrix, layer, frame, hull, source, count, override);
        } else if (unit->health > 0) {
            u8 hull;

            sceneQueueModelPartsMasked(scene, D_auto_802D5A8A, &unit->savedMatrix, layer, frame, mask, source, count, override);
            hull = unitHullMask(unit, player, mask);
            sceneQueueModelPartsMasked(scene, D_auto_802D5A86, &unit->matrix, layer, unit->leftTreadOffset >> 4, hull, source, count, override);
            sceneQueueModelPartsMasked(scene, D_auto_802D5A88, &unit->matrix, layer, unit->rightTreadOffset >> 4, hull, source, count, override);
            sceneQueueModelPartsMasked(scene, D_auto_802D5A8C, &unit->matrix, layer, frame, hull, source, count, override);
        }
        break;
    default:
        if (!glows) {
            sceneSpawnForMaskedPlayers(scene, D_auto_802D5AD4, &unit->matrix, 5, 0, mask);
        }
        if (unit->health > unit->maxHealth / 2) {
            if ((entry->extraModel != 0xFF) & (glows == 0)) {
                sceneSpawnForMaskedPlayers(scene, D_auto_802D5B32[entry->extraModel], &unit->savedMatrix, 2, 0, mask);
                sceneSpawnForMaskedPlayers(scene, D_auto_802D5AF6[entry->extraModel], &unit->matrix, 2, 0, mask);
            }
            sceneQueueModelPartsMasked(scene, D_auto_802D5A46[0], &unit->matrix, layer, unit->leftTreadOffset >> 4, mask, source, count, override);
            sceneQueueModelPartsMasked(scene, D_auto_802D5A48, &unit->matrix, layer, unit->rightTreadOffset >> 4, mask, source, count, override);
            sceneQueueModelPartsMasked(scene, D_auto_802D5A4A, &unit->savedMatrix, layer, frame, mask, source, count, override);
            sceneQueueModelPartsMasked(scene, D_auto_802D5A4C, &unit->matrix, layer, frame, mask, source, count, override);
        } else if (unit->health > 0) {
            if ((entry->extraModel != 0xFF) & (glows == 0)) {
                sceneSpawnForMaskedPlayers(scene, D_auto_802D5B82[entry->extraModel], &unit->savedMatrix, 2, 0, mask);
                sceneSpawnForMaskedPlayers(scene, D_auto_802D5B46[entry->extraModel], &unit->matrix, 2, 0, mask);
            }
            sceneQueueModelPartsMasked(scene, D_auto_802D5A46[0], &unit->matrix, layer, unit->leftTreadOffset >> 4, mask, source, count, override);
            sceneQueueModelPartsMasked(scene, D_auto_802D5A48, &unit->matrix, layer, unit->rightTreadOffset >> 4, mask, source, count, override);
            sceneQueueModelPartsMasked(scene, D_auto_802D5A56, &unit->savedMatrix, layer, frame, mask, source, count, override);
            sceneQueueModelPartsMasked(scene, D_auto_802D5A58, &unit->matrix, layer, frame, mask, source, count, override);
        }
        if (value80137900Get()) {
            sceneSpawnForMaskedPlayers(scene, D_auto_802D5B9A, &unit->savedMatrix, 1, 0, mask);
            sceneSpawnForMaskedPlayers(scene, D_auto_802D5B98, &unit->matrix, 1, 0, mask);
        }
        break;
    }
}
#else
INCLUDE_ASM("span_1000", unitQueueDrawParts);
#endif
