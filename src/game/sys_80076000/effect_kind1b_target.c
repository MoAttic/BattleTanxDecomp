#include "game/unit_actions.h"
#include "include_asm.h"
#include "shared/bt_span_1000_code_8008b1f0.h"
#include <ultra64.h>
#include "game/mapped_calls.h"
#include "game/mapped_data.h"
#include "game/sys_80076000.h"
#include "shared/bt_player.h"
#include "shared/bt_span_1000_code_8007a470.h"
#include "shared/bt_span_1000_code_80091a60.h"
#include "shared/bt_unit.h"
#include "game/effect_tables.h"
#include "game/collision_tables.h"
#include "shared/bt_span_1000_code_8008011c.h"
#include "game/scene_records.h"
#include "shared/bt_common_types_d507c48987bb.h"
#include "shared/bt_span_1000_code_80107168.h"
#include "shared/bt_records.h"
#include "shared/bt_externs.h"
#include "span_1000/code_8008f4ec.h"
#include "shared/bt_span_1000_code_800f29f0.h"
#include "game/contact_data.h"
#include "shared/bt_span_1000_code_800a27d0.h"
#include "span_1000/code_800a27d0.h"


/* The matrices that change nothing, with and without the packed form. */
#define TURRET_IDENTITY {{1.0f, 0.0f, 0.0f, 0.0f}, {0.0f, 1.0f, 0.0f, 0.0f}, {0.0f, 0.0f, 1.0f, 0.0f}, {0.0f, 0.0f, 0.0f, 1.0f}}
#define TURRET_VIEW_IDENTITY {TURRET_IDENTITY, NULL}

/**
 * Draws a turret. While it appears it turns and grows in height. A turret with two barrels pushes the one back that shot last.
 * @param effect the turret
 */
void effectKind1BDraw(EffectKind1B *effect) {
    ViewMatrix body = TURRET_VIEW_IDENTITY;
    PlayerRecord *player = playerGetRecord(effect->player);
    Scene *scene;
    u32 size;
    f32 scale;

    if (effect->state & 8) {
        return;
    }
    size = effect->sizeIndex;
    scene = sceneGet();
    scale = D_80126038[size];
    if (effect->fadeIn) {
        targetSetRotationBasis(&body, effect->point.x, 0.0f, effect->point.z, effect->heading + (effect->fadeIn << 6));
        matrixScaleRows(body.matrix, scale, scale * (256.0f - effect->fadeIn) / 256.0f, scale);
        sceneSpawnForMaskedPlayers(scene, D_auto_802D5A30[D_80125FB0[size]], &body, 4, player->soundClass,
                                   sceneSphereVisibleMask(scene, effect->point.x, effect->point.z, scale * 80.0f));
        return;
    }
    targetSetRotationBasis(&body, effect->point.x, 0.0f, effect->point.z, effect->heading);
    matrixScaleRows(body.matrix, scale, scale, scale);
    sceneDrawModelIfSphereVisible(scene, D_auto_802D5A30[D_80125FB0[size]], &body, NULL, 3, player->soundClass, (f32 *)&effect->point, scale * 80.0f);
    if (D_auto_80126000[size]) {
        s32 wait = player->gunFireRate[effect->sizeIndex];
        s32 fired = effect->respawnTick;

        if (D_801B4AA8 < fired + wait) {
            f32 recoil[4][4] = TURRET_IDENTITY;
            ViewMatrix barrel;

            barrel.fixed = NULL;
            recoil[3][2] = -scale * D_auto_80126018[size] * (fired + wait - D_801B4AA8) / wait;
            matrixMultiply4x4(recoil, body.matrix, barrel.matrix);
            if (effect->state & 2) {
                sceneDrawModelIfSphereVisible(scene, D_auto_802D5A30[D_auto_80126000[size]], &body, NULL, 3, player->soundClass, (f32 *)&effect->point, scale * 80.0f);
                sceneDrawModelIfSphereVisible(scene, D_auto_802D5A30[D_auto_80126000[size] + 1], &barrel, NULL, 3, player->soundClass, (f32 *)&effect->point, scale * 80.0f);
            } else {
                sceneDrawModelIfSphereVisible(scene, D_auto_802D5A30[D_auto_80126000[size]], &barrel, NULL, 3, player->soundClass, (f32 *)&effect->point, scale * 80.0f);
                sceneDrawModelIfSphereVisible(scene, D_auto_802D5A30[D_auto_80126000[size] + 1], &body, NULL, 3, player->soundClass, (f32 *)&effect->point, scale * 80.0f);
            }
        } else {
            sceneDrawModelIfSphereVisible(scene, D_auto_802D5A30[D_auto_80126000[size]], &body, NULL, 3, player->soundClass, (f32 *)&effect->point, 80.0f);
            sceneDrawModelIfSphereVisible(scene, D_auto_802D5A30[D_auto_80126000[size] + 1], &body, NULL, 3, player->soundClass, (f32 *)&effect->point, 80.0f);
        }
    }
}

/**
 * Pick the idle enemy unit nearest to a turret. A unit past 0.92 of the squared view distance does not count.
 * @param arg0 the turret
 */
void effectKind1BFindIdleTarget(void *arg0) {
    EffectKind1B *effect = arg0;
    f32 dx, dz, distance;
    f32 best = 100000000.0f;
    s32 count = playerGetCount();
    s32 nearest = 0xFF;
    PlayerRecord *player;
    CombatUnit *unit;
    s32 j, value;
    u16 i;

    for (i = 0; i < count; i++) {
        player = playerGetRecord(i);
        value = player->team != effect->team;
        if (value) {
            for (j = 0; j < 5; j++) {
                unit = unitGetRecord(player->unitIds[j]);
                if (unit->visible && unitIsIdleLongEnough(unit)) {
                    dx = unit->position[0] - effect->point.x;
                    dz = unit->position[2] - effect->point.z;
                    distance = dx * dx + dz * dz;
                    if (distance < best) {
                        best = distance;
                        nearest = player->unitIds[j];
                    }
                }
            }
        }
    }
    value = viewDistance * viewDistance * 0.92f;
    if (value < best) {
        effect->targetUnit = 0xFF;
    } else {
        effect->targetUnit = nearest;
    }
}

inline s32 areaIsClearAt(f32 x, f32 y, s32 sizeIndex)
{
    struct QueryResult *results[16];
    AreaBox box;
    s32 count;
    f32 half;
    half = D_80126038[sizeIndex] * 45.0f;
    areaBoxInit(&box, x, y, -half, half, -half, half, 0);
    return !spatialQueryBox(&box, 16, results, &count);
}

static inline void buildBox(AreaBox *box, f32 x, f32 y, f32 half)
{
    areaBoxInit(box, x, y, -half, half, -half, half, 0);
}

inline s32 areaIsClearAtSized(f32 x, f32 y, s32 unused2, s32 unused3, s32 sizeIndex)
{
    void *results[16];
    AreaBox box;
    s32 count;
    f32 half;

    half = D_80126038[sizeIndex] * 45.0f;
    buildBox(&box, x, y, half);
    return !spatialQueryBox(&box, 16, results, &count);
}

/* Leaves the function when a square of 45 times the size of a turret around a place is not free. */
#define NEED_FREE_AREA(centerX, centerZ, sizeIndex) \
    { \
        struct QueryResult *hits[16]; \
        AreaBox box; \
        s32 count; \
        f32 half = D_80126038[sizeIndex] * 45.0f; \
\
        buildBox(&box, centerX, centerZ, half); \
        if (spatialQueryBox(&box, 16, hits, &count)) { \
            return -1; \
        } \
    }

/**
 * Builds a turret.
 * @param team the team it fights for
 * @param player the player that owns it
 * @param sizeIndex which of the four kinds
 * @param heading where it looks
 * @param from the place
 * @param unused not read
 * @param builder the unit that builds it, which needs free ground, or NULL
 * @param returns 1 when a destroyed turret comes back
 * @param variant its look
 * @return 0, or -1 when there is no room or no slot
 */
s32 effectSpawnKind1B(u8 team, s32 player, s32 sizeIndex, u16 heading, PointZX *from, PointZX *unused, void *builder, u8 returns, u8 variant) {
    EffectKind1B *effect;
    f32 size;

    if (builder != NULL) {
        NEED_FREE_AREA(from->x, from->z, sizeIndex);
        NEED_FREE_AREA(from->x, from->z, sizeIndex);
    }
    effect = effectAllocate(1, 0x1B, sizeof(EffectKind1B));
    if (effect == NULL) {
        return -1;
    }
    effect->aimDelay = D_8012607C;
    D_8012607C = (D_8012607C + 1) % 16;
    effect->clearShot = 0;
    effect->team = team;
    effect->player = player;
    effect->sizeIndex = sizeIndex;
    effect->point.x = from->x;
    effect->point.z = from->z;
    effect->heading = heading;
    effect->respawnTick = 0;
    effect->state = 0;
    effect->variant = variant;
    effect->remaining = D_auto_80126010[effect->sizeIndex];
    effect->fadeIn = 255;
    effectKind1BFindIdleTarget(effect);
    size = D_80126038[sizeIndex];
    effect->record = spatialRecordInsert((s32)effect, effect->point.x, effect->point.z, size * -45.0f, size * 45.0f, size * -45.0f, size * 45.0f, 0xD6, 0);
    if (returns) {
        effect->state |= 4;
    }
    effect->hitTick = -1;
    effect->shotIndex = 0;
    return 0;
}

/**
 * The heading that points along a ground offset, or 0 for no offset.
 * @param dx the offset along x
 * @param dz the offset along z
 * @return the heading in 1/65536 turns
 */
static inline s32 headingAlong(f32 dx, f32 dz) {
    if ((dx != 0.0f) | (dz != 0.0f)) {
        if (dx < 0.0f) {
            return -angleFromRadiansLookup(dz / sqrtf(dx * dx + dz * dz));
        }
        return angleFromRadiansLookup(dz / sqrtf(dx * dx + dz * dz));
    }
    return 0;
}

#define MIN(a, b) ((a) < (b) ? (a) : (b))

/* How far a turret of a kind turns in this frame. */
#define TURRET_STEP(size) ((u16)(u32)(D_801257B0 * D_auto_80125FC8[size]))

/* Turns a turret to a heading by at most one step, by the shorter way around. */
#define TURRET_TURN(effect, to, size) \
    { \
        u16 goal = to; \
        u16 from = effect->heading; \
        u16 ahead = goal - from; \
        u16 back = from - goal; \
        if (ahead < back) { \
            effect->heading = from + MIN(ahead, TURRET_STEP(size)); \
        } else { \
            effect->heading = from - MIN(back, TURRET_STEP(size)); \
        } \
    }

/* Whether a turret can shoot again. A turret that comes back shoots the slower the fewer boxes its team has. */
#define TURRET_LOADED(effect, last, wait, now) \
    (effect->state & 4 ? last + wait * D_80126080[refCountGet(effect->team)] < now : last + wait < now)

/**
 * Whether a square holds nothing.
 * @param x its middle
 * @param z its middle on the other axis
 * @param half half its width
 * @return 1 when it is free
 */
static inline s32 squareIsFree(f32 x, f32 z, f32 half) {
    struct QueryResult *hits[16];
    AreaBox box;
    s32 count;

    buildBox(&box, x, z, half);
    return !spatialQueryBox(&box, 16, hits, &count);
}

/* Sets the end of the barrel that shoots next: the turret uses its left and its right barrel in turn. */
#define TURRET_MUZZLE(effect, size, scale, muzzle) \
    { \
        targetSetRotationBasis(turned, effect->point.x, 0.0f, effect->point.z, effect->heading); \
        offset = D_auto_80125FD0[size]; \
        offset.x *= scale; \
        offset.y *= scale; \
        offset.z *= scale; \
        if (effect->state & 2) { \
            offset.x = -offset.x; \
        } \
        effect->state ^= 2; \
        matrixTransformPoint(turned, &offset, &muzzle); \
    }

/* Lets a turret forget who hit it after some shots. */
#define TURRET_FORGET(effect, size) \
    if (randomNext() % D_auto_80126048[size] == 0) { \
        effect->hitTick = -1; \
    }

/* Shoots along a heading: a bouncing shot for weapon 3, a ray for the others. */
#define TURRET_FIRE(effect, player, size, muzzle, aimed, after) \
    { \
        way.x = angleSin(aimed) * D_auto_80125FC0[size]; \
        way.z = angleCos(aimed) * D_auto_80125FC0[size]; \
        if (D_auto_80126028[size] == 3) { \
            effectKind0CSpawn(&muzzle, aimed, effect->player, 18, player->gunDamage[size], 5, (s32)effect, 0); \
            soundSetVolumeByNearestPlayer(9, muzzle.x, muzzle.z); \
            after; \
        } else { \
            effectSpawnRay(&muzzle, &way, D_auto_80125FC0[size], aimed, effect->player, (u8)player->gunDamage[size], (s16)D_auto_80126028[size], \
                           D_auto_80126028[size] == 0 ? 16 : 0, effect, 0); \
            switch (size) { \
            case 0: \
                soundSetVolumeByNearestPlayer(0x22, muzzle.x, muzzle.z); \
                break; \
            case 1: \
                soundSetVolumeByNearestPlayer(1, muzzle.x, muzzle.z); \
                break; \
            case 2: \
                soundSetVolumeByNearestPlayer(0x16, muzzle.x, muzzle.z); \
                break; \
            } \
            after; \
        } \
    }

/**
 * Runs a turret for one frame: it comes back, appears, turns to the nearest idle enemy and shoots at it, or looks for who hit it.
 * @param effect the turret
 * @param result gets 2 when the turret is gone
 */
void effectKind1BUpdate(EffectKind1B *effect, s32 *result) {
    PlayerRecord *player = playerGetRecord(effect->player);
    u32 size = effect->sizeIndex;
    f32 scale = D_80126038[size];
    CombatUnit *unit;
    s32 heading;
    u8 fade;

    if (effect->state & 8) {
        if (D_801B4AA8 > effect->respawnTick) {
            if (squareIsFree(effect->point.x, effect->point.z, scale * 45.0f)) {
                effect->respawnTick = 0;
                effect->state &= ~9;
                effect->remaining = D_auto_80126010[effect->sizeIndex];
                effect->fadeIn = 255;
                effectKind1BFindIdleTarget(effect);
                effect->record = spatialRecordInsert((s32)effect, effect->point.x, effect->point.z, scale * -45.0f, scale * 45.0f, scale * -45.0f,
                                                     scale * 45.0f, 0xD6, 0);
            }
        }
        return;
    }
    fade = effect->fadeIn;
    if (fade) {
        u8 left = fade < 16 ? 0 : fade - 16;

        effect->fadeIn = left;
        return;
    }
    if (effect->remaining <= 0) {
        spatialRecordRemove(effect->record);
        if (effect->state & 0x14) {
            effect->state |= 8;
            effect->state &= ~0x10;
            effect->respawnTick = D_801B4AA8 + (s32)(player->resurrection / 100.0f * 1800.0f * D_80126080[refCountGet(effect->team)]);
            return;
        }
        *result = 2;
        return;
    }
    if (!(randomNext() & 15)) {
        effectKind1BFindIdleTarget(effect);
    }
    if (effect->aimDelay) {
        effect->aimDelay--;
    }
    if ((u16)effect->targetUnit != 0xFF) {
        f32 dx, dz, distance;
        s32 delay;
        u16 off;

        unit = unitGetRecord(effect->targetUnit);
        if (!unit->visible) {
            return;
        }
        dx = unit->position[0] - effect->point.x;
        dz = unit->position[2] - effect->point.z;
        distance = dx * dx + dz * dz;
        if (distance > 25000000.0f) {
            return;
        }
        heading = headingAlong(dx, dz);
        TURRET_TURN(effect, heading, size);
        off = angleDistance(effect->heading, heading);
        delay = player->gunFireRate[size];
        if (D_auto_80126058[size]) {
            delay = delay * D_auto_80126068[effect->shotIndex];
        }
        if (off < 0x1000) {
            f32 rate = delay;
            f32 pause = unitIsState2(unit) ? rate * 4.0f : rate;
            f64 wait = pause;
            f64 last = effect->respawnTick;
            f64 now = D_801B4AA8;

            if (TURRET_LOADED(effect, last, wait, now)) {
                f32 turned[4][4] = TURRET_IDENTITY;
                Vec3f muzzle;
                PointZX way;
                Vec3f offset;
                PointZX start;
                PointZX end;
                SegmentHit hit;
                u16 aimed;

                if (effect->aimDelay == 0) {
                    effect->aimDelay = 16;
                    TURRET_MUZZLE(effect, size, scale, muzzle);
                    start.x = muzzle.x;
                    start.z = muzzle.z;
                    end.x = unit->position[0];
                    end.z = unit->position[2];
                    if (!spatialRayCast((f32 *)&start, (f32 *)&end, 4, &hit, -1) || (u32)hit.object < 3 || (!((((QueryResult *)hit.object)->kind == 0 && ((EffectKind00 *)hit.object)->unit == unit)) && !((((QueryResult *)hit.object)->kind == 0x17 && ((EffectKind00 *)((EffectKind17 *)hit.object)->shieldedEffect)->unit == unit)))) {
                        effect->clearShot = 0;
                    } else {
                        effect->clearShot = 1;
                    }
                } else {
                    if (!effect->clearShot) {
                        return;
                    }
                    TURRET_MUZZLE(effect, size, scale, muzzle);
                    start.x = muzzle.x;
                    start.z = muzzle.z;
                    end.x = unit->position[0];
                    end.z = unit->position[2];
                }
                if (effect->clearShot) {
                    objectSetLinkIfEmpty(unit, effect);
                    if (off < 0x200) {
                        dx = unit->position[0] - muzzle.x;
                        dz = unit->position[2] - muzzle.z;
                        aimed = headingAlong(dx, dz);
                    } else {
                        aimed = effect->heading;
                    }
                    TURRET_FIRE(effect, player, size, muzzle, aimed, (void)0);
                    effect->respawnTick = D_801B4AA8;
                    if (D_auto_80126058[size]) {
                        effect->shotIndex = (effect->shotIndex + (!(randomNext() & 7) ? 2 : 1)) % 5;
                    }
                }
            }
        }
    } else if (effect->hitTick != -1 && D_801B4AA8 - effect->hitTick < 120) {
        s32 delay;
        u16 off;

        TURRET_TURN(effect, effect->hitHeading, size);
        off = angleDistance(effect->heading, effect->hitHeading);
        delay = player->gunFireRate[size];
        if (D_auto_80126058[size]) {
            delay /= 4;
        }
        if (off < 0x200) {
            f64 wait = delay;
            f64 last = effect->respawnTick;
            f64 now = D_801B4AA8;

            if (TURRET_LOADED(effect, last, wait, now)) {
            f32 turned[4][4] = TURRET_IDENTITY;
            Vec3f muzzle;
            PointZX way;
            Vec3f offset;
            PointZX start;
            u16 aimed;

            TURRET_MUZZLE(effect, size, scale, muzzle);
            start.x = muzzle.x;
            start.z = muzzle.z;
            aimed = effect->heading;
            TURRET_FIRE(effect, player, size, muzzle, aimed, TURRET_FORGET(effect, size));
            effect->respawnTick = D_801B4AA8;
            }
        }
    }
}

/**
 * Takes a hit on a turret. When it holds no more, it blows up and the player who hit it gets points by its kind.
 * @param effect the turret
 * @param sender the effect that hits
 * @param hit the report of the hit
 * @param result gets what the hitting effect does next
 */
void effectKind1BReportByKind(EffectKind1B *effect, EffectContact *sender, HitReport *hit, s32 *result) {
    PlayerRecord *winner;

    switch (sender->header.kind) {
    case 2:
    case 12:
    case 22:
    case 34:
    case 44:
        *result = 0;
        effect->remaining -= hit->damage;
        if (effect->remaining <= 0 && !(effect->state & 1)) {
            Vec3f position;
            Vec3f velocity = {0.0f, 15.0f, 0.0f};

            position.x = effect->point.x;
            position.y = 0.0f;
            position.z = effect->point.z;
            effectSpawnKind26(&position, 5);
            effectSpawnKind08((f32 *)&position, &velocity, 0, effect->heading, 0, 1.5f, D_80125FB0[effect->sizeIndex], 1, D_80126038[effect->sizeIndex],
                              playerGetRecord(effect->player)->soundClass);
            effect->state |= 1;
            winner = playerGetRecord(hit->player);
            if (winner->team != effect->team) {
                switch (effect->sizeIndex) {
                case 0:
                    playerRecordAddScore(winner, 100);
                    break;
                case 1:
                    playerRecordAddScore(winner, 500);
                    break;
                case 2:
                    playerRecordAddScore(winner, 1000);
                    break;
                case 3:
                    playerRecordAddScore(winner, 2500);
                    break;
                }
            }
        } else {
            switch ((s32)sender->header.kind) {
            case 2:
            case 12:
            case 34:
                if (hit->player != effect->player && effect->hitTick == -1) {
                    effect->hitTick = D_801B4AA8;
                    effect->hitHeading = hit->heading + 0x8000;
                }
                break;
            }
        }
        break;
    case 6:
    case 37:
        *result = 1;
        break;
    default:
        *result = 0;
        break;
    }
}
void objectReportValues(EffectKind1B *object, s32 arg1, s32 arg2, PositionReport *report)
{
    report->valid = 1;
    report->x = object->point.x;
    report->z = object->point.z;
}

/**
 * The heading that points against a ground offset, or 0 for no offset.
 * @param dx the offset along x
 * @param dz the offset along z
 * @return the heading in 1/65536 turns
 */
static inline s32 headingFromDelta(f32 dx, f32 dz) {
    if ((dx != 0.0f) | (dz != 0.0f)) {
        if (-dx < 0.0f) {
            return -angleFromRadiansLookup(-dz / sqrtf(dx * dx + dz * dz));
        }
        return angleFromRadiansLookup(-dz / sqrtf(dx * dx + dz * dz));
    }
    return 0;
}

/**
 * Throw the pieces of a turret away from what hit it.
 * @param effect the turret
 * @param dx the way to the hit along x
 * @param dz the way to the hit along z
 */
static inline void effectPlayImpact(EffectKind1B *effect, f32 dx, f32 dz) {
    f32 position[3];
    s32 angle = headingFromDelta(dx, dz);

    position[0] = effect->point.x;
    position[1] = 0.0f;
    position[2] = effect->point.z;
    effectSpawnModelDebris(D_auto_802D5A30[D_80125FB0[effect->sizeIndex]], position, 0,
                  effect->heading, 0, angle, playerGetRecord(effect->player)->soundClass);
}

/**
 * Damage a turret by a blast near it, the more the nearer, and blow it up when nothing is left of it.
 * @param effect the turret
 * @param unused not read
 * @param input the point of the blast
 * @param flags not read
 */
void effectKind1BApplyPointDamage(EffectKind1B *effect, s32 unused, s32 input, s32 flags) {
    PointZX *point = (PointZX *)input;
    f32 dx = point->x - effect->point.x;
    f32 dz = point->z - effect->point.z;
    f32 distance = sqrtf(dx * dx + dz * dz);
    s32 damage;

    if (distance > 4000.0f) {
        damage = 50;
    } else {
        damage = (s32)((1.0f - distance / 4000.0f) * 50.0f) + 50;
    }
    effect->remaining -= damage;
    if (effect->remaining <= 0) {
        effect->remaining = 0;
        effectPlayImpact(effect, dx, dz);
    }
}

/**
 * Damage a turret by a blast report, and blow it up when nothing is left of it.
 * @param effect the turret
 * @param unused not read
 * @param input the report
 */
void effectKind1BApplyImpact(EffectKind1B *effect, s32 unused, s32 input) {
    BlastReport *impact = (BlastReport *)input;

    effect->remaining -= impact->damage;
    if (effect->remaining <= 0) {
        effect->remaining = 0;
        effectPlayImpact(effect, impact->center.x - effect->point.x, impact->center.z - effect->point.z);
    }
}

void effectKind1BExplode(EffectKind1B *effect) {
    f32 position[3];
    Vec3f velocity = {0.0f, 15.0f, 0.0f};

    effect->remaining = 0;
    position[0] = effect->point.x;
    position[1] = 0.0f;
    position[2] = effect->point.z;
    effectSpawnKind26((Vec3f *)position, 5);
    effectSpawnKind08(position, &velocity, 0, effect->heading, 0, 1.5f,
                  D_80125FB0[effect->sizeIndex], 1, D_80126038[effect->sizeIndex],
                  playerGetRecord(effect->player)->soundClass);
    effect->state |= 0x11;
}

void effectKind1BReport(EffectKind1B *arg0, s32 arg1, u32 arg2, s32 arg3, PositionReport *arg4) {
    switch (arg2) {                                 /* irregular */
    case 0:
        effectKind1BReportByKind(arg0, (EffectContact *)arg1, (HitReport *)arg3, (s32 *)arg4);
        return;
    case 2:
        arg4->valid = 1;
        arg4->x = arg0->point.x;
        arg4->z = arg0->point.z;
        return;
    case 3:
        effectKind1BApplyPointDamage(arg0, 0, arg3, 0);
        break;
        return;
    case 7:
        effectKind1BApplyImpact(arg0, arg1, arg3);
        return;
    }
}

INCLUDE_DATA("span_1000", D_800A2F48);
