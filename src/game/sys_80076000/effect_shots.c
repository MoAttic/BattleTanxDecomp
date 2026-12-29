#include "game/scene_calls.h"
#include "ultra64.h"
#include "game/sys_80076000.h"
#include "game/mapped_calls.h"
#include "game/mapped_data.h"
#include "shared/bt_externs.h"
#include "span_1000/code_8008f4ec.h"
#include "shared/bt_span_1000_code_8008011c.h"
#include "include_asm.h"
#include "shared/bt_span_1000_code_8008b1f0.h"
#include "game/effect_callbacks.h"
#include <PR/abi.h>
#include "shared/bt_span_1000_code_800f29f0.h"
#include "shared/bt_span_1000_code_8010527c.h"
#include "shared/bt_records.h"

/**
 * The display list of the marks that shots leave on walls.
 * @return TODO
 */
inline s32 sceneTableEntryResolve(void)
{
    u8 *context;
    u8 *table;
    u8 *group;
    u8 *entry;
    context = sceneGet();
    table = *(u8 **)(context + 0x570) + D_802D5A36 * 0xC;
    group = *(u8 **)(context + 0x574) + *(u16 *)(table + 2) * 4;
    entry = *(u8 **)(context + 0x578) + *(u16 *)(group + 2) * 0xC;
    return *(s32 *)(context + 0x580) + *(s32 *)(entry + 4) * 8;
}

#include "game/effect_drawing.h"
#include "shared/bt_span_1000_code_80094704.h"
#include "shared/bt_span_1000_code_8008f248.h"
s32 pointInsideBounds(f32, f32);
void effectKind04Spawn(void *, f32, f32, s32, s32);

/* The answer of a thing that does not answer. */
static const EffectReply noReply = {1, 0, 0, 0};

/**
 * Move a shell on, and settle what it hits.
 * @param header the shell
 * @param state where the new state of the effect goes |
 */
void effectKind02Update(EffectHeader *header, s32 *state) {
    EffectKind02 *effect = (EffectKind02 *)header;
    SegmentHit hit;
    Vec3f trail;
    f32 to[2];
    f32 from[2];
    HitReport report;
    EffectReply reply;
    s32 stopped = 0;
    s32 loud = 1;

    if (--effect->ticksLeft > 0) {
        from[1] = effect->position.x;
        from[0] = effect->position.z;
        to[1] = effect->position.x + effect->velocity.x * D_801257B0;
        to[0] = effect->position.z + effect->velocity.z * D_801257B0;
        effect->velocity.x += effect->acceleration.x * D_801257B0;
        effect->velocity.z += effect->acceleration.z * D_801257B0;
        if (effect->mode != 1) {
            trail.x = to[1];
            trail.y = effect->position.y;
            trail.z = to[0];
            if (effect->trailVariant) {
                effectSpawnKind26(&trail, effect->trailVariant);
            }
        }
        if (spatialRayCast(from, to, 4, &hit, effect->ignored)) {
            hit.y = effect->position.y - 5.0f + randomFloatScaled(10.0f);
            if ((u32)hit.object >= 4) {
                if ((s32)hit.object != effect->ignored) {
                    reply = noReply;
                    report.position.x = hit.x;
                    report.position.y = hit.y;
                    report.position.z = hit.z;
                    report.heading = effect->heading;
                    report.damage = effect->damage;
                    report.player = effect->player;
                    report.direct = effect->direct;
                    if (D_802C3804[((QueryResult *)hit.object)->kind].callback) {
                        D_802C3804[((QueryResult *)hit.object)->kind].callback((QueryResult *)hit.object, (QueryObject *)effect, 0, &report, &reply);
                    }
                    switch ((u32)reply.code) {
                    case 0:
                        stopped = 1;
                        break;
                    case 6:
                        stopped = 1;
                        loud = 0;
                        break;
                    case 2:
                        stopped = 1;
                        if (effect->mode != 1) {
                            effectKind04Spawn(&hit.x, hit.normalX, hit.normalZ, (s32)hit.object, sceneTableEntryResolve());
                        }
                        break;
                    case 7: {
                        f32 speed;

                        effect->heading = reply.heading;
                        speed = sqrtf(effect->velocity.x * effect->velocity.x + effect->velocity.z * effect->velocity.z);
                        effect->velocity.x = speed * angleSin((u16)effect->heading);
                        effect->velocity.z = speed * angleCos((u16)effect->heading);
                        effect->acceleration.x = 0.0f;
                        effect->acceleration.z = 0.0f;
                        effect->player = 0xFF;
                        to[1] = effect->position.x;
                        to[0] = effect->position.z;
                        effect->ignored = (s32)hit.object;
                        break;
                    }
                    }
                }
            } else {
                stopped = 1;
                if (effect->mode != 1 && (s32)hit.object != 1) {
                    effectKind04Spawn(&hit.x, hit.normalX, hit.normalZ, 0, sceneTableEntryResolve());
                }
                if ((s32)hit.object == 2) {
                    playerShowTimedMessage(playerGetRecord(effect->player), 0x25, 3.0f);
                }
            }
        }
        if (stopped) {
            *state = 2;
            if (loud) {
                if (effect->mode == 1) {
                    soundSetVolumeByNearestPlayer(D_auto_80125CD0[randomNext() & 3], hit.x, hit.z);
                } else if ((u32)hit.object >= 4 && ((QueryResult *)hit.object)->kind == 0) {
                    soundSetVolumeByNearestPlayer(14, hit.x, hit.z);
                } else {
                    soundSetVolumeByNearestPlayer(3, hit.x, hit.z);
                }
                switch (effect->mode) {
                case 0: {
                    f32 speed = sqrtf(effect->velocity.x * effect->velocity.x + effect->velocity.z * effect->velocity.z);

                    hit.x -= effect->velocity.x * 35.0f / speed;
                    hit.z -= effect->velocity.z * 35.0f / speed;
                    effectSpawnKind26((Vec3f *)&hit.x, 11);
                    break;
                }
                case 2:
                    effectSpawnKind26((Vec3f *)&hit.x, 9);
                    break;
                case 1:
                    if ((u32)hit.object < 3 || ((QueryResult *)hit.object)->kind != 0) {
                        f32 speed = sqrtf(effect->velocity.x * effect->velocity.x + effect->velocity.z * effect->velocity.z);
                        hit.x -= effect->velocity.x * 35.0f / speed;
                        hit.z -= effect->velocity.z * 35.0f / speed;
                    }
                    effectSpawnKind26((Vec3f *)&hit.x, 23);
                    break;
                }
            }
        } else {
            effect->position.x = to[1];
            effect->position.z = to[0];
            if (!pointInsideBounds(to[1], to[0])) {
                *state = 2;
            }
        }
    } else {
        *state = 2;
    }
}
/* The matrix that changes nothing. */
static const ViewMatrix identityView = {
    {{1.0f, 0.0f, 0.0f, 0.0f}, {0.0f, 1.0f, 0.0f, 0.0f}, {0.0f, 0.0f, 1.0f, 0.0f}, {0.0f, 0.0f, 0.0f, 1.0f}}, NULL
};

void effectPlaceModelKindA(void *arg0) {
    f32 point[2];
    ViewMatrix matrix;
    s32 scene;

    matrix = identityView;
    if ((*(s16 *)((u8 *)(arg0) + 0x2E)) == 1) {
        targetSetRotationBasis(matrix.matrix, (*(f32 *)((u8 *)(arg0) + 0xC)), (*(f32 *)((u8 *)(arg0) + 0x10)), (*(f32 *)((u8 *)(arg0) + 0x14)), (s32) (*(u16 *)((u8 *)(arg0) + 0x28)));
        scene = (s32)sceneGet();
        point[1] = (*(f32 *)((u8 *)(arg0) + 0xC));
        point[0] = (*(f32 *)((u8 *)(arg0) + 0x14));
        sceneDrawModelIfVisible(scene, D_auto_802D5A78, (s32)&matrix, 3, 0, point);
    }
}
#include "span_1000/code_8008f4ec.h"
#include "shared/bt_records.h"
#include "shared/bt_externs.h"

s32 effectSpawnKind02(f32 *pos, f32 *velocity, f32 *acceleration, s16 heading, u8 player,
                                u8 damage, u16 mode, u16 trailVariant, s32 ignored, u8 direct)
{
    EffectKind02 *effect;

    effect = effectAllocate(1, 2, sizeof(EffectKind02));
    if (effect == 0) {
        return -1;
    }
    effect->direct = direct;
    effect->mode = mode;
    effect->trailVariant = trailVariant;
    effect->position.x = pos[0];
    effect->position.y = pos[1];
    effect->position.z = pos[2];
    effect->velocity.x = velocity[1];
    effect->velocity.z = velocity[0];
    effect->acceleration.x = acceleration[1];
    effect->acceleration.z = acceleration[0];
    effect->damage = damage;
    effect->heading = heading;
    effect->ticksLeft = 0x70;
    effect->player = player;
    effect->ignored = ignored;
    return 0;
}
s32 cameraAttachEffectOnce(PlayerRecord *);

/**
 * Move a missile on, steer it by the pad of its player, and settle what it hits.
 * @param effect the missile
 * @param state where the new state of the effect goes |
 */
void effectKind16Update(EffectKind16 *effect, s32 *state) {
    SegmentHit hit;
    Vec3f trail;
    f32 to[2];
    f32 from[2];
    HitReport report;
    EffectReply reply;
    PlayerRecord *player = playerGetRecord(effect->player);
    ButtonState *pad;
    s32 stopped = 0;
    s32 loud = 1;

    if (--effect->ticksLeft > 0) {
        if (effect->flying) {
            pad = NULL;
            if (effect->steered) {
                pad = controllerReadMirrored(effect->player);
                if (pad->released & player->controlFlags[1]) {
                    effect->steered = 0;
                    if (!player->isAi && player->camera.anchor == &effect->header) {
                        cameraAttachEffectOnce(player);
                    }
                } else {
                    effect->angle -= (u32)((s8)pad->stickX * 10 * D_801257B0);
                    effect->roll = (u32)(-(s8)pad->stickX * 10 * D_801257B0);
                }
            }
            from[1] = effect->pos.x;
            from[0] = effect->pos.z;
            to[1] = effect->pos.x + effect->speed * angleSin(effect->angle) * D_801257B0;
            to[0] = effect->pos.z + effect->speed * angleCos(effect->angle) * D_801257B0;
            trail.x = to[1];
            trail.y = effect->pos.y;
            trail.z = to[0];
            if (effect->armed) {
                trail.x += angleSin(effect->angle) * -45.0f;
                trail.z += angleCos(effect->angle) * -45.0f;
            }
            if (effect->trailVariant) {
                effectSpawnKind26(&trail, effect->trailVariant);
            }
            if (spatialRayCast(from, to, 4, &hit, effect->ignored)) {
                hit.y = effect->pos.y - 5.0f + randomFloatScaled(10.0f);
                if ((u32)hit.object >= 4) {
                    reply = noReply;
                    report.position.x = hit.x;
                    report.position.y = hit.y;
                    report.position.z = hit.z;
                    report.heading = effect->angle;
                    report.damage = effect->damage;
                    report.player = effect->player;
                    report.direct = 1;
                    if (D_802C3804[((QueryResult *)hit.object)->kind].callback) {
                        D_802C3804[((QueryResult *)hit.object)->kind].callback((QueryResult *)hit.object, (QueryObject *)effect, 0, &report, &reply);
                    }
                    switch ((u32)reply.code) {
                    case 0:
                    case 7:
                        stopped = 1;
                        break;
                    case 6:
                        stopped = 1;
                        loud = 0;
                        break;
                    case 2:
                        stopped = 1;
                        effectKind04Spawn(&hit.x, hit.normalX, hit.normalZ, (s32)hit.object, sceneTableEntryResolve());
                        break;
                    }
                } else {
                    stopped = 1;
                    if ((s32)hit.object != 1) {
                        effectKind04Spawn(&hit.x, hit.normalX, hit.normalZ, 0, sceneTableEntryResolve());
                    }
                    if ((s32)hit.object == 2) {
                        playerShowTimedMessage(playerGetRecord(effect->player), 0x25, 3.0f);
                    }
                }
            }
            if (stopped) {
                effect->ticksLeft = 15;
                effect->flying = 0;
                if (loud) {
                    if ((u32)hit.object >= 4 && ((QueryResult *)hit.object)->kind == 0) {
                        soundSetVolumeByNearestPlayer(14, hit.x, hit.z);
                    } else {
                        soundSetVolumeByNearestPlayer(3, hit.x, hit.z);
                    }
                    effectSpawnKind26((Vec3f *)&hit.x, 11);
                }
            } else if (!pointInsideBounds(to[1], to[0])) {
                effectSpawnKind26(&effect->pos, 11);
                *state = 2;
            } else {
                effect->pos.x = to[1];
                effect->pos.z = to[0];
            }
            if (effect->steered && effect->shotsLeft > 0 && (pad->pressed & player->controlFlags[0])) {
                if (effectKind0CSpawn(&effect->pos, effect->angle, effect->player, 18, effect->damage, 5, (s32)effect, 1) >= 0) {
                    soundSetVolumeByNearestPlayer(9, effect->pos.x, effect->pos.z);
                    effect->shotsLeft--;
                }
            }
        }
    } else {
        *state = 2;
    }
    if (*state == 2 && !player->isAi && player->camera.anchor == &effect->header) {
        cameraAttachEffectOnce(player);
    }
}
void effectDrawKind16Model(void *object) {
    f32 point[2];
    ViewMatrix matrix = identityView;
    EffectMatrix16 rotated;
    u8 *arg0 = object;
    s32 scene;

    if ((*(u8 *)((u8 *)(arg0) + 0x24)) != 0) {
        vec3CopyToUnk30(matrix.matrix, arg0 + 0xC);
        matrixRotateZByAngle(matrix.matrix, rotated.m, ~((*(u16 *)((u8 *)(arg0) + 0x1E)) * 6) & 0xFFFF);
        matrixRotateYByAngle((f32 (*)[4]) rotated.m, matrix.matrix, (*(u16 *)((u8 *)(arg0) + 0x1C)));
        if (((*(u8 *)((u8 *)(arg0) + 0x46)) != 0) && ((*(s16 *)((u8 *)(arg0) + 0x44)) >= 0)) {
            matrixScaleRows(matrix.matrix, 1.6f, 1.6f, 1.6f);
        }
        scene = (s32)sceneGet();
        point[1] = *(f32 *)(arg0 + 0xC);
        point[0] = *(f32 *)(arg0 + 0x14);
        sceneDrawModelIfVisible(scene, D_auto_802D5AB2, (s32)&matrix, 3, (D_801B4AA8 / 8) % 2, point);
    }
}
#include "shared/bt_span_1000_code_8008b1f0.h"
#include "game/sys_80076000.h"
#include "game/view_transform.h"
#include "span_1000/code_8008f4ec.h"









/* The same for a plain matrix. */
static const EffectMatrix16 identityMatrix = {
    {{1.0f, 0.0f, 0.0f, 0.0f}, {0.0f, 1.0f, 0.0f, 0.0f}, {0.0f, 0.0f, 1.0f, 0.0f}, {0.0f, 0.0f, 0.0f, 1.0f}}
};

EffectKind16 *effectSpawnKind16(Vec3f *pos, f32 speed, u16 angle, u8 player, u8 damage, u16 arg5, u8 useLocalPoints,
                                   Vec3f *start, Vec3f *end, s32 arg9, s16 arg10)
{
    EffectMatrix16 rotation;
    EffectMatrix16 inverse;
    Vec3f startOffset;
    Vec3f endOffset;
    EffectKind16 *e;

    e = effectAllocate(1, 0x16, 0x48);
    if (e == 0) {
        return 0;
    }
    e->trailVariant = arg5;
    e->pos.x = pos->x;
    e->pos.y = pos->y;
    e->pos.z = pos->z;
    if (arg10 != 0) {
        f32 divisor = 2.5f;

        if (arg10 < 0) {
            divisor = 1.5f;
        }
        e->speed = speed / divisor;
    } else {
        e->speed = speed;
    }
    e->damage = damage;
    e->angle = angle;
    e->ticksLeft = arg10 ? 8000 : 400;
    e->player = player;
    e->steered = 1;
    e->flying = 1;
    e->roll = 0;
    e->ignored = arg9;
    e->shotsLeft = arg10;
    e->armed = arg10 != 0;
    if (useLocalPoints) {
        rotation = identityMatrix;
        inverse = identityMatrix;
        matrixRotateZByAngle(&rotation, &inverse, ~(e->roll * 3));
        matrixRotateYByAngle(&inverse, &rotation, e->angle);
        matrixTranspose3x3(rotation.m, inverse.m);
        startOffset.x = start->x - e->pos.x;
        startOffset.y = start->y - e->pos.y;
        startOffset.z = start->z - e->pos.z;
        endOffset.x = end->x - e->pos.x;
        endOffset.y = end->y - e->pos.y;
        endOffset.z = end->z - e->pos.z;
        matrixRotateVector(&inverse, &startOffset, &e->localStart);
        matrixRotateVector(&inverse, &endOffset, &e->localEnd);
    }
    return e;
}

void recordBuildRotationMatrix(EffectKind16 *record, s32 unused1, s32 unused2, void *target)
{
    EffectMatrix16 matrix;

    vec3CopyToUnk30(target, &record->pos.x);
    matrixRotateZByAngle(target, &matrix, ~(record->roll * 3) & 0xFFFF);
    matrixRotateYByAngle(&matrix, target, record->angle);
}
void recordBuildRotationMatrixIfEnabled(EffectKind16 *record, s32 unused, s32 enabled,
                                       s32 unused3, void *target)
{
    EffectMatrix16 matrix;

    if (enabled == 1) {
        vec3CopyToUnk30(target, &record->pos.x);
        matrixRotateZByAngle(target, &matrix, ~(record->roll * 3) & 0xFFFF);
        matrixRotateYByAngle(&matrix, target, record->angle);
    }
}
/**
 * Fire a ray that keeps its speed, and find out how far it can go.
 * @param origin where it starts
 * @param direction the velocity over the ground
 * @param speed the speed
 * @param angle the heading
 * @param player who fires it
 * @param damage the damage
 * @param mode 1 for a drawn shot, else a trail
 * @param trailVariant which trail
 * @param owner the owner to leave out
 * @param enabled nonzero when a player's own unit fires it
 * @return 0, or -1 when no effect is free
 */
inline s32 effectSpawnRay(Vec3f *origin, PointZX *direction, f32 speed, s16 angle, u8 player,
                  u8 damage, u16 mode, u16 trailVariant, s32 owner, u8 enabled) {
    RayEffect *effect = effectAllocate(1, 0x22, sizeof(RayEffect));
    f32 start[2], end[2];
    SegmentHit hit;

    if (effect == NULL) {
        return -1;
    }
    effect->enabled = enabled != 0;
    effect->mode = mode;
    effect->trailVariant = trailVariant;
    effect->position.x = origin->x;
    effect->position.y = origin->y;
    effect->position.z = origin->z;
    effect->velocity.x = direction->x;
    effect->velocity.z = direction->z;
    effect->speed = speed;
    effect->damage = damage;
    effect->angle = angle;
    effect->ticksLeft = 0x70;
    effect->player = player;
    effect->ignored = owner;
    effect->travelled = 0;
    effect->range = 10000000.0f;
    start[1] = origin->x;
    start[0] = origin->z;
    end[1] = origin->x + angleSin((u16)angle) * 10000.0;
    end[0] = origin->z + angleCos((u16)angle) * 10000.0;
    if (spatialRayCast(start, end, 4, &hit, effect->ignored)) {
        effect->range = sqrtf((hit.x - start[1]) * (hit.x - start[1]) + (hit.z - start[0]) * (hit.z - start[0]));
    }
    return 0;
}

#include "game/contact_data.h"

/**
 * Move a ray on, and settle what it hits; a mirror sends off a new one.
 * @param header the ray
 * @param state where the new state of the effect goes |
 */
void effectKind22Update(EffectHeader *header, s32 *state) {
    RayEffect *effect = (RayEffect *)header;
    SegmentHit hit;
    Vec3f trail;
    f32 to[2];
    f32 from[2];
    HitReport report;
    EffectReply reply;
    s32 stopped = 0;
    s32 loud = 1;

    if (--effect->ticksLeft > 0) {
        from[1] = effect->position.x;
        from[0] = effect->position.z;
        to[1] = effect->position.x + effect->velocity.x * D_801257B0;
        to[0] = effect->position.z + effect->velocity.z * D_801257B0;
        effect->travelled += effect->speed * D_801257B0;
        if (effect->mode != 1) {
            trail.x = to[1];
            trail.y = effect->position.y;
            trail.z = to[0];
            if (effect->trailVariant) {
                effectSpawnKind26(&trail, effect->trailVariant);
            }
        }
        if (spatialRayCast(from, to, effect->travelled > effect->range ? 4 : 0x400, &hit, effect->ignored)) {
            hit.y = effect->position.y - 5.0f + randomFloatScaled(10.0f);
            if ((u32)hit.object >= 4) {
                reply = noReply;
                report.position.x = hit.x;
                report.position.y = hit.y;
                report.position.z = hit.z;
                report.heading = effect->angle;
                report.damage = effect->damage;
                report.player = effect->player;
                report.direct = effect->enabled & 1;
                if (D_802C3804[((QueryResult *)hit.object)->kind].callback) {
                    D_802C3804[((QueryResult *)hit.object)->kind].callback((QueryResult *)hit.object, (QueryObject *)effect, 0, &report, &reply);
                }
                switch ((u32)reply.code) {
                case 0:
                    stopped = 1;
                    break;
                case 6:
                    stopped = 1;
                    loud = 0;
                    break;
                case 2:
                    stopped = 1;
                    if (effect->mode != 1) {
                        effectKind04Spawn(&hit.x, hit.normalX, hit.normalZ, (s32)hit.object, sceneTableEntryResolve());
                    }
                    break;
                case 7: {
                    Vec3f origin;
                    PointZX direction;

                    origin.x = hit.x;
                    origin.y = effect->position.y;
                    origin.z = hit.z;
                    direction.x = effect->speed * angleSin(reply.heading);
                    direction.z = effect->speed * angleCos(reply.heading);
                    effectSpawnRay(&origin, &direction, effect->speed, reply.heading, 0xFF, effect->damage, effect->mode,
                                   effect->trailVariant, (s32)hit.object, 0);
                    *state = 2;
                    return;
                }
                }
            } else {
                stopped = 1;
                if (effect->mode != 1 && (s32)hit.object != 1) {
                    effectKind04Spawn(&hit.x, hit.normalX, hit.normalZ, 0, sceneTableEntryResolve());
                }
                if ((s32)hit.object == 2) {
                    playerShowTimedMessage(playerGetRecord(effect->player), 0x25, 3.0f);
                }
            }
        }
        if (stopped) {
            *state = 2;
            if (loud) {
                if (effect->mode == 1) {
                    soundSetVolumeByNearestPlayer(D_auto_80125CD0[randomNext() & 3], hit.x, hit.z);
                } else if ((u32)hit.object >= 4 && ((QueryResult *)hit.object)->kind == 0) {
                    soundSetVolumeByNearestPlayer(14, hit.x, hit.z);
                } else {
                    soundSetVolumeByNearestPlayer(3, hit.x, hit.z);
                }
                switch (effect->mode) {
                case 0:
                    hit.x -= effect->velocity.x * 35.0f / effect->speed;
                    hit.z -= effect->velocity.z * 35.0f / effect->speed;
                    effectSpawnKind26((Vec3f *)&hit.x, 11);
                    break;
                case 2:
                    effectSpawnKind26((Vec3f *)&hit.x, 9);
                    break;
                case 1:
                    if ((u32)hit.object < 3 || ((QueryResult *)hit.object)->kind != 0) {
                        hit.x -= effect->velocity.x * 35.0f / effect->speed;
                        hit.z -= effect->velocity.z * 35.0f / effect->speed;
                    }
                    effectSpawnKind26((Vec3f *)&hit.x, 23);
                    break;
                }
            }
        } else {
            effect->position.x = to[1];
            effect->position.z = to[0];
            if (!pointInsideBounds(to[1], to[0])) {
                *state = 2;
            }
        }
    } else {
        *state = 2;
    }
}
void effectPlaceModelKindB(void *arg0) {
    f32 point[2];
    ViewMatrix matrix;
    s32 scene;

    matrix = identityView;
    if ((*(u8 *)((u8 *)(arg0) + 0x34)) == 1) {
        targetSetRotationBasis(matrix.matrix, (*(f32 *)((u8 *)(arg0) + 0xC)), (*(f32 *)((u8 *)(arg0) + 0x10)), (*(f32 *)((u8 *)(arg0) + 0x14)), (s32) (*(u16 *)((u8 *)(arg0) + 0x30)));
        scene = (s32)sceneGet();
        point[1] = (*(f32 *)((u8 *)(arg0) + 0xC));
        point[0] = (*(f32 *)((u8 *)(arg0) + 0x14));
        sceneDrawModelIfVisible(scene, D_auto_802D5A78, (s32)&matrix, 3, 0, point);
    }
}
INCLUDE_DATA("span_1000", D_8008EC78);
