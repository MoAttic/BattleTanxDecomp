#include "game/unit_actions.h"
#include "game/navigation_calls.h"
#include "ultra64.h"
#include "game/sys_80076000.h"
#include "game/mapped_calls.h"
#include "game/mapped_data.h"
#include "shared/bt_span_1000_code_800f29f0.h"
#include "shared/bt_span_1000_code_800e0b00.h"
#include "span_1000/code_8008f4ec.h"
#include "include_asm.h"
#include "span_1000/code_800dda08.h"
#include <ultra64.h>
#include "shared/bt_span_1000_code_80091a60.h"
#include "shared/bt_unit.h"
#include "game/ai_commands.h"
#include "shared/bt_records.h"
#include "shared/bt_externs.h"
#include "shared/bt_span_1000_code_8007a470.h"
#include "game/navigation_data.h"
#include <PR/abi.h>
#include "shared/bt_span_1000_code_800e21e4.h"
#include "shared/bt_unit.h"
#include "shared/bt_span_1000_code_80091a60.h"
#include "shared/bt_unit.h"

inline s32 unitLineOfFireBlocked(CombatUnit *unit, f32 *target) {
    struct {
        f32 start[2];
        QueryResult *hit;
        f32 contact[5];
    } query;

    if (!target) {
        return 0;
    }
    if (unit != NULL) {
        query.start[0] = unit->position[2];
        query.start[1] = unit->position[0];
        if (!spatialRayCast(query.start, target, 4, &query.hit, unit->effect)
            || (u32)query.hit < 4 || query.hit->kind != 0
            || unitGetTeam(query.hit->object) != unitGetTeam(unit)) {
            return 1;
        }
    }
    return 0;
}


f32 gameGetTickSeconds(void) {
    return (f32) gameGetTick() * 30.0f;
}


/**
 * Try the luck.
 * @param chance the chance from 0 to 1
 * @return 1 when it happens
 */
static inline s32 byChance(f32 chance) {
    return randomFloatScaled(1.0f) < chance;
}

/**
 * Decide which fire buttons a computer driven unit presses: it fires when the way to its target is free, and by
 * chance with its special weapon.
 * @param unit the combat unit
 * @param out gets the buttons
 * @param target the place it aims at
 */
void aiProbeObstacleRays(CombatUnit *unit, DriveCommand *out, void *target) {
    s32 primary = 0;
    PlayerRecord *player = playerGetRecord(unit->player);
    s32 secondary = 0;
    f32 elapsed = aiScoreElapsedSince(unit->obstacleTick);
    f32 rate, chance, ramp, share;
    s32 waiting, weapon, reward;
    CombatUnit *other;
    u8 onRail, otherOnRail, idle;

    if (unit->kind == 2) {
        if (unit->flags & 4) {
            rate = player->railFireRate;
        } else {
            rate = player->offRailFireRate;
        }
    } else {
        rate = player->aiFireRate;
    }
    rate = rate * 0.003333f / 16.0f;
    waiting = elapsed < rate;
    if ((!waiting || unit->kind == 1) && target != NULL && unitLineOfFireBlocked(unit, target)) {
        if (!gameStateModeIs3To6()) {
            reward = unit->rewardKind;
            chance = -1.0f;
            weapon = 0;
            switch (reward) {
            case 2:
                chance = 0.125f;
                weapon = 4;
                break;
            case 3:
                chance = 0.07f;
                weapon = 5;
                break;
            case 7:
                chance = 0.125f;
                weapon = 11;
                break;
            case 15:
                chance = 0.125f;
                weapon = 7;
                break;
            case 19:
                chance = 0.09f;
                weapon = 13;
                break;
            case 9:
                chance = 0.1f;
                weapon = 12;
                break;
            case 1:
                weapon = 6;
                chance = 0.001f;
                break;
            }
            if (unit->flags & 4) {
                chance /= 3.0f;
            }
            if (byChance(chance)) {
                if (unit->ammo[weapon] == 0) {
                    if (reward != 1) {
                        unit->ammo[weapon]++;
                    }
                }
                unit->specialWeapon.kind = weapon;
                secondary = 1;
            } else {
                primary = 1;
            }
        } else {
            ramp = gameGetCurrentState()->obstacleRampTime * 30.0f * 60.0f;
            share = gameGetTick() / ramp;
            if (share > 1.0f) {
                share = 1.0f;
            }
            if (unit->secondary.mode == 1) {
                other = unit->secondary.unit;
                onRail = unit->flags & 4;
                otherOnRail = other->flags & 4;
                idle = unitIsState1(other);
                if (otherOnRail) {
                    if (!idle) {
                        if (byChance(share * 0.5f + 0.25f)) {
                            secondary = 1;
                            unit->specialWeapon.kind = 5;
                            unit->ammo[5]++;
                        } else {
                            primary = 1;
                        }
                    } else {
                        primary = 1;
                    }
                } else if (onRail) {
                    if (byChance(share * 0.65f + 0.1f)) {
                        unit->specialWeapon.kind = 0;
                        secondary = 1;
                    } else {
                        primary = 1;
                    }
                } else {
                    primary = 1;
                }
            } else {
                primary = 1;
            }
        }
        if (secondary & waiting) {
            primary = 1;
            secondary = 0;
        }
        out->fireMain = primary;
        out->mainPressed = primary;
        out->fireSpecial = secondary;
        out->specialPressed = secondary;
        if (!waiting && (secondary | primary)) {
            unit->obstacleTick = gameGetTick();
        }
    }
}

              /* size 0x0 */

s32 unitSetMode16(CombatUnit *unit) {
    s32 value = 0x10;
    unit->collisionMask = value;
    return value;
}

              /* size 0x0 */

s32 unitSetMode128(CombatUnit *unit) {
    s32 value = 0x80;
    unit->collisionMask = value;
    return value;
}

s32 memberFlagBit5Clear(CombatUnit *member)
{
    return ((member->flags >> 5) ^ 1) & 1;
}

s32 unitFindIndexInGroup(CombatUnit *unit) {
    s16 i;
    s32 start;

    start = unit->player * 5;
    for (i = start; i < start + 5; i++) {
        if (unit == unitGetRecord(i)) {
            return i;
        }
    }
    return 0xFF;
}
static inline s16 findUnitMemberId(CombatUnit *unit) {
    s16 i;

    s32 base;

    base = unit->player * 5;
    for (i = base; i < base + 5; i++) {
        if (unit == unitGetRecord(i)) {
            return i;
        }
    }
    return 0xFF;
}

void unitSetEngageMode(CombatUnit *unit, u8 mode) {
    AiUnitContext context;
    s32 previous;

    previous = unit->mode;
    unit->mode = mode;
    if (mode == 2) {
        unit->collisionMask = 0x80;
        if (previous == 1 && !(unit->flags & 4)) {
            aiScoreContextInit(&context, findUnitMemberId(unit));
            aiQueueRunUntil(&context, 0);
            callbackStackPush(context.queue, 0xB);
        }
    } else {
        unit->collisionMask = 0x10;
    }
}
s32 angleIsBefore(u16 angle, u16 reference) {
    u16 delta;
    if (angle > reference) {
        delta = angle - reference;
        return delta < 0x8000;
    }
    delta = reference - angle;
    return delta > 0x8000;
}

u16 headingFromTo(f32 *from, f32 *to)
{
    f32 offset[2];
    f32 length;
    u16 heading;
    offset[1] = to[1] - from[1];
    offset[0] = to[0] - from[0];
    length = vectorLengthApprox(offset);
    offset[1] /= length;
    offset[0] /= length;
    if (offset[1] < 0.0f) {
        heading = -angleFromRadiansLookup(offset[0]);
    } else {
        heading = angleFromRadiansLookup(offset[0]);
    }
    return heading;
}

s32 angleSignedDelta(s32 from, s32 to) {
    to -= from;
    if (to > 0) {
        if (to > 0x8000) {
            return to - 0xFFFF;
        }
        return to;
    }
    if (to < -0x8000) {
        return to + 0xFFFF;
    }
    return to;
}

void unitComputeHeadingErrors(CombatUnit *unit, f32 *point, s32 *bodyDelta, s32 *headDelta, s32 arg4) {
    struct {
        f32 z;
        f32 x;
    } offset;
    f32 length;
    f32 x;
    f32 z;
    s32 bodyError;
    s32 headError;
    u16 heading;
    u16 body;
    s32 wrappedBody;
    s32 wrappedHead;
    u16 head;

    offset.x = point[1] - unit->position[0];
    offset.z = point[0] - unit->position[2];
    head = (u32)(unit->hullHeading * (65536.0f / 360.0f));
    body = (u32)(unit->turretHeading * (65536.0f / 360.0f));
    length = vec2Length(&offset.z);
    heading = head;
    if (!(length < 0.01f)) {
        x = offset.x / length;
        z = offset.z / length;
        offset.x = x;
        offset.z = z;
        if (x < 0.0f) {
            heading = -angleFromRadiansLookup(z);
        } else {
            heading = angleFromRadiansLookup(z);
        }
    }
    if (bodyDelta != 0) {
        bodyError = (u16)body;
        bodyError = (u16)heading - bodyError;
        if (bodyError > 0) {
            if (bodyError > 0x8000) {
                wrappedBody = bodyError - 0xFFFF;
            } else {
                goto block_16;
            }
        } else if (bodyError < -0x8000) {
            wrappedBody = bodyError + 0xFFFF;
        } else {
block_16:
            wrappedBody = bodyError;
        }
        *bodyDelta = wrappedBody;
    }
    if (headDelta != 0) {
        headError = (u16)head;
        headError = (u16)heading - headError;
        if (headError > 0) {
            if (headError > 0x8000) {
                wrappedHead = headError - 0xFFFF;
            } else {
                goto block_24;
            }
        } else if (headError < -0x8000) {
            wrappedHead = headError + 0xFFFF;
        } else {
block_24:
            wrappedHead = headError;
        }
        *headDelta = wrappedHead;
    }
}
