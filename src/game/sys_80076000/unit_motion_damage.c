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


void unitPlayHitSound(CombatUnit *unit, s32 sound) {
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

typedef struct DriveInput {
    f32 drive;
    f32 turn;
    f32 turretTurn;
    u8 fireMain;
    u8 mainPressed;
    u8 fireSpecial;
    u8 specialPressed;
    u8 leaveRail;
    u8 holdHull;
} DriveInput;

#define ANGLE_UNITS(degrees) ((u16)(u32)((degrees) * 182.04445f))

s32 unitUpdateDriveAuto(void *self, f32 *rawInput) {
    CombatUnit *unit = self;
    DriveInput *input = (DriveInput *)rawInput;
    SegmentHit hits[35];
    HitReport probe;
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
    SegmentHit *hit;
    QueryCallback callback;
    s32 *defaults;
    s32 pending;

    collided = 0;
    event = 0;
    if (unit->hitSoundTicks != 0) {
        unit->hitSoundTicks--;
    }
    if (unit->visible == 0) {
        return 0;
    }
    if (unit->hitGlow > 0) {
        unit->hitGlow -= 0x20;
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

    if (input->leaveRail != 0 && !unitIsState2(unit) && *(s32 *)gameGetCurrentState() != 7) {
        if (unit->derailTick == 0) {
            unit->derailTick = D_801B4AA8;
        } else if (unit->derailTick + 0x3C < D_801B4AA8) {
            if (*((u8 *)playerGetRecord(unit->player) + 0x204) == 0) {
                unit->hullHeading = unit->turretHeading;
            }
            unit->flags &= 0xFFFB;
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

    maxSpeed = (f32)(D_801257B0 * 0.15);
    if (1.0f < maxSpeed) {
        maxSpeed = 1.0f;
    }
    if (maxSpeed < 0.1f) {
        maxSpeed = 0.1f;
    }
    unit->turretHeading -= (-input->turretTurn * 100.0f) * unit->turnRate * maxSpeed * 1.98f;
    unit->driveReset = 0;

    speedCap = 1.0f;
    if (*(s32 *)gameGetCurrentState() == 7) {
        speedCap = 1.4f;
    }
    stepLimit = speedCap * 26.5f;
    delta = ((-stepLimit * input->turn) / 100.0f - unit->railVelocity) / (4.0f / speedCap);
    whine = speedCap * 8.06f;
    if (whine < delta) {
        delta = whine;
    } else if (delta < -whine) {
        delta = -whine;
    }
    unit->railVelocity += delta;
    if (stepLimit < unit->railVelocity) {
        unit->railVelocity = stepLimit;
    }
    if (unit->railVelocity < -stepLimit) {
        unit->railVelocity = -stepLimit;
    }

    prevPos = unit->railPos;
    unit->railPos = prevPos + unit->railVelocity;
    if (unit->railPos < 0.0f) {
        if (unit->railVelocity < -15.9) {
            soundSetVolumeByNearestPlayer(0x17, unit->position[0], unit->position[2]);
        }
        unit->railVelocity = -unit->railVelocity / 0.82f;
        unit->railPos = 0.0f;
    }
    if (unit->railLength < unit->railPos) {
        if (15.9 < unit->railVelocity) {
            soundSetVolumeByNearestPlayer(0x17, unit->position[0], unit->position[2]);
        }
        unit->railVelocity = -unit->railVelocity / 0.82f;
        unit->railPos = unit->railLength;
    }

    savedX = unit->position[0];
    savedZ = unit->position[2];
    unit->position[0] = unit->railZ + unit->railDirZ * unit->railPos;
    unit->position[1] = 0.0f;
    unit->position[2] = unit->railX + unit->railDirX * unit->railPos;
    spatialSampleMotionAt(unit->record, (s32)unit->position[0], (s32)unit->position[2], ANGLE_UNITS(unit->hullHeading));

    if (spatialBodyCollidesAny(unit->record, (struct SegmentHit *)hits, &hitCount) != 0) {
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
                    if (unit->hitSoundTicks == 0 && unit->speed > 0.3) {
                        if (unitIsState1(unit)) {
                            pending = soundPlayEffectSlot(0x11, 0);
                            if (unit->speed < 0.5f) {
                                soundSetVolume(pending, (s16)(s32)((unit->speed + unit->speed) * 28672.0f));
                            }
                            unit->hitSoundTicks = 0x20;
                        }
                    }
                } else {
                    hitAngle = angleFromRadiansLookup(unit->railDirX);
                    if (unit->railDirZ < 0.0f) {
                        hitAngle = -hitAngle;
                    }
                    if (!(0.0f <= unit->railVelocity)) {
                        hitAngle += 0x8000;
                    }
                    probe.heading = hitAngle;
                    probe.position.x = hit->x;
                    probe.position.z = hit->z;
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
                        f32 a = unit->motion.velX;
                        f32 b = unit->motion.velZ;
                        if (a < 0.0f) {
                            a = -a;
                        }
                        if (0.1f < a) {
                            unit->pitchVelocity -= 1.2f;
                        } else {
                            if (b < 0.0f) {
                                b = -b;
                            }
                            if (0.1f < b) {
                                unit->pitchVelocity -= 1.2f;
                            }
                        }
                        break;
                    }
                    case 5:
                        unit->pitchVelocity = (f32)(unit->pitchVelocity - 6.0);
                        break;
                    }
                }
                unit->railVelocity = 0.0f;
            }
        }
    }

    if (collided) {
        unit->position[0] = savedX;
        unit->railPos = prevPos;
        unit->position[2] = savedZ;
        spatialSampleMotionAt(unit->record, (s32)unit->position[0], (s32)unit->position[2], ANGLE_UNITS(unit->hullHeading));
        ((void (*)(CombatUnit *, s32))unitHandlerEmptyA)(unit, event);
        unit->railVelocity = 0.0f;
    }

    unitUpdateShake(unit);
    matrixIdentity(m1);
    matrixIdentity(m2);
    matrixRotateZByAngle((void *)m2, (void *)m1, ANGLE_UNITS(unit->tiltRoll));
    matrixRotateXByAngle(m1, m2, ANGLE_UNITS(unit->tiltPitch));
    matrixRotateYByAngle(m2, m1, ANGLE_UNITS(unit->hullHeading));
    matrixIdentity(m3);
    vec3CopyToUnk30(m3, unit->position);
    matrixMultiply4x4(m1, m3, (f32 (*)[4])&unit->matrix);

    matrixIdentity(m1);
    matrixIdentity(m2);
    matrixRotateZByAngle((void *)m2, (void *)m1, ANGLE_UNITS(unit->tiltRoll));
    matrixRotateXByAngle(m1, m2, ANGLE_UNITS(unit->tiltPitch));
    matrixRotateYByAngle(m2, m1, ANGLE_UNITS(unit->turretHeading));
    matrixIdentity(m3);
    vec3CopyToUnk30(m3, unit->position);
    matrixMultiply4x4(m1, m3, (f32 (*)[4])&unit->savedMatrix);

    if (input->fireMain) {
        unitFireWeapon(unit, &unit->mainWeapon, input->mainPressed, 0);
    }
    if (input->fireSpecial) {
        unitFireWeapon(unit, &unit->specialWeapon, input->specialPressed, 0);
    }

    if (unit->primary != 0 && (D_80135834 == 0 || unitIsState1(unit))) {
        f32 speed = unit->railVelocity;

        if (speed < 0.0f) {
            volume = -speed / 21.2f;
        } else {
            volume = speed / 21.2f;
        }
        if (volume > 1.0) {
            volume = 1.0f;
        }
        if (volume > 0.1) {
            if (unit->moveSound == -1) {
                unit->moveSound = soundPlayEffectSlot(0x18, 1);
            }
            soundSetPitch(unit->moveSound, volume + 0.8f);
            soundSetVolume(unit->moveSound, (s16)(s32)(volume * 28672.0f));
        } else if (unit->moveSound != -1) {
            soundStopSlot(unit->moveSound);
            unit->moveSound = -1;
        }
    } else if (unit->moveSound != -1) {
        soundStopSlot(unit->moveSound);
        unit->moveSound = -1;
    }

    if (unit->shield != 0) {
        if (((s32 *)unit->shield)[1] != unit->shieldSerial) {
            unit->shield = 0;
        } else {
            s32 probeMotion = unit->record;

            callback = D_802C3804[((s32 *)unit->shield)[2]].callback;
            if (callback != 0) {
                callback((struct QueryResult *)unit->shield, unit->effect, 5, &probeMotion, 0);
            }
        }
    }

    if (!(unit->flags & 4)) {
        if (unit->moveSound != -1) {
            soundStopSlot(unit->moveSound);
            unit->moveSound = -1;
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
    SegmentHit hits[32];
    HitReport probe;
    HitReport contactProbe;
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
    SegmentHit *hit;
    QueryCallback callback;
    s32 *defaults;
    u8 *snapshot;
    ButtonState *buttons;
    PlayerRecord *record;

    if (input->drive > 200.0f) {
        input->drive = 200.0f;
    }
    if (input->drive < -200.0f) {
        input->drive = -200.0f;
    }

    if (unit->teleportTick != 0) {
        if (unit->teleportTick == D_801B4AA0 - 0x1E) {
            unit->teleportTick = 0;
        } else if (unit->teleportTick == D_801B4AA0 - 0xF) {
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
                unit->teleportTick = 0;
            }
        }
    }

    if (unit->hitSoundTicks != 0) {
        unit->hitSoundTicks--;
    }
    if (unit->hitGlow > 0) {
        unit->hitGlow -= 0x20;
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
    if (unit->visible == 0) {
        return 0;
    }

    unit->weaponReady[0] = 0;
    unit->weaponReady[1] = 0;
    if (unit->mainWeapon.firedTick + D_80125EC0[unit->mainWeapon.kind] < D_801B4AA8) {
        unit->weaponReady[0] = 1;
    }
    if (unit->specialWeapon.firedTick + D_80125EC0[unit->specialWeapon.kind] < D_801B4AA8) {
        unit->weaponReady[1] = 1;
    }

    maxSpeed = (f32)(D_801257B0 * 0.15);
    if (0.9f < maxSpeed) {
        maxSpeed = 0.9f;
    }
    if (maxSpeed < 0.1f) {
        maxSpeed = 0.1f;
    }

    unit->driveReset = 0;
    unit->leftTreadOffset += unit->leftTreadSpeed;
    unit->rightTreadOffset += unit->rightTreadSpeed;
    UNIT_F32(unit, 0x3A4) = UNIT_F32(unit, 0x3A8);
    UNIT_S32(unit, 0x39C) = UNIT_S32(unit, 0x3AC);
    UNIT_S32(unit, 0x3A0) = UNIT_S32(unit, 0x3B0);
    UNIT_S32(unit, 0x3A8) = 0;
    UNIT_S32(unit, 0x3AC) = 0;
    UNIT_S32(unit, 0x3B0) = 0;
    if (UNIT_F32(unit, 0x38C) < 5.0f && UNIT_F32(unit, 0x390) < 5.0f) {
        input->turn = (f32)(input->turn * 1.5);
    }

    savedHeading = unit->turretHeading;
    savedAim = unit->hullHeading;

    if (mode == 1) {
        unit->turretHeading = savedHeading - input->turn * unit->turnRate * maxSpeed;
        while (360.0f < unit->turretHeading) {
            unit->turretHeading -= 360.0f;
        }
        while (unit->turretHeading < 0.0f) {
            unit->turretHeading += 360.0f;
        }
        if (unit->kind == 1) {
            unit->hullHeading = unit->turretHeading;
        }
        if (input->holdHull == 0) {
            f32 diff = unit->turretHeading - unit->hullHeading;
            f32 fraction;

            if (180.0f < diff) {
                diff -= 360.0f;
            }
            if (diff < -180.0f) {
                diff += 360.0f;
            }
            if (input->drive < 0.0f) {
                fraction = diff * diff / 200.0f * -input->drive / 80.0f;
            } else {
                fraction = diff * diff / 200.0f * input->drive / 80.0f;
            }
            if (4.0f < fraction) {
                fraction = 4.0f;
            }
            if (diff < 0.0f) {
                unit->hullHeading -= fraction;
            } else {
                unit->hullHeading += fraction;
            }
        }
    } else {
        if (mode == 2) {
            input->turn /= 2.0f;
        } else if (mode == 3) {
            input->turretTurn /= 2.0f;
        }
        turn = input->turn * unit->turnRate * maxSpeed;
        unit->hullHeading -= turn;
        unit->turretHeading -= turn;
        if (unit->kind != 1) {
            unit->turretHeading += input->turretTurn * unit->turnRate * maxSpeed;
        }
    }

    unit->leftTreadSpeed = (s32)(-input->drive / 2.0f + input->turn / 800.0f);
    unit->rightTreadSpeed = (s32)(-input->drive / 2.0f - input->turn / 800.0f);
    UNIT_F32(unit, 0x39C) += unit->thrust * input->drive * UNIT_F32(unit, 0x74);
    sx = UNIT_F32(unit, 0x38C) * UNIT_F32(unit, 0x74) + UNIT_F32(unit, 0x390) * UNIT_F32(unit, 0x7C);
    sz = UNIT_F32(unit, 0x38C) * UNIT_F32(unit, 0x7C) + UNIT_F32(unit, 0x390) * -UNIT_F32(unit, 0x74);
    UNIT_F32(unit, 0x3A0) += unit->thrust * input->drive * UNIT_F32(unit, 0x7C);
    D_802D8150 = sx;
    D_802D8154 = sz;
    UNIT_F32(unit, 0x39C) -= UNIT_F32(unit, 0x38C) * unit->drag;
    UNIT_F32(unit, 0x3A0) -= UNIT_F32(unit, 0x390) * unit->drag;

    k = unit->motion;
    correction = unit->hullHeading;
    k.heading = correction;
    unitIntegrateMotion(&k, maxSpeed);
    base = k.spin;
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
        snapshot = (u8 *)&D_803B8254 + unit->record * 40;
        for (i = 0; i < 0x12; i++) {
            motion[i] = snapshot[i];
        }
        for (;;) {
            blocked = 0;
            objectOut = 0;
            recordSetThree(motion, (s32)target[0], (s32)target[1], (u16)(u32)(k.heading * 182.04444444));
            if (spatialQueryBodyHit(unit->record, (void *)motion, unit->collisionMask, (s32 *)impact, &objectOut) & 0xFF) {
                blocked = 1;
                if (attempt == 1) {
                    base = 0.0f;
                    unit->hullHeading = savedAim;
                    correction = base;
                    if (mode != attempt) {
                        unit->turretHeading = savedHeading;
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
                blocked = spatialQuerySweep((void *)motion, unit->record, unit->collisionMask, sweep, &scratch, (s32)pos,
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
                probe.heading = unitHeadingFromMotionVector(unit, &k);
                probe.position.x = pos[1];
                probe.position.y = 0.0f;
                probe.position.z = pos[0];
                if (unit->kind == 1) {
                    probe.damage = 0xA;
                } else if (unit->kind == 0) {
                    probe.damage = 0x11;
                } else if (unit->kind == 2) {
                    probe.damage = 0x11;
                }
                probe.player = unit->player;
                probe.direct = !unitIsState2(unit);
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
            if (unit->speed > 0.2) {
                if ((u32)objectOut < 4) {
                    if (unit->hitSoundTicks == 0 && unit->speed > 0.3 && unitIsState1(unit)) {
                        pending = soundPlayEffectSlot(0x11, 0);
                        if (unit->speed < 0.5f) {
                            soundSetVolume(pending, (s16)(s32)((unit->speed + unit->speed) * 28672.0f));
                        }
                        unit->hitSoundTicks = 0x20;
                    }
                } else if (((s32 *)objectOut)[2] != 6) {
                    if (unit->hitSoundTicks == 0 && unit->speed > 0.3 && unitIsState1(unit)) {
                        s32 sound = 0x11;

                        if (((s32 *)objectOut)[2] == 0) {
                            sound = 0xF;
                        } else if (((s32 *)objectOut)[2] == 0x10) {
                            sound = 0x23;
                        }
                        pending = soundPlayEffectSlot(sound, 0);
                        if (unit->speed < 0.5f) {
                            soundSetVolume(pending, (s16)(s32)((unit->speed + unit->speed) * 28672.0f));
                        }
                        unit->hitSoundTicks = 0x20;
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
        unit->motion = k;
        unit->hullHeading = k.heading;
        unit->position[0] = UNIT_F32(unit, 0x384);
        unit->position[2] = UNIT_F32(unit, 0x388);
        unit->heading = unit->motion.heading;
        spatialSampleMotionAt(unit->record, (s32)unit->position[0], (s32)unit->position[2], ANGLE_UNITS(unit->hullHeading));
        correction -= k.heading;

settle:
        unit->turretHeading = unit->turretHeading - correction + base;
        if (unit->kind == 1) {
            unit->turretHeading = unit->hullHeading;
        }
        if (spatialBodyCollidesAny(unit->record, (struct SegmentHit *)hits, &hitCount) & 0xFF) {
            defaults = &D_80072498;
            contactReply[0] = defaults[0];
            contactReply[1] = defaults[1];
            contactReply[2] = defaults[2];
            contactReply[3] = defaults[3];
            for (i = 0, hit = hits; i < hitCount; i++, hit++) {
                if ((u32)hit->object < 4) {
                    continue;
                }
                contactProbe.heading = unitHeadingFromMotionVector(unit, &k);
                contactProbe.position.x = hit->x;
                contactProbe.position.z = hit->z;
                callback = D_802C3804[((s32 *)hit->object)[2]].callback;
                if (callback != 0) {
                    callback(hit->object, unit->effect, 0, &contactProbe, contactReply);
                }
                point[1] = contactProbe.position.x;
                point[0] = contactProbe.position.z;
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
                        unit->pitchVelocity -= 1.2f;
                    } else {
                        if (b < 0.0f) {
                            b = -b;
                        }
                        if (0.1f < b) {
                            unit->pitchVelocity -= 1.2f;
                        }
                    }
                    break;
                }
                case 5:
                    unit->pitchVelocity -= 6.0f;
                    break;
                case 8:
                    unitTakeDamage(unit, contactReply[1], contactReply[2], 0);
                    unit->pitchVelocity -= (f32)contactReply[1] * 0.2f;
                    break;
                case 9:
                    *(s32 *)((u8 *)playerGetRecord(unit->player) + 0x10) = 2;
                    break;
                case 10:
                    if (unit->teleportTick == 0) {
                        unit->teleportTick = D_801B4AA0;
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
        unit->speed = spin;
        if (100.0 < unit->speed) {
            unit->speed = 1.0f;
        } else {
            unit->speed = (f32)(unit->speed / 100.0);
        }
        if (unit->speed - UNIT_F32(unit, 0x4C0) > 0.1) {
            unit->flags |= 0x200;
        } else {
            unit->flags &= 0xFDFF;
        }
        UNIT_F32(unit, 0x4C0) = unit->speed;
    }

    unitUpdateShake(unit);
    matrixIdentity(m1);
    matrixIdentity(m2);
    matrixRotateZByAngle((void *)m2, (void *)m1, ANGLE_UNITS(unit->tiltRoll + UNIT_F32(unit, 0x3DC)));
    matrixRotateXByAngle(m1, m2, ANGLE_UNITS(unit->tiltPitch + UNIT_F32(unit, 0x3D8)));
    matrixRotateYByAngle(m2, m1, ANGLE_UNITS(unit->hullHeading));
    matrixIdentity(m3);
    unit->position[1] += UNIT_F32(unit, 0x3EC);
    vec3CopyToUnk30(m3, unit->position);
    unit->position[1] -= UNIT_F32(unit, 0x3EC);
    matrixMultiply4x4(m1, m3, (f32 (*)[4])&unit->matrix);

    matrixIdentity(m1);
    matrixIdentity(m2);
    matrixRotateZByAngle((void *)m2, (void *)m1, ANGLE_UNITS(unit->tiltRoll + UNIT_F32(unit, 0x3DC)));
    matrixRotateXByAngle(m1, m2, ANGLE_UNITS(unit->tiltPitch + UNIT_F32(unit, 0x3D8)));
    matrixRotateYByAngle(m2, m1, ANGLE_UNITS(unit->turretHeading));
    matrixIdentity(m3);
    unit->position[1] += UNIT_F32(unit, 0x3EC);
    vec3CopyToUnk30(m3, unit->position);
    unit->position[1] -= UNIT_F32(unit, 0x3EC);
    matrixMultiply4x4(m1, m3, (f32 (*)[4])&unit->savedMatrix);

    UNIT_S32(unit, 0x39C) = 0;
    UNIT_S32(unit, 0x3A0) = 0;
    UNIT_S32(unit, 0x3A4) = 0;
    if (D_80134E68 != 0) {
        if (input->fireMain != 0) {
            if (unit->specialWeapon.kind != 0) {
                unitFireWeapon(unit, &unit->specialWeapon, input->mainPressed, 0);
            } else {
                unitFireWeapon(unit, &unit->mainWeapon, input->mainPressed, 0);
            }
        }
    } else {
        if (input->fireMain != 0) {
            unitFireWeapon(unit, &unit->mainWeapon, input->mainPressed, 0);
        }
        if ((unit->flags & 0x2000) && (D_801B4AA0 & 3) == 0) {
            unitFireWeapon(unit, &unit->specialWeapon, 1, 1);
        }
        if (input->fireSpecial != 0 && !(unit->flags & 0x2000)) {
            if (input->specialPressed != 0) {
                buttons = controllerReadMirrored(unit->player);
                record = playerGetRecord(unit->player);
                if ((buttons->pressed & record->controlFlags[2]) != 0) {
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

    if (unit->primary != 0 && (D_80135834 == 0 || unitIsState1(unit))) {
        if (unit->engineSound == -1) {
            unit->engineSound = soundPlayEffectSlot(0x10, 1);
        }
        soundSetPitch(unit->engineSound, (unit->speed + 0.8f) * D_80125F94[unit->kind]);
        soundSetVolume(unit->engineSound, 0x3800);
        if (unit->speed > 0.5) {
            if (unit->moveSound == -1) {
                unit->moveSound = soundPlayEffectSlot(0x12, 1);
            }
            soundSetVolume(unit->moveSound, (s16)(s32)((unit->speed - 0.5f) * 2.0f * 28672.0f));
            soundSetPitch(unit->moveSound, D_80125F94[unit->kind]);
        } else if (unit->moveSound != -1) {
            soundStopSlot(unit->moveSound);
            unit->moveSound = -1;
        }
    }

    if (unit->shield != 0) {
        if (((s32 *)unit->shield)[1] != unit->shieldSerial) {
            unit->shield = 0;
        } else {
            probeMotion = unit->record;
            callback = D_802C3804[((s32 *)unit->shield)[2]].callback;
            if (callback != 0) {
                callback((struct QueryResult *)unit->shield, unit->effect, 5, &probeMotion, 0);
            }
        }
    }
    return 0;
}
#else
INCLUDE_ASM("span_1000", unitUpdateDriveAuto);
#endif

#ifdef NON_MATCHING
void unitHeadingDeltaWrapped(void *arg0, f32 arg1, f32 arg2, s32 arg3) {
    CombatUnit *arg0Record = arg0;
    f32 temp_f0;
    f32 temp_f22;
    f32 temp_f2;
    f32 temp_f2_2;
    f32 temp_f2_3;
    f32 temp_f4;
    f32 var_f20;
    s32 var_a0;
    s32 var_a0_2;

    temp_f2 = arg0Record->heading;
    var_f20 = ((f32) (arg3 & 0xFFFF) * 0.005493164f) - temp_f2;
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
    temp_f4 = arg0Record->heading * 182.04445f;
    temp_f22 = angleSin(var_a0 & 0xFFFF);
    if (!(2.1474836e+09f <= temp_f4)) {
        var_a0_2 = (s32) temp_f4;
    } else {
        var_a0_2 = (s32) (temp_f4 - 2.1474836e+09f) | 0x80000000;
    }
    temp_f2_3 = ((temp_f22 * (arg1 - arg0Record->position[0])) + (angleCos(var_a0_2 & 0xFFFF) * (arg2 - arg0Record->position[2]))) * 13.0f;
    temp_f0 = var_f20 * 0.0055555557f;
    arg0Record->leftTreadSpeed = (s8) (s32) (temp_f2_3 + temp_f0);
    arg0Record->rightTreadSpeed = (s8) (s32) (temp_f2_3 - temp_f0);
}

s32 soundSetPitch(s32, f32);
s32 demoEventValueForKind(u16);

void unitUpdateDriveDemo(CombatUnit *arg0, void *arg1) {
    s32 reply[4];
    HitReport report;
    f32 sp18[16], sp58[16], sp98[16];
    u8 spD8[384];
    s32 sp258;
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
        arg0->weaponReady[0] = 0;
        if ((arg0->mainWeapon.firedTick + D_80125EC0[arg0->mainWeapon.kind]) < D_801B4AA8) {
            arg0->weaponReady[0] = 1;
        }
        arg0->weaponReady[1] = 0;
        if ((arg0->specialWeapon.firedTick + D_80125EC0[arg0->specialWeapon.kind]) < D_801B4AA8) {
            arg0->weaponReady[1] = 1;
        }
        temp_f2 = arg0->heading;
        var_f20 = ((f32) (*(u16 *)((u8 *)(arg1) + 8)) * 0.005493164f) - temp_f2;
        temp_f24 = (*(f32 *)((u8 *)(arg1) + 0));
        temp_f26 = (*(f32 *)((u8 *)(arg1) + 4));
        if (var_f20 < -180.0f) {
            var_f20 += 360.0f;
        }
        if (180.0f < var_f20) {
            var_f20 -= 360.0f;
        }
        temp_f2_2 = temp_f2 * (65536.0f / 360.0f);
        if (2147483600.0f <= temp_f2_2) {
            var_a0 = (s32) (temp_f2_2 - 2147483600.0f) | 0x80000000;
        } else {
            var_a0 = (s32) temp_f2_2;
        }
        temp_f4 = arg0->heading * (65536.0f / 360.0f);
        temp_f22 = angleSin(var_a0 & 0xFFFF);
        if (!(2147483600.0f <= temp_f4)) {
            var_a0_2 = (s32) temp_f4;
        } else {
            var_a0_2 = (s32) (temp_f4 - 2147483600.0f) | 0x80000000;
        }
        temp_f2_3 = ((temp_f22 * (temp_f24 - arg0->position[0])) + (angleCos(var_a0_2 & 0xFFFF) * (temp_f26 - arg0->position[2]))) * 13.0f;
        temp_f0 = var_f20 * 0.0055555557f;
        arg0->leftTreadSpeed = (u8) (s32) (temp_f2_3 + temp_f0);
        arg0->rightTreadSpeed = (u8) (s32) (temp_f2_3 - temp_f0);
        arg0->leftTreadOffset += arg0->leftTreadSpeed;
        arg0->rightTreadOffset += arg0->rightTreadSpeed;
        arg0->position[0] = (*(f32 *)((u8 *)(arg1) + 0));
        arg0->position[2] = (*(f32 *)((u8 *)(arg1) + 4));
        arg0->heading = (f32) (*(u16 *)((u8 *)(arg1) + 8)) * 0.005493164f;
        temp_f2_4 = arg0->heading;
        temp_f8 = temp_f2_4 * (65536.0f / 360.0f);
        arg0->hullHeading = temp_f2_4;
        arg0->turretHeading = (f32) (*(u16 *)((u8 *)(arg1) + 0xA)) * 0.005493164f;
        if (2147483600.0f <= temp_f8) {
            var_a3 = (s32) (temp_f8 - 2147483600.0f) | 0x80000000;
        } else {
            var_a3 = (s32) temp_f8;
        }
        spatialSampleMotionAt(arg0->record, (s32) arg0->position[0], (s32) arg0->position[2], var_a3 & 0xFFFF);
        var_s0 = &spD8[0];
        if (spatialBodyCollidesAny(arg0->record, var_s0, &sp258) & 0xFF) {
            reply[0] = (*(u32 *)((u8 *)(&D_80072498) + 0));
            reply[1] = (*(s32 *)((u8 *)(&D_80072498) + 4));
            reply[2] = (*(s32 *)((u8 *)(&D_80072498) + 8));
            reply[3] = (*(s32 *)((u8 *)(&D_80072498) + 0xC));
            var_s2 = 0;
            if (sp258 > 0) {
                temp_f20 = 0.1f;
                do {
                    if ((u32) (*(u32 *)((u8 *)(var_s0) + 0)) >= 4U) {
                        if (arg0->matrix.matrix[2][0] < 0.0f) {
                            var_v0 = -angleFromRadiansLookup(arg0->matrix.matrix[2][2]);
                        } else {
                            var_v0 = angleFromRadiansLookup(arg0->matrix.matrix[2][2]);
                        }
                        report.heading = var_v0;
                        report.position.x = (*(f32 *)((u8 *)(var_s0) + 4));
                        report.position.z = (*(f32 *)((u8 *)(var_s0) + 0xC));
                        temp_v1 = (*(s32 *)((u8 *)((*(u32 *)((u8 *)(var_s0) + 0))) + 8));
                        if (D_802C3804[temp_v1].callback != NULL) {
                            D_802C3804[temp_v1].callback((QueryResult *) (*(u32 *)((u8 *)(var_s0) + 0)), arg0->effect, 0, &report, reply);
                        }
                        switch (reply[0]) {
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
                                arg0->pitchVelocity -= 1.2f;
                            }
                            break;
                        case 5:
                            arg0->pitchVelocity = (f32) ((f64) arg0->pitchVelocity - 6.0);
                            break;
                        case 3:
                            unitAwardKillPoints(arg0, reply[1], 1);
                            if (arg0->ammo[6] != 0) {
                                arg0->specialWeapon.kind = 0xA;
                                arg0->ammo[0xA] = 1;
                            }
                            break;
                        }
                    } else if ((arg0->hitSoundTicks == 0) && (0.3 < (f64) arg0->speed) && (unitIsState1(arg0) != 0)) {
                        temp_f2_5 = arg0->speed;
                        temp_a0 = soundPlayEffectSlot(0x11, 0);
                        if (temp_f2_5 < 0.5f) {
                            soundSetVolume(temp_a0, (s16) (s32) (2.0f * temp_f2_5 * 28672.0f));
                        }
                        arg0->hitSoundTicks = 0x20;
                    }
                    var_s2 += 1;
                    var_s0 += 0x18;
                } while (var_s2 < sp258);
            }
        }
        unitUpdateShake(arg0);
        matrixIdentity((f32 (*)[4]) &sp18[0]);
        matrixIdentity((f32 (*)[4]) &sp58[0]);
        temp_f2_6 = (arg0->tiltRoll) * (65536.0f / 360.0f);
        if (!(2147483600.0f <= temp_f2_6)) {
            var_a2 = (s32) temp_f2_6;
        } else {
            var_a2 = (s32) (temp_f2_6 - 2147483600.0f) | 0x80000000;
        }
        matrixRotateZByAngle((EffectMatrix16 *) &sp58[0], (EffectMatrix16 *) &sp18[0], var_a2 & 0xFFFF);
        temp_f2_7 = (arg0->tiltPitch) * (65536.0f / 360.0f);
        if (!(2147483600.0f <= temp_f2_7)) {
            var_a2_2 = (s32) temp_f2_7;
        } else {
            var_a2_2 = (s32) (temp_f2_7 - 2147483600.0f) | 0x80000000;
        }
        matrixRotateXByAngle((f32 (*)[4]) &sp18[0], (f32 (*)[4]) &sp58[0], var_a2_2 & 0xFFFF);
        temp_f2_8 = arg0->hullHeading * (65536.0f / 360.0f);
        if (!(2147483600.0f <= temp_f2_8)) {
            var_a2_3 = (s32) temp_f2_8;
        } else {
            var_a2_3 = (s32) (temp_f2_8 - 2147483600.0f) | 0x80000000;
        }
        matrixRotateYByAngle((f32 (*)[4]) &sp58[0], (f32 (*)[4]) &sp18[0], var_a2_3 & 0xFFFF);
        matrixIdentity((f32 (*)[4]) &sp98[0]);
        vec3CopyToUnk30(&sp98[0], arg0->position);
        matrixMultiply4x4((f32 (*)[4]) &sp18[0], (f32 (*)[4]) &sp98[0], (f32 (*)[4]) &arg0->matrix);
        matrixIdentity((f32 (*)[4]) &sp18[0]);
        matrixIdentity((f32 (*)[4]) &sp58[0]);
        temp_f2_9 = (arg0->tiltRoll) * (65536.0f / 360.0f);
        if (!(2147483600.0f <= temp_f2_9)) {
            var_a2_4 = (s32) temp_f2_9;
        } else {
            var_a2_4 = (s32) (temp_f2_9 - 2147483600.0f) | 0x80000000;
        }
        matrixRotateZByAngle((EffectMatrix16 *) &sp58[0], (EffectMatrix16 *) &sp18[0], var_a2_4 & 0xFFFF);
        temp_f2_10 = (arg0->tiltPitch) * (65536.0f / 360.0f);
        if (!(2147483600.0f <= temp_f2_10)) {
            var_a2_5 = (s32) temp_f2_10;
        } else {
            var_a2_5 = (s32) (temp_f2_10 - 2147483600.0f) | 0x80000000;
        }
        matrixRotateXByAngle((f32 (*)[4]) &sp18[0], (f32 (*)[4]) &sp58[0], var_a2_5 & 0xFFFF);
        temp_f2_11 = arg0->turretHeading * (65536.0f / 360.0f);
        if (!(2147483600.0f <= temp_f2_11)) {
            var_a2_6 = (s32) temp_f2_11;
        } else {
            var_a2_6 = (s32) (temp_f2_11 - 2147483600.0f) | 0x80000000;
        }
        matrixRotateYByAngle((f32 (*)[4]) &sp58[0], (f32 (*)[4]) &sp18[0], var_a2_6 & 0xFFFF);
        matrixIdentity((f32 (*)[4]) &sp98[0]);
        vec3CopyToUnk30(&sp98[0], arg0->position);
        matrixMultiply4x4((f32 (*)[4]) &sp18[0], (f32 (*)[4]) &sp98[0], (f32 (*)[4]) &arg0->savedMatrix);
        temp_v0 = demoEventValueForKind((*(u16 *)((u8 *)(arg0->effect) + 0x12)));
        if (temp_v0 & 0x80) {
            unitAwardKillPoints(arg0, temp_v0 & ~0x80, 0);
            if (arg0->ammo[6] != 0) {
                arg0->specialWeapon.kind = 0xA;
                arg0->ammo[0xA] = 1;
            }
        } else {
            temp_a1 = temp_v0 - 1;
            if (temp_a1 < 9U) {
                switch (temp_v0) {
                case 1:
                    var_a1 = &arg0->mainWeapon;
block_79:
                    unitFireWeapon(arg0, var_a1, 1, 1);
                    break;
                case 2:
                    var_a1 = &arg0->specialWeapon;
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
                    arg0->mainWeapon.kind = 3;
                    arg0->ammo[3] = 0x64;
                    break;
                case 7:
                    arg0->kind = 1;
                    arg0->mainWeapon.kind = 2;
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
            unitFireWeapon(arg0, &arg0->mainWeapon, 0, 0);
        }
        if ((*(u16 *)((u8 *)(arg0->effect) + 0x12)) == 0) {
            if (arg0->engineSound == -1) {
                arg0->engineSound = soundPlayEffectSlot(0x10, 1);
            }
            soundSetPitch(arg0->engineSound, arg0->speed + 0.8f);
            soundSetVolume(arg0->engineSound, 0x3800);
            if (0.5 < (f64) arg0->speed) {
                if (arg0->moveSound == -1) {
                    arg0->moveSound = soundPlayEffectSlot(0x12, 1);
                }
                soundSetVolume(arg0->moveSound, (s16) (s32) (2.0f * (arg0->speed - 0.5f) * 28672.0f));
                return;
            }
            temp_a0_2 = arg0->moveSound;
            if (temp_a0_2 != -1) {
                soundStopSlot(temp_a0_2);
                arg0->moveSound = -1;
            }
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
Scene *sceneGet(u32);
s32 sceneQueueBillboardParts(Scene *, s16, s32 *, f32, f32, s32, s32, s32, s32, s32);
#include "game/scene_resources.h"

void unitQueueDrawParts(void *member) {
    s32 sp48[2];
    f32 sp28[8];
    f32 sp50[3];
    s32 spE8;
    void *spF4;
    u32 spFC;
    s32 sp104;
    f32 *sp10C;
    s32 sp114;
    s32 sp11C;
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
    sp104 = 0;
    var_s5 = NULL;
    spF4 = tableEntry72Get(temp_a0);
    var_s6 = 0;
    var_s7 = NULL;
    spFC = (u32) temp_s1->soundClass;
    if ((*(u32 *)((u8 *)(member) + 0x450)) != D_801B4AA0) {
        (*(s32 *)((u8 *)(member) + 0x94)) = 0;
        (*(s32 *)((u8 *)(member) + 0x44C)) = 0;
        (*(u32 *)((u8 *)(member) + 0x450)) = (u32) D_801B4AA0;
    }
    sp28[1] = (*(f32 *)((u8 *)(member) + 0x24)) - D_80072884;
    sp28[0] = (*(f32 *)((u8 *)(member) + 0x2C)) - D_80072884;
    sp28[3] = (*(f32 *)((u8 *)(member) + 0x24)) - D_80072884;
    sp28[2] = (*(f32 *)((u8 *)(member) + 0x2C)) + D_80072884;
    sp28[5] = (*(f32 *)((u8 *)(member) + 0x24)) + D_80072884;
    sp28[4] = (*(f32 *)((u8 *)(member) + 0x2C)) + D_80072884;
    sp28[7] = (*(f32 *)((u8 *)(member) + 0x24)) + D_80072884;
    sp28[6] = (*(f32 *)((u8 *)(member) + 0x2C)) - D_80072884;
    temp_v0 = sceneGet(D_801B4AA0);
    var_fp = sceneQuadVisibleMask(temp_v0, &sp28[0]);
    (*(s8 *)((u8 *)(member) + 0x370)) = var_fp;
    if (((*(s32 *)((u8 *)(member) + 0xC)) != 0) && (((*(void **)((u8 *)(member) + 0x98)) == NULL) || ((*(s32 *)((u8 *)(member) + 0x10)) != 0))) {
        sp104 = 1;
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
            sp50[0] = var_f0;
            sp50[1] = (*(f32 *)((u8 *)(member) + 0x28)) + var_f2;
            sp50[2] = (*(f32 *)((u8 *)(member) + 0x2C)) + 0.0f;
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
            sp10C = &transform[0];
            sp114 = var_fp & ~(1 << (*(u8 *)((u8 *)(member) + 4))) & 0xFF;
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
                    targetSetRotationBasis(sp10C, sp50[0], sp50[1], sp50[2], (u16) (((D_801B4AA0 % 30) * 0x888) & 0xFFFF));
                    sceneSpawnForMaskedPlayers(temp_v0, (s32) D_auto_802D5A60, sp10C, 0, 0, (u8) sp114);
                } else {
                    sceneQueueBillboardParts(temp_v0, D_auto_802D5AAC, sp50, temp_f20, temp_f20, 0, 0, 0, 0, sp114);
                }
                sp50[2] = (f32) ((f64) sp50[2] + D_auto_80072898);
                var_s0 = (*(void **)((u8 *)(var_s0) + 0x2C));
            } while (var_s0 != NULL);
        }
    }
    if (sp104 != 0) {
        if ((*(s32 *)((u8 *)(member) + 8)) != 0) {
            sp48[0] = 0xFA000000;
            sp48[1] = (temp_s1->red << 0x18) | (temp_s1->green << 0x10) | (temp_s1->blue << 8) | (*(u8 *)((u8 *)(member) + 0xB));
            goto block_28;
        }
        temp_s0 = (*(u8 *)((u8 *)(member) + 4));
        if ((s32) temp_s0 < gameModeGet()) {
            sp48[0] = 0xFA000000;
            sp48[1] = (temp_s1->red << 0x18) | (temp_s1->green << 0x10) | (temp_s1->blue << 8) | 0x18;
            var_fp = 1 << (*(u8 *)((u8 *)(member) + 4));
block_28:
            var_s5 = sp48[0];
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
            if (sp104 == 0) {
                sceneSpawnForMaskedPlayers(temp_v0, (s32) D_auto_802D5AD6, member + 0x54, 5, 0, (u8) (var_fp & 0xFF));
            }
            temp_a0_3 = (*(s32 *)((u8 *)(member) + 0x1C));
            if (((s32) (*(s32 *)((u8 *)(member) + 0x20)) / 2) < temp_a0_3) {
                temp_a1 = (*(u8 *)((u8 *)(spF4) + 0x3D));
                if ((temp_a1 != 0xFF) & (sp104 == 0)) {
                    sceneSpawnForMaskedPlayers(temp_v0, (s32) *(&D_auto_802D5B0A + temp_a1), member + 0x54, 2, 0, (u8) (var_fp & 0xFF));
                }
                var_s1 = member + 0x54;
                var_s0_2 = var_fp & 0xFF;
                sceneQueueModelPartsMasked(temp_v0, D_auto_802D5A64, var_s1, var_s4, (u8) (*(u8 *)((u8 *)(member) + 0x406)) >> 4, var_s0_2, var_s5, var_s6, var_s7);
                sceneQueueModelPartsMasked(temp_v0, D_auto_802D5A66, var_s1, var_s4, (u8) (*(u8 *)((u8 *)(member) + 0x407)) >> 4, var_s0_2, var_s5, var_s6, var_s7);
                sceneQueueModelPartsMasked(temp_v0, D_auto_802D5A62, var_s1, var_s4, spFC, var_s0_2, var_s5, var_s6, var_s7);
                temp_t1 = (*(s32 *)((u8 *)(member) + 0x46C));
                temp_t0 = D_80125EC0[(*(s32 *)((u8 *)(member) + 0x468))];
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
                    spE8 = 0;
                    transform[14] = ((f32) ((temp_t1 + temp_t0) - D_801B4AA8) * D_auto_800728A0) / (f32) temp_t0;
                    matrixMultiply4x4((f32 (*)[4]) &transform[0], temp_s0_2, var_s1);
                    if ((*(u8 *)((u8 *)(member) + 0x470)) & 1) {
                        var_s0_2 = var_fp & 0xFF;
                        sceneQueueModelPartsMasked(temp_v0, D_auto_802D5A68, temp_s0_2, var_s4, spFC, var_s0_2, var_s5, var_s6, var_s7);
                        var_a1 = D_auto_802D5A6A;
                    } else {
                        var_s0_2 = var_fp & 0xFF;
                        sceneQueueModelPartsMasked(temp_v0, D_auto_802D5A6A, temp_s0_2, var_s4, spFC, var_s0_2, var_s5, var_s6, var_s7);
                        var_a1 = D_auto_802D5A68;
                    }
                } else {
                    sceneQueueModelPartsMasked(temp_v0, D_auto_802D5A68, var_s1, var_s4, spFC, var_s0_2, var_s5, var_s6, var_s7);
                    var_a1 = D_auto_802D5A6A;
                }
                goto block_69;
            }
            if (temp_a0_3 > 0) {
                temp_a1_2 = (*(u8 *)((u8 *)(spF4) + 0x3D));
                if ((temp_a1_2 != 0xFF) & (sp104 == 0)) {
                    sceneSpawnForMaskedPlayers(temp_v0, (s32) *(&D_auto_802D5B5A + temp_a1_2), member + 0x54, 2, 0, (u8) (var_fp & 0xFF));
                }
                var_s1 = member + 0x54;
                var_s0_2 = var_fp & 0xFF;
                sceneQueueModelPartsMasked(temp_v0, D_auto_802D5A64, var_s1, var_s4, (u8) (*(u8 *)((u8 *)(member) + 0x406)) >> 4, var_s0_2, var_s5, var_s6, var_s7);
                sceneQueueModelPartsMasked(temp_v0, D_auto_802D5A66, var_s1, var_s4, (u8) (*(u8 *)((u8 *)(member) + 0x407)) >> 4, var_s0_2, var_s5, var_s6, var_s7);
                sceneQueueModelPartsMasked(temp_v0, D_auto_802D5A72, var_s1, var_s4, spFC, var_s0_2, var_s5, var_s6, var_s7);
                sceneQueueModelPartsMasked(temp_v0, D_auto_802D5A74, var_s1, var_s4, spFC, var_s0_2, var_s5, var_s6, var_s7);
                var_a1 = D_auto_802D5A6C;
block_69:
                sceneQueueModelPartsMasked(temp_v0, var_a1, var_s1, var_s4, spFC, var_s0_2, var_s5, var_s6, var_s7);
                return;
            }
            return;
        case 2:
            if (sp104 == 0) {
                temp_t3 = var_fp & 0xFF;
                sp11C = temp_t3;
                sceneSpawnForMaskedPlayers(temp_v0, (s32) D_auto_802D5AD8, member + 0x54, 5, 0, (u8) temp_t3);
                transform[0] = (*(f32 *)((u8 *)(member) + 0x24)) + 0.0f;
                transform[1] = (*(f32 *)((u8 *)(member) + 0x28)) + D_auto_800728A4;
                transform[2] = (*(f32 *)((u8 *)(member) + 0x2C)) + 0.0f;
                if ((gameStateModeIs3To6() != 0) && ((*(u8 *)((u8 *)(member) + 4)) != 0) && ((*(u16 *)((u8 *)(member) + 0x14)) & 4)) {
                    temp_f20_2 = D_auto_800728A8;
                    sceneQueueBillboardParts(temp_v0, D_auto_802D5AF2, (s32 *) &transform[0], temp_f20_2, temp_f20_2, 0, 0, 0, 0, sp11C);
                    sceneQueueBillboardParts(temp_v0, D_auto_802D5AF4, (s32 *) &transform[0], (f32) (*(s32 *)((u8 *)(member) + 0x1C)) / (f32) (*(s32 *)((u8 *)(member) + 0x20)), temp_f20_2, 0, 0, 0, 0, sp11C);
                }
            }
            temp_a0_4 = (*(s32 *)((u8 *)(member) + 0x1C));
            if (((s32) (*(s32 *)((u8 *)(member) + 0x20)) / 2) < temp_a0_4) {
                temp_a1_3 = (*(u8 *)((u8 *)(spF4) + 0x3D));
                if ((temp_a1_3 != 0xFF) & (sp104 == 0)) {
                    sceneSpawnForMaskedPlayers(temp_v0, (s32) *(&D_auto_802D5B1E + temp_a1_3), member + 0x40C, 2, 0, (u8) (var_fp & 0xFF));
                }
                sceneQueueModelPartsMasked(temp_v0, D_auto_802D5A82, member + 0x40C, var_s4, spFC, var_fp & 0xFF, var_s5, var_s6, var_s7);
                var_s0_3 = var_fp;
                if (temp_s1->cameraEffect == (*(s32 *)((u8 *)(member) + 0x504))) {
                    if ((temp_s1->cameraAttached != 0) && (temp_s1->soundMode == 0)) {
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
                sceneQueueModelPartsMasked(temp_v0, D_auto_802D5A8A, member + 0x40C, var_s4, spFC, var_fp & 0xFF, var_s5, var_s6, var_s7);
                var_s0_4 = var_fp;
                if (temp_s1->cameraEffect == (*(s32 *)((u8 *)(member) + 0x504))) {
                    if ((temp_s1->cameraAttached != 0) && (temp_s1->soundMode == 0)) {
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
            if (sp104 == 0) {
                sceneSpawnForMaskedPlayers(temp_v0, (s32) D_auto_802D5AD4, member + 0x54, 5, 0, (u8) (var_fp & 0xFF));
            }
            temp_a0_5 = (*(s32 *)((u8 *)(member) + 0x1C));
            if (((s32) (*(s32 *)((u8 *)(member) + 0x20)) / 2) < temp_a0_5) {
                temp_a1_4 = (*(u8 *)((u8 *)(spF4) + 0x3D));
                if ((temp_a1_4 != 0xFF) & (sp104 == 0)) {
                    temp_s0_3 = var_fp & 0xFF;
                    sceneSpawnForMaskedPlayers(temp_v0, (s32) *(&D_auto_802D5B32 + temp_a1_4), member + 0x40C, 2, 0, (u8) temp_s0_3);
                    sceneSpawnForMaskedPlayers(temp_v0, (s32) *(&D_auto_802D5AF6 + ((*(u8 *)((u8 *)(spF4) + 0x3D)) * 2)), member + 0x54, 2, 0, (u8) temp_s0_3);
                }
                var_s1_2 = member + 0x54;
                var_s0_5 = var_fp & 0xFF;
                sceneQueueModelPartsMasked(temp_v0, D_auto_802D5A46, var_s1_2, var_s4, (u8) (*(u8 *)((u8 *)(member) + 0x406)) >> 4, var_s0_5, var_s5, var_s6, var_s7);
                sceneQueueModelPartsMasked(temp_v0, D_auto_802D5A48, var_s1_2, var_s4, (u8) (*(u8 *)((u8 *)(member) + 0x407)) >> 4, var_s0_5, var_s5, var_s6, var_s7);
                sceneQueueModelPartsMasked(temp_v0, D_auto_802D5A4A, member + 0x40C, var_s4, spFC, var_s0_5, var_s5, var_s6, var_s7);
                var_a1_2 = D_auto_802D5A4C;
                goto block_80;
            }
            if (temp_a0_5 > 0) {
                temp_a1_5 = (*(u8 *)((u8 *)(spF4) + 0x3D));
                if ((temp_a1_5 != 0xFF) & (sp104 == 0)) {
                    temp_s0_4 = var_fp & 0xFF;
                    sceneSpawnForMaskedPlayers(temp_v0, (s32) *(&D_auto_802D5B82 + temp_a1_5), member + 0x40C, 2, 0, (u8) temp_s0_4);
                    sceneSpawnForMaskedPlayers(temp_v0, (s32) *(&D_auto_802D5B46 + ((*(u8 *)((u8 *)(spF4) + 0x3D)) * 2)), member + 0x54, 2, 0, (u8) temp_s0_4);
                }
                var_s1_2 = member + 0x54;
                var_s0_5 = var_fp & 0xFF;
                sceneQueueModelPartsMasked(temp_v0, D_auto_802D5A46, var_s1_2, var_s4, (u8) (*(u8 *)((u8 *)(member) + 0x406)) >> 4, var_s0_5, var_s5, var_s6, var_s7);
                sceneQueueModelPartsMasked(temp_v0, D_auto_802D5A48, var_s1_2, var_s4, (u8) (*(u8 *)((u8 *)(member) + 0x407)) >> 4, var_s0_5, var_s5, var_s6, var_s7);
                sceneQueueModelPartsMasked(temp_v0, D_auto_802D5A56, member + 0x40C, var_s4, spFC, var_s0_5, var_s5, var_s6, var_s7);
                var_a1_2 = D_auto_802D5A58;
block_80:
                sceneQueueModelPartsMasked(temp_v0, var_a1_2, var_s1_2, var_s4, spFC, var_s0_5, var_s5, var_s6, var_s7);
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
