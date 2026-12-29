#include "game/unit_actions.h"
#include "game/scene_records.h"
#include "ultra64.h"
#include "game/sys_80076000.h"
#include "game/mapped_calls.h"
#include "game/mapped_data.h"
#include "shared/bt_externs.h"
#include "include_asm.h"

#include "game/vehicle_data.h"
#include "game/navigation_calls.h"
#include "game/object_calls.h"
#include "span_1000/code_8008f4ec.h"
#include "shared/bt_span_1000_code_80094704.h"
#include "shared/bt_span_1000_code_800e21e4.h"

#define ABS(x) ((x) < 0 ? -(x) : (x))

/* How a direction of a control preset is steered: by the buttons it names, not at all, or by an axis of the stick. */
enum { STEER_OFF = 0x100000, STEER_STICK_X = 0x200000, STEER_STICK_Y = 0x400000 };

/**
 * Reads one steering direction of a control preset.
 * @param pad what the controller holds
 * @param controls the words of the preset
 * @param index the word with the button for one way or a STEER_ value, before the word with the button for the other way
 * @return -80 to 80, and 0 within 3 of the middle of the stick
 */
static inline f32 unitReadSteering(ButtonState *pad, u32 *controls, s32 index) {
    f32 steering;
    u32 button = controls[index];

    switch (button) {
    case STEER_STICK_X:
        if (ABS(pad->stickX) > 3.0) {
            return pad->stickX;
        }
        return 0.0f;
    case STEER_STICK_Y:
        if (ABS(pad->stickY) > 3.0) {
            return pad->stickY;
        }
        return 0.0f;
    case STEER_OFF:
        return 0.0f;
    default:
        steering = 0.0f;
        if (pad->buttons & button) {
            steering = 80.0f;
        }
        if (pad->buttons & controls[index + 1]) {
            steering -= 80.0f;
        }
        return steering;
    }
}

/**
 * Drives a unit for one frame: by the demo that plays, by its AI, or by the controller of its player.
 * @param effect the effect of the unit
 * @param state gets 2 when the unit is gone
 */
void effectKind00Update(EffectKind00 *effect, s32 *state) {
    ButtonState idle;
    DriveCommand command;
    ButtonState *pad = &idle;
    u32 *controls;
    u8 locked;

    if (effect->unit->visible) {
        if (effect->fromPointTable) {
            unitUpdateDriveDemo(effect->unit, tableEntryOrNull8033B61C(effect->pointIndex));
        } else if (unitIsState2(effect->unit)) {
            aiComputeUnitInput(effect->unit, &command);
            if (effect->unit->kind == 1) {
                unitUpdateDriveControl(effect->unit, &command, 1);
            } else if (effect->unit->flags & 4) {
                unitUpdateDriveAuto(effect->unit, &command);
            } else {
                unitUpdateDriveControl(effect->unit, &command, 0);
            }
        } else {
            controls = playerGetRecord(effect->unit->player)->controlFlags;
            locked = playerGetRecord(effect->unit->player)->locked;
            if (effect->unit->primary && playerGetRecord(effect->unit->player)->cameraAttached) {
                pad = controllerReadMirrored(effect->unit->player);
                if ((pad->buttons & 0x300) == 0x300 && (pad->pressed & 0x800) && (pad->buttons & 0x400)
                    && (u16)controllerButtonsAllHeld(effect->unit->player)) {
                    unitSpawnDebrisByType(effect->unit);
                    unitHandleKilled(effect->unit, -1, 0);
                    playerGetRecord(effect->unit->player)->progressFlags |= 4;
                    if (gameGetCurrentState()->mode == 9) {
                        playerAdjustTeamCounter(effect->unit->player, -1);
                    }
                }
            } else {
                bzero(pad, sizeof(ButtonState));
            }
            if (D_80134E68) {
                command.fireMain = (pad->buttons & 0x2000) || (pad->buttons & controls[1]) || (pad->buttons & controls[2]);
                command.mainPressed = (pad->pressed & 0x2000) || (pad->pressed & controls[1]) || (pad->pressed & controls[2]);
            } else {
                command.fireMain = (pad->buttons & controls[0]) != 0;
                command.mainPressed = (pad->pressed & controls[0]) != 0;
            }
            command.fireSpecial = (pad->buttons & controls[1]) != 0;
            command.specialPressed = (pad->pressed & controls[1]) != 0;
            if (effect->unit->flags & 4) {
                command.turn = unitReadSteering(pad, controls, 12);
                command.turretTurn = -unitReadSteering(pad, controls, 14) / 80.0f;
                command.leaveRail = (pad->buttons & controls[5]) != 0;
                unitUpdateDriveAuto(effect->unit, &command);
            } else {
                command.drive = unitReadSteering(pad, controls, 8);
                command.turn = unitReadSteering(pad, controls, 10);
                command.turretTurn = -unitReadSteering(pad, controls, 6);
                command.holdHull = (pad->buttons & controls[16]) != 0;
                unitUpdateDriveControl(effect->unit, &command, locked);
            }
        }
        if (effect->unit->visible) {
            return;
        }
    }
    *state = 2;
}
#include <ultra64.h>
#include "game/sys_80076000.h"
#include "shared/bt_records.h"
#include "shared/bt_externs.h"

void unitContextReleaseSub(EffectKind00 *context) { unitQueueDrawParts(context->unit); }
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

#include "game/contact_data.h"

/**
 * Take the hit another effect gives a unit. A shield gets the hit in place of the unit.
 * @param arg0 the contact of the unit
 * @param arg1 the effect that hits
 * @param hit the report of the hit
 * @param arg3 gets what the hitting effect does next
 */
void effectKind00EventDamage(void *arg0, QueryObject *arg1, HitReport *hit, u32 *arg3) {
    u32 kind = ((EffectHeader *)arg1)->kind;
    CombatUnit *unit = ((EffectContact *)arg0)->unit;
    s32 player = hit->player;
    CombatUnit *other;

    switch (kind) {
    case 12:
        *arg3 = 0;
        unitTakeDamage(unit, hit->damage, ((EffectKind0C *)arg1)->player, hit->direct);
        if (unit->health == 0) {
            effectSpawnKind26(&hit->position, 0x13);
        }
        break;
    case 2:
    case 22:
    case 34:
        if (unit->shield) {
            if (((EffectHeader *)arg1)->kind == 2 && ((EffectKind02 *)arg1)->ignored == unit->shield) {
                break;
            }
            if (((EffectHeader *)arg1)->kind == 34 && ((RayEffect *)arg1)->ignored == unit->shield) {
                break;
            }
            if (D_802C3804[((EffectHeader *)unit->shield)->kind].callback != NULL) {
                D_802C3804[((EffectHeader *)unit->shield)->kind].callback((QueryResult *)unit->shield, arg1, 0, hit, arg3);
            }
        } else {
            *arg3 = 0;
            unitTakeDamage(unit, hit->damage, player, hit->direct);
            unit->pitchShock += hit->damage / 4;
            unit->rollShock += hit->damage / 4;
            if (unit->health <= 0) {
                *arg3 = 6;
            }
        }
        break;
    case 6:
    case 37:
        *arg3 = 1;
        break;
    case 0:
        other = ((EffectContact *)arg1)->unit;
        if (unit->flags & 0x10) {
            *arg3 = 5;
        } else if (unit->kind == 1 && other->kind == 2) {
            unit->flags |= 0x10;
            unit->health = 0;
            unitHandleKilled(unit, other->player, 1);
            *arg3 = 1;
        } else {
            *arg3 = 0;
        }
        break;
    case 15:
        unitTakeDamage(unit, hit->damage, ((EffectKind0C *)arg1)->player, hit->direct);
        unit->pitchShock += 5.0f;
        unit->rollShock += 5.0f;
        *arg3 = 1;
        break;
    default:
        *arg3 = 0;
        break;
    case 44:
        break;
    }
}

inline void unitApplyDamageEvent(EffectKind00 *context, void *unused, BlastReport *event) {
    CombatUnit *unit = context->unit;

    unitTakeDamage((CombatUnit *)unit, event->damage, event->owner, 0);
    unit->pitchShock += event->damage / 4;
    unit->rollShock += event->damage / 4;
}
/**
 * Turn the view heading of a unit after its turret, by the shorter way around.
 * @param unit the combat unit
 */
static inline void unitTurnTurret(CombatUnit *unit) {
    f32 delta = unit->turretHeading - unit->viewHeading;

    while (delta > 180.0) {
        delta -= 360.0;
    }
    while (delta < -180.0) {
        delta += 360.0;
    }
    if (delta > 0.0f) {
        unit->viewHeading = unit->turretHeading - 0.0f;
    } else if (delta < -0.0f) {
        unit->viewHeading = unit->turretHeading + 0.0f;
    }
}

/**
 * The pitch and roll a unit shakes by, with no heading.
 * @param unit the combat unit
 * @return the pitch, 0 and the roll
 */
static inline Vec3f unitTilt(CombatUnit *unit) {
    Vec3f tilt;

    tilt.x = unit->shakePitch;
    tilt.y = 0;
    tilt.z = unit->shakeRoll;
    return tilt;
}

/**
 * Build the matrix something attached to a unit follows: its body, its saved matrix, or its shaken turret view.
 * @param arg0 the effect of the unit
 * @param unused1 not read
 * @param arg2 what to follow, 0 for the body, 1 for the saved matrix, 2 for the turret
 * @param arg3 the matrix to fill
 */
inline void unitBuildAttachMatrix(void *arg0, s32 unused1, s32 *arg2, f32 (*arg3)[4]) {
    CombatUnit *unit = ((EffectContact *)arg0)->unit;
    Vec3f angles;

    switch (*(u32 *)arg2) {
    case 0:
        matrixFromEulerRadians(arg3, &unit->pitch);
        vec3CopyToUnk30(arg3, unit->position);
        break;
    case 1:
        *(EffectMatrix16 *)arg3 = *(EffectMatrix16 *)&unit->savedMatrix;
        break;
    case 2:
        angles = unitTilt(unit);
        unitTurnTurret(unit);
        angles.y = unit->viewHeading;
        matrixFromEulerRadians(arg3, &angles.x);
        vec3CopyToUnk30(arg3, unit->position);
        break;
    }
}
inline void unitCheckValue1CPositive(EffectKind00 *object, s32 arg1, s32 arg2, s8 *result)
{
    if (object->unit->health > 0) {
        *result = 2;
        object->blastTaken = 0;
    }
}
/**
 * The debris model of a unit by its kind.
 * @param unit the combat unit
 * @return the model number
 */
static inline s32 unitDebrisModel(CombatUnit *unit) {
    switch (unit->kind) {
    case 1:
        return D_802D5A76;
    case 2:
        return D_802D5A8E;
    default:
        return D_802D5A5A;
    }
}

/**
 * Take a blast once: the damage falls from 100 at the center to 50 at 4000 units, and a killed unit bursts into
 * debris.
 * @param arg0 the contact of the unit
 * @param unused1 not read
 * @param arg2 the report of the blast
 */
void effectKind00EventBlast(void *arg0, s32 unused1, void *arg2, s32 unused3) {
    EffectKind00 *effect = arg0;
    BlastReport *blast = arg2;
    CombatUnit *unit;
    f32 dx, dz, distance, range;
    s32 damage;
    s32 model;

    if (effect->blastTaken == 0) {
        unit = effect->unit;
        dx = blast->center.x - unit->position[0];
        dz = blast->center.z - unit->position[2];
        distance = dx * dx + dz * dz;
        if (distance < blast->damage) {
            effect->blastTaken = 1;
            range = sqrtf(distance);
            damage = 50;
            if (!(range > 4000.0f)) {
                damage = (s32)((1.0f - range / 4000.0f) * 50.0f) + 50;
            }
            unitTakeDamage(unit, damage, blast->owner, 0);
            if (unit->health == 0) {
                model = unitDebrisModel(unit);
                effectSpawnModelDebrisAt(model, unit->position, 0, (u16)(u32)(unit->heading * (65536.0f / 360.0f)), 0,
                                         playerGetRecord(unit->player)->soundClass, 0);
                unit->health = -1;
                unitHandleKilled(unit, -1, 0);
            }
            unit->pitchVelocity -= 6.0;
        }
    }
}
#include "shared/bt_menu_render.h"
#include "shared/bt_unit.h"

inline void contactUnitStopSounds(EffectKind00 *contact)
{
    CombatUnit *unit;

    unit = contact->unit;
    if (unit->engineSound != -1) {
        soundStopSlot(unit->engineSound);
        unit->engineSound = -1;
    }
    if (unit->moveSound != -1) {
        soundStopSlot(unit->moveSound);
        unit->moveSound = -1;
    }
    if (unit->derailSound != -1) {
        soundStopSlot(unit->derailSound);
        unit->derailSound = -1;
    }
}
#include "game/ai_commands.h"

#include "shared/bt_span_1000_code_8008b1f0.h"

inline void unitReferenceGetPosition(EffectKind00 *reference, f32 position[3]) {
    *(Vec3f *)position = *(Vec3f *)reference->unit->position;
}
#include "game/contact_data.h"

/**
 * Hand an event sent to a unit to the part that answers it.
 * @param arg0 the contact of the unit
 * @param arg1 the effect that sends the event
 * @param arg2 the event number
 * @param arg3 the report of the event
 * @param arg4 where the answer goes
 */
void effectKind00Event(void *arg0, QueryObject *arg1, u32 arg2, void *arg3, f32 (*arg4)[4]) {
    switch (arg2) {
    case 0:
        effectKind00EventDamage(arg0, arg1, arg3, (u32 *)arg4);
        break;
    case 1:
        unitBuildAttachMatrix(arg0, 0, arg3, arg4);
        break;
    case 2:
        unitCheckValue1CPositive(arg0, 0, 0, (s8 *)arg4);
        break;
    case 3:
        effectKind00EventBlast(arg0, 0, arg3, 0);
        break;
    case 4:
        contactUnitStopSounds(arg0);
        break;
    case 6:
        unitReferenceGetPosition(arg0, (f32 *)arg4);
        break;
    case 7:
        unitApplyDamageEvent(arg0, NULL, arg3);
        break;
    }
}

void unitClampValues3E0And3E4(CombatUnit *t, f32 x, f32 y)
{
    if (t->pitchShock < x) {
        t->pitchShock += x;
        t->pitchShock = ((t->pitchShock) < (x) ? (t->pitchShock) : (x));
    }
    if (t->rollShock < y) {
        t->rollShock += y;
        t->rollShock = ((t->rollShock) < (y) ? (t->rollShock) : (y));
    }
}
#include "shared/bt_span_1000_code_80091a60.h"

#include "shared/bt_span_1000_code_8008f248.h"

void effectBroadcastRadius(void *sender, PointZX *center, f32 radius, f32 damage, u8 owner) {
    u32 hits[64];
    BlastReport report;
    s32 count;
    s32 range;
    s32 kind;
    s32 i;
    u32 *hit;
    u32 object;

    report.damage = (s32) damage;
    report.owner = (s32) owner;
    report.center.x = center->x;
    report.center.z = center->z;
    range = (s32) radius;
    report.radius = range;
    hit = hits;
    if (spatialCollectInRadius((s32) center->x, (s32) center->z, range, 0x40, hit, &count) & 0xFF) {
        HandlerReply reply; /* a blast asks for no answer */

        i = 0;
        if (count > 0) {
            do {
                object = *hit;
                if (object >= 4U) {
                    kind = (*(s32 *)((u8 *)(object) + 8));
                    if (D_802C3804[kind].callback != NULL) {
                        D_802C3804[kind].callback((QueryResult *) *hit, (QueryObject *) sender, 7, &report, NULL);
                    }
                }
                i += 1;
                hit += 2;
            } while (i < count);
        }
    }
}
/**
 * Fills the request to put a unit on the ground at one place.
 * @param request the request to fill
 * @param player the player the unit belongs to
 * @param spot the place
 * @param kind the kind of the unit
 */
static inline void spawnRequestSet(SpawnRequest *request, s32 player, PlacementSpot *spot, s32 kind) {
    request->selected = 0;
    request->player = player;
    request->x = spot->x;
    request->y = 0.0f;
    request->z = spot->z;
    request->heading = spot->heading;
    request->fromPointTable = 0;
    request->pointIndex = 0;
    request->chosen = 0;
    request->unitKind = kind;
}

/**
 * Puts a unit back into the game at a place.
 * @param id the unit
 * @param player the player it belongs to
 * @param spot the place
 * @param kind the kind of the unit
 * @param role the role it starts with
 * @param held 1 for a unit a mission holds
 * @param silent 1 to start it protected
 */
void unitSpawnDeathEffect(s16 id, s32 player, PlacementSpot *spot, s32 kind, u8 role, u8 held, u8 silent) {
    SpawnOrder order;
    s32 flags;

    unitGetRecord(id);
    spawnRequestSet(&order.request, player, spot, kind);
    flags = (held != 0) << 8;
    order.flags = gameGetCurrentState()->mode == 9 || silent ? flags | 0x1000 : flags;
    if (gameStateModeIs3To6() && order.request.player == 0 && held == 0) {
        order.flags |= 0x8000;
    }
    order.role = role;
    unitSpawnDeathEffectSlot(id, &order);
}
