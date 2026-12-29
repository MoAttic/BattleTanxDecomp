#include "game/scene_visibility.h"
#include "game/scene_records.h"
#include "ultra64.h"
#include "game/sys_80076000.h"
#include "game/mapped_calls.h"
#include "game/mapped_data.h"
#include "span_1000/code_8008f4ec.h"
#include "shared/bt_span_1000_code_8008011c.h"
#include "shared/bt_span_1000_code_800f29f0.h"
#include "include_asm.h"

INCLUDE_DATA("span_1000", D_800F2004);

#include "game/sys_80076000.h"
#include "shared/bt_span_1000_code_8008011c.h"
#include "shared/bt_span_1000_code_80091a60.h"
#include "shared/bt_unit.h"
#include "span_1000/code_8008f4ec.h"
#include "shared/bt_externs.h"
static inline void releaseGate(EffectKind21 *effect)
{
    SceneObject *object = &sceneGet()->objects[effect->slot];
    if ((object->flags & 15) == 15) object->flags &= 240;
    effectMoveToFreeList(effect);
}
void effectGateHandleEvent(EffectKind21 *effect, void *sender, void *input, void *output)
{
    struct QueryResult *message = sender;
    s32 *result = output;
    CombatUnit *unit;
    s32 now;
    switch (message->kind) {
    case 2:
    case 12:
    case 22:
    case 34:
        if (effect->flags & 4) break;
        effect->flags |= 2;
        releaseGate(effect);
        *result = 0;
        break;
    case 0:
        if (effect->hits != 0) {
            unit = message->object;
            unit->pitchVelocity -= 6.0;
            if (effect->hits & 1) unit->rollVelocity -= 2.0f;
            else unit->rollVelocity += 2.0f;
            effect->hits--;
            if (effect->hits == 0) modeFlagsClear(effect->record, 0x10);
            *result = 0;
            break;
        }
        if (effect->count == 0) {
            releaseGate(effect);
            effect->flags |= 4;
            sceneGet()->objects[effect->slot].flags &= 15;
            now = D_801B4AA8;
            if (effect->lastTick + 10 < now) {
                *result = 5;
                effect->lastTick = now;
                break;
            }
        } else {
            now = D_801B4AA8;
            if (effect->lastTick + 10 < now) {
                *result = 4;
                effect->lastTick = now;
                break;
            }
        }
        *result = 1;
        break;
    default:
        *result = 1;
        break;
    }
}

void effectReportObjectPosition(void *arg0, s32 unused1, s32 unused2, void *arg3) {
    void *temp_v0;

    if (!((*(u8 *)((u8 *)(arg0) + 0xC)) & 4)) {
        (*(s8 *)((u8 *)(arg3) + 0)) = 1;
        temp_v0 = (*(s32 *)((u8 *)(sceneGet()) + 0x568)) + ((*(s32 *)((u8 *)(arg0) + 0x20)) * 0x58);
        (*(f32 *)((u8 *)(arg3) + 8)) = (f32) (*(f32 *)((u8 *)(temp_v0) + 0x4C));
        (*(f32 *)((u8 *)(arg3) + 4)) = (f32) (*(f32 *)((u8 *)(temp_v0) + 0x48));
    }
}
void effectGateHandleHitA(EffectKind21 *effect, void *sender, void *input, void *output) {
    SceneObject *object;
    f32 *point = input;
    f32 dx, dz;

    if (effect->flags & 4) {
        return;
    }
    effect->flags |= 3;
    object = &sceneGet()->objects[effect->slot];
    dx = point[1] - object->x;
    dz = point[0] - object->z;
    if ((dx != 0.0f) | (dz != 0.0f)) {
        effect->flags |= 8;
        if (-dx < 0.0f) {
            effect->heading = -angleFromRadiansLookup(-dz / sqrtf(dx * dx + dz * dz));
        } else {
            effect->heading = angleFromRadiansLookup(-dz / sqrtf(dx * dx + dz * dz));
        }
    }
    releaseGate(effect);
}
void effectGateHandleHitB(EffectKind21 *effect, void *sender, void *input) {
    SceneObject *object;
    f32 *point = input;
    f32 dx, dz;

    if (effect->flags & 4) {
        return;
    }
    effect->flags |= 3;
    object = &sceneGet()->objects[effect->slot];
    dx = point[1] - object->x;
    dz = point[0] - object->z;
    if ((dx != 0.0f) | (dz != 0.0f)) {
        effect->flags |= 8;
        if (-dx < 0.0f) {
            effect->heading = -angleFromRadiansLookup(-dz / sqrtf(dx * dx + dz * dz));
        } else {
            effect->heading = angleFromRadiansLookup(-dz / sqrtf(dx * dx + dz * dz));
        }
    }
    releaseGate(effect);
}
#include "shared/bt_span_1000_code_8008011c.h"
#include "shared/bt_span_1000_code_8008b1f0.h"
#include "game/sys_80076000.h"
void effectKind21Report(EffectKind21 *effect, void *sender, u32 message, void *input, PositionReport *report)
{
    SceneObject *object;
    switch (message) {
    case 0:
        effectGateHandleEvent(effect, sender, input, report);
        return;
    case 2:
        if (!(effect->flags & 4)) {
            report->valid = 1;
            object = &sceneGet()->objects[effect->slot];
            report->x = object->x;
            report->z = object->z;
        }
        return;
    case 3:
        effectGateHandleHitA(effect, 0, input, 0);
        return;
    case 7:
        effectGateHandleHitB(effect, sender, input);
        break;
    }
}

#include <ultra64.h>
#include "game/sys_80076000.h"
void effectTickSoundTimer(EffectKind0C *effect, s32 *state)
{
    f32 remaining = effect->remaining - 275.0;
    s32 sound;

    effect->remaining = remaining;
    if (remaining <= 0.0f) {
        sound = effect->sound;
        if (sound != -1) {
            soundPlayEffectSlot(sound, 0);
        }
        *state = 2;
    }
}


/* The matrices that change nothing. */
static const EffectMatrix16 identityMatrix = {
    {{1.0f, 0.0f, 0.0f, 0.0f}, {0.0f, 1.0f, 0.0f, 0.0f}, {0.0f, 0.0f, 1.0f, 0.0f}, {0.0f, 0.0f, 0.0f, 1.0f}}
};

static const ViewMatrix identityView = {
    {{1.0f, 0.0f, 0.0f, 0.0f}, {0.0f, 1.0f, 0.0f, 0.0f}, {0.0f, 0.0f, 1.0f, 0.0f}, {0.0f, 0.0f, 0.0f, 1.0f}}, NULL
};

/**
 * Draw the line of an instant shot for each view that sees it.
 * @param effect the shot |
 */
void effectKind0CDraw(EffectKind0C *effect) {
    PointZX point;
    EffectMatrix16 matrix = identityMatrix;
    ViewMatrix rotated = identityView;
    PointZX corners[4];
    Scene *scene;

    matrix.m[2][2] = effect->remaining;
    matrixRotateYByAngle(matrix.m, rotated.matrix, effect->angle);
    vec3CopyToUnk30(&rotated, &effect->position);
    scene = sceneGet();
    point.x = effect->position.x;
    point.z = effect->position.z;
    corners[0].x = effect->position.x;
    corners[0].z = effect->position.z;
    corners[2].x = effect->position.x + angleSin(effect->angle) * effect->remaining;
    corners[2].z = effect->position.z + angleCos(effect->angle) * effect->remaining;
    corners[1].x = corners[0].x;
    corners[1].z = corners[2].z;
    corners[3].x = corners[2].x;
    corners[3].z = corners[0].z;
    sceneQueueQuadForVisibleViews((s32)scene, D_auto_802D5A44, (s32)&rotated, 3, 0, corners, 4);
}

void effectKind04Spawn(void *, f32, f32, s32, s32);
#include "game/contact_data.h"
#include "shared/bt_span_1000_code_8008f248.h"

/* The answer of a thing that does not answer. */
static const EffectReply noReply = {1, 0, 0, 0};

/**
 * Fire a shot that hits at once, and draw its line.
 * @param origin where it starts
 * @param heading the heading
 * @param player who fires it
 * @param impact which hit effect it leaves
 * @param damage the damage
 * @param bounces how often it may be thrown back or split
 * @param ignored the owner to leave out
 * @param direct nonzero when a player's own unit fires it
 * @return 0, or -1 when no effect is free
 */
s32 effectKind0CSpawn(Vec3f *origin, u16 heading, u8 player, s16 impact, s32 damage, s32 bounces, s32 ignored, u8 direct) {
    f32 from[2];
    f32 to[2];
    SegmentHit hit;
    EffectKind0C *effect;
    s32 met;
    s32 done = 0;

    if (bounces <= 0) {
        return -1;
    }
    effect = effectAllocate(1, 0xC, sizeof(EffectKind0C));
    if (effect == NULL) {
        return -1;
    }
    effect->angle = heading + 0x8000;
    effect->player = player;
    effect->sound = -1;
    from[1] = origin->x;
    from[0] = origin->z;
    to[1] = from[1] + angleSin(heading) * 4000.0f;
    to[0] = from[0] + angleCos(heading) * 4000.0f;
    do {
        met = spatialRayCast(from, to, 4, &hit, ignored);
        if (met) {
            if ((u32)hit.object >= 4) {
                HitReport report;
                EffectReply reply;
                Vec3f start;

                reply = noReply;
                report.position.x = hit.x;
                report.position.y = origin->y;
                report.position.z = hit.z;
                report.heading = heading;
                report.player = player;
                report.damage = damage;
                report.direct = direct;
                if (D_802C3804[((QueryResult *)hit.object)->kind].callback) {
                    D_802C3804[((QueryResult *)hit.object)->kind].callback((QueryResult *)hit.object, (QueryObject *)effect, 0, &report, &reply);
                }
                switch ((u32)reply.code) {
                case 0:
                    done = 1;
                    break;
                case 1:
                    from[1] = hit.x + angleSin(heading);
                    from[0] = hit.z + angleCos(heading);
                    met = 0;
                    if ((from[1] - to[1]) * (from[1] - to[1]) + (from[0] - to[0]) * (from[0] - to[0]) < 100.0f) {
                        done = 1;
                    }
                    break;
                case 2:
                    hit.y = origin->y;
                    done = 1;
                    effectKind04Spawn(&hit.x, hit.normalX, hit.normalZ, (s32)hit.object, sceneTableEntryResolve());
                    break;
                case 7:
                    start.y = origin->y;
                    start.x = hit.x + angleSin(reply.heading);
                    start.z = hit.z + angleCos(reply.heading);
                    effectKind0CSpawn(&start, reply.heading, 0xFF, impact, damage, bounces - 1, -1, direct);
                    met = 0;
                    done = 1;
                    to[1] = hit.x;
                    to[0] = hit.z;
                    break;
                }
            } else {
                done = 1;
                hit.y = origin->y;
                if ((s32)hit.object != 1) {
                    effectKind04Spawn(&hit.x, hit.normalX, hit.normalZ, (s32)hit.object, sceneTableEntryResolve());
                }
                if ((s32)hit.object == 2) {
                    playerShowTimedMessage(playerGetRecord(effect->player), 0x25, 3.0f);
                }
            }
        } else {
            done = 1;
        }
    } while (!done);
    if (met) {
        hit.y = origin->y;
        effectSpawnKind26((Vec3f *)&hit.x, impact);
        if (impact == 8) {
            effect->sound = 11;
        }
        to[1] = hit.x;
        to[0] = hit.z;
        if (bounces > 16) {
            Vec3f spark;
            s32 facing;
            u16 angle;

            if (hit.normalX < 0.0f) {
                facing = -angleFromRadiansLookup(hit.normalZ);
            } else {
                facing = angleFromRadiansLookup(hit.normalZ);
            }
            angle = facing + (randomNext() & 0x1FFF) - 0x1000;
            spark.y = origin->y;
            spark.x = hit.x + angleSin(angle);
            spark.z = hit.z + angleCos(angle);
            effectSpawnKind0D(&spark, angle, player, impact, damage, bounces - 1, ignored, randomNext() % 3);
            angle = facing + (randomNext() & 0xFFF) - 0x800;
            spark.x = hit.x + angleSin(angle);
            spark.z = hit.z + angleCos(angle);
            effectSpawnKind0D(&spark, angle, player, impact, damage, bounces - 1, ignored, randomNext() % 3);
        }
    }
    effect->remaining = effect->distance = sqrtf((to[1] - origin->x) * (to[1] - origin->x) + (to[0] - origin->z) * (to[0] - origin->z));
    effect->position.x = to[1];
    effect->position.y = origin->y;
    effect->position.z = to[0];
    return 0;
}
#include "shared/bt_span_1000_code_8008b1f0.h"
#include "game/sys_80076000.h"
#include "span_1000/code_8008f4ec.h"





s32 effectSpawnKind0D(Vec3f *pos, u16 heading, u8 player, s16 impactVariant, s32 damage, s32 bounces,
                         s32 ignored, s32 delay)
{
    EffectKind0D *effect;

    effect = effectAllocate(1, 0xD, sizeof(EffectKind0D));
    if (effect == 0) {
        return -1;
    }
    effect->position.x = pos->x;
    effect->position.y = pos->y;
    effect->position.z = pos->z;
    effect->heading = heading;
    effect->player = player;
    effect->impactVariant = impactVariant;
    effect->damage = damage;
    effect->bounces = bounces;
    effect->ignored = ignored;
    effect->delay = delay;
    return 1;
}

#include "shared/bt_records.h"
#include "shared/bt_externs.h"

void effectTickSpawnDelay(EffectKind0D *spawn, s32 *state)
{
    if (spawn->delay == 0) {
        effectKind0CSpawn(&spawn->position, spawn->heading, spawn->player, spawn->impactVariant, spawn->damage,
                      spawn->bounces, spawn->ignored, 1);
        *state = 2;
        return;
    }
    spawn->delay--;
}
#include "game/sys_80076000.h"
void effectKind23Update(EffectKind23 *effect, s32 *state)
{
    effect->age--;
    if (effect->age == 0) {
        *state = 2;
    }
}

/**
 * Draw a streak that fades with its age.
 * @param header the streak |
 */
void effectKind23Draw(EffectHeader *header) {
    f32 width = 1.0f;
    f32 length = 1.0f;
    PointZX point;
    ViewMatrix matrix = identityView;
    u32 color[2];
    EffectKind23 *effect = (EffectKind23 *)header;
    Scene *scene;
    u8 age, life;

    switch (effect->mode) {
    case 0:
        age = effect->age;
        life = effect->life;
        width = (f32)age / (f32)life * 0.9 + 0.1;
        if (age < life / 2) {
            return;
        }
        length = ((f32)life - (f32)age) / (f32)(life / 2);
        break;
    case 1:
        length = 1.0f;
        width = (f32)effect->age / effect->life;
        break;
    }
    matrix.matrix[3][0] = effect->position.x;
    matrix.matrix[3][1] = effect->position.y;
    matrix.matrix[3][2] = effect->position.z;
    matrix.matrix[2][0] = length * (effect->end.x - effect->position.x);
    matrix.matrix[2][1] = length * (effect->end.y - effect->position.y);
    matrix.matrix[2][2] = length * (effect->end.z - effect->position.z);
    matrix.matrix[1][0] = effect->axisB[0] * width;
    matrix.matrix[1][1] = effect->axisB[1] * width;
    matrix.matrix[1][2] = effect->axisB[2] * width;
    matrix.matrix[0][0] = effect->axisA[0] * width;
    matrix.matrix[0][1] = effect->axisA[1] * width;
    matrix.matrix[0][2] = effect->axisA[2] * width;
    scene = sceneGet();
    point.x = effect->position.x;
    point.z = effect->position.z;
    color[0] = 0xFA000000;
    color[1] = (effect->red << 24) | (effect->green << 16) | (effect->blue << 8) | 255;
    sceneQueueModelPartsMasked(scene, D_auto_802D5A44, &matrix, 3, 0, sceneSphereVisibleMask(scene, point.x, point.z, 1.0f), color, 1,
                               &D_80125808);
}

/**
 * Draw a streak between two points for a while.
 * @param start one end
 * @param end the other end
 * @param life how long it stays
 * @param mode 0 to run along the line and 1 to fade in place
 * @param red the red part of the color
 * @param green the green part
 * @param blue the blue part |
 */
void effectKind23Spawn(Vec3f *start, Vec3f *end, s32 life, s32 mode, u8 red, u8 green, u8 blue) {
    Vec3f along;
    PointZX flat;
    f32 length, reach, y, up;
    EffectKind23 *effect = effectAllocate(1, 0x23, sizeof(EffectKind23));

    if (effect == NULL) {
        return;
    }
    effect->position = *start;
    effect->end = *end;
    effect->age = effect->life = life;
    effect->mode = mode;
    effect->red = red;
    effect->green = green;
    effect->blue = blue;
    along.x = effect->end.x - effect->position.x;
    along.y = effect->end.y - effect->position.y;
    along.z = effect->end.z - effect->position.z;
    length = sqrtf(along.x * along.x + along.y * along.y + along.z * along.z);
    if (length == 0.0f) {
        return;
    }
    along.x /= length;
    along.y /= length;
    along.z /= length;
    flat.x = effect->end.x - effect->position.x;
    flat.z = effect->end.z - effect->position.z;
    reach = sqrtf(flat.x * flat.x + flat.z * flat.z);
    if (reach == 0.0f) {
        return;
    }
    flat.x /= reach;
    flat.z /= reach;
    effect->axisB[0] = -flat.z;
    effect->axisB[1] = 0.0f;
    effect->axisB[2] = flat.x;
    y = along.y;
    up = sqrtf(1.0f - y * y);
    effect->axisA[0] = -along.x * y;
    effect->axisA[1] = up;
    effect->axisA[2] = -along.z * y;
}
#include "game/sys_80076000.h"
void effectSpawnSparkBurst(f32 *origin, u8 byte0, u8 byte1, u8 byte2) {
    f32 range = 100.0f;
    f32 offset = 50.0f;
    f32 position[3];
    s32 i;
    for (i = 0; i < 15; i++) {
        position[0] = origin[0] + randomFloatScaled(range) - offset;
        position[1] = origin[1] + randomFloatScaled(range) - offset;
        position[2] = origin[2] + randomFloatScaled(range) - offset;
        effectKind23Spawn(origin, position, 12, 0, byte0, byte1, byte2);
    }
}

void effectUpdateSparkDrift(void *arg0, s32 *result) {
    EffectKind24 *effect = arg0;
    Vec3f position;
    f32 offset;
    f32 range = 24.0f;

    effect->velocity.y -= 0.45f;
    position.x = effect->position.x + effect->velocity.x + randomFloatScaled(range) - (offset = 12.0f);
    position.y = effect->position.y + effect->velocity.y + randomFloatScaled(range) - offset;
    position.z = effect->position.z + effect->velocity.z + randomFloatScaled(range) - offset;
    effectKind23Spawn(&effect->position, &position, sizeof(position), 1,
                  effect->red, effect->green, effect->blue);
    effect->position = position;
    if (effect->position.y < 0.0f) {
        *result = 2;
    }
}
s32 effectSpawnKind24(Vec3f *a, Vec3f *b, s32 arg2, s32 arg3, u8 arg4)
{
    EffectKind24 *effect = effectAllocate(1, 0x24, 0x28);

    if (effect == 0) {
        return -1;
    }
    effect->position = *a;
    effect->velocity = *b;
    effect->red = arg2;
    effect->green = arg3;
    effect->blue = arg4;
    return 0;
}
#include "shared/bt_span_1000_code_800f29f0.h"

void effectSpawnColorSparks(Vec3f *origin) {
    Vec3f velocity;
    EffectKind24 *effect;
    f64 scale;
    f32 sinPitch;
    u16 yaw;
    u16 pitch;
    s8 red;
    s8 green;
    s8 blue;
    s32 i;

    scale = 10.0;
    for (i = 1; i < 7; i++) {
        yaw = randomNext() % 65535;
        pitch = randomNext() & 0x1FFF;
        sinPitch = angleSin(pitch);
        velocity.x = sinPitch * scale * angleSin(yaw);
        velocity.y = angleCos(pitch) * scale;
        velocity.z = sinPitch * scale * angleCos(yaw);
        red = (i & 1) ? -6 : 0;
        green = (i & 2) ? -6 : 0;
        blue = (i & 4) ? -6 : 0;
        effect = effectAllocate(1, 0x24, 0x28);
        if (effect != 0) {
            effect->position = *origin;
            effect->velocity = velocity;
            effect->red = red;
            effect->green = green;
            effect->blue = blue;
        }
    }
}
