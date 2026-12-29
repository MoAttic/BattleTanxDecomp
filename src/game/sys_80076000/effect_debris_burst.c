#include "game/scene_visibility.h"
#include "include_asm.h"

#include "game/sys_80076000.h"
#include "shared/bt_span_1000_code_800f29f0.h"
#include "span_1000/code_8008f4ec.h"

/**
 * Create a flying debris model.
 * @param position where it starts
 * @param direction its direction, before scaling
 * @param arg2 the angle about x
 * @param arg3 the angle about y
 * @param arg4 the angle about z
 * @param scale the speed scale
 * @param arg6 which model
 * @param arg7 the flags
 * @param arg8 the size of the model
 * @param arg9 the animation frame
 * @return 0, or -1 when no effect is free
 */
static inline s32 spawnEffectKind08(Vec3f *position, Vec3f *direction, s16 arg2, s16 arg3, u16 arg4, f32 scale, s32 arg6,
                         u8 arg7, f32 arg8, s32 arg9)
{
    EffectKind08 *effect;

    effect = effectAllocate(1, 8, 0x40);
    if (effect == 0) {
        return -1;
    }
    effect->position = *position;
    effect->velocity = *direction;
    effect->scale = scale;
    effect->angleX = arg2;
    effect->angleY = arg3;
    effect->angleZ = arg4;
    effect->modelIndex = arg6;
    effect->flags = arg7;
    effect->frame = arg9;
    effect->modelScale = arg8;
    effect->velocity.x *= scale;
    effect->velocity.y *= scale;
    effect->velocity.z *= scale;
    return 0;
}
void effectSpawnDebrisBurst(Vec3f *position, s32 count, f32 scale, s32 arg3) {
    Vec3f dir;
    f32 horizontal;
    u16 yaw;
    u16 pitch;
    u16 rx;
    u16 ry;
    u16 rz;
    s32 i;

    for (i = 0; i < count; i++) {
        yaw = randomNext() % 0xFFFF;
        pitch = randomNext() & 0x1FFF;
        horizontal = angleSin(pitch);
        dir.x = horizontal * 9.0f * angleCos(yaw);
        dir.y = angleCos(pitch) * 9.0f;
        dir.z = horizontal * 9.0f * angleSin(yaw);
        rx = randomNext() % 0xFFFF;
        ry = randomNext() % 0xFFFF;
        rz = randomNext() % 0xFFFF;
        spawnEffectKind08(position, &dir, rx, ry, rz, scale, arg3, 0, 1.0f, 0);
    }
}

#include "ultra64.h"
#include "game/mapped_calls.h"
#include "game/mapped_data.h"
#include "shared/bt_span_1000_code_8008011c.h"

/**
 * Throw debris from random points of a ground quad.
 * @param corners the corners of the quad
 * @param count how many pieces
 * @param heading the middle of the directions
 * @param bottom the lowest start height
 * @param top the highest start height
 * @param scale the speed scale
 * @param model which model |
 */
void effectKind10SpawnDebris(PointZX *corners, s32 count, u16 heading, f32 bottom, f32 top, f32 scale, s32 model) {
    Vec3f position;
    Vec3f velocity;
    f32 originX = corners[0].x;
    f32 originZ = corners[0].z;
    f32 acrossX = corners[1].x - originX;
    f32 acrossZ = corners[1].z - originZ;
    f32 alongX = corners[3].x - originX;
    f32 alongZ = corners[3].z - originZ;
    f32 across;
    f32 along;
    u16 angleX;
    u16 angleY;
    u16 angleZ;
    u16 yaw;
    s32 i;

    for (i = 0; i < count; i++) {
        position.y = bottom + randomFloatScaled(top - bottom);
        across = randomFloatScaled(1.0f);
        along = randomFloatScaled(1.0f);
        position.x = originX + acrossX * across + alongX * along;
        position.z = originZ + acrossZ * across + alongZ * along;
        angleX = randomNext() % 0xFFFF;
        angleY = randomNext() % 0xFFFF;
        angleZ = randomNext() % 0xFFFF;
        yaw = heading + (randomNext() & 0xFFF) - 0x800;
        velocity.x = angleSin(yaw) * 9.0f;
        velocity.z = angleCos(yaw) * 9.0f;
        velocity.y = randomFloatScaled(4.5f) + 2.25f;
        spawnEffectKind08(&position, &velocity, angleX, angleY, angleZ, scale, model, 0, 1.0f, 0);
    }
}
#include "game/sys_80076000.h"
void vertexBoundsExtend(f32 *max, f32 *min, FrameVertex *vertices, s32 count) {
    s32 i;

    for (i = 0; i < count; i++) {
        if (vertices[i].ob[0] < min[0]) {
            min[0] = vertices[i].ob[0];
        }
        if (vertices[i].ob[1] < min[1]) {
            min[1] = vertices[i].ob[1];
        }
        if (vertices[i].ob[2] < min[2]) {
            min[2] = vertices[i].ob[2];
        }
        if (max[0] < vertices[i].ob[0]) {
            max[0] = vertices[i].ob[0];
        }
        if (max[1] < vertices[i].ob[1]) {
            max[1] = vertices[i].ob[1];
        }
        if (max[2] < vertices[i].ob[2]) {
            max[2] = vertices[i].ob[2];
        }
    }
}

#include "game/mapped_data.h"
#include "shared/bt_span_1000_code_800824e4.h"
#include "shared/bt_span_1000_code_8008b1f0.h"

typedef struct BoundsCommand {
    union {
        u32 word;
        struct {
            u8 op;
            u16 count;
        } fields;
    } head;
    FrameVertex *vertices;
} BoundsCommand;

/**
 * Find the center of the box around a model part.
 * @param scene the scene
 * @param part the model part
 * @param center where the center goes |
 */
inline void effectKind11ComputeBounds(Scene *scene, SceneModelPart *part, f32 *center) {
    Vec3f min = { 1000000.0f, 1000000.0f, 1000000.0f };
    Vec3f max = { -1000000.0f, -1000000.0f, -1000000.0f };
    BoundsCommand *start;
    s32 i;

    start = (BoundsCommand *)scene->parts + part->part;
    for (i = 0; start[i].head.word != 0xB8000000; i++) {
        if (start[i].head.fields.op == 4) {
            vertexBoundsExtend(&max, &min, start[i].vertices, start[i].head.fields.count >> 0xA);
        }
    }
    center[0] = (min.x + max.x) / 2.0f;
    center[1] = (min.y + max.y) / 2.0f;
    center[2] = (min.z + max.z) / 2.0f;
}

#include "game/effect_drawing.h"

/**
 * Throw one tumbling piece of a model.
 * @param position the origin of the model
 * @param roll the angle about z
 * @param heading the angle about y
 * @param pitch the angle about x
 * @param spinX the turn per frame about x
 * @param spinY the turn per frame about y
 * @param spinZ the turn per frame about z
 * @param direction the middle of the ground directions
 * @param coneMax the widest angle from straight up
 * @param coneMin the narrowest angle from straight up
 * @param speed the ground speed scale
 * @param part the model part, or NULL for none
 * @param frame the animation frame
 * @param flags bit 1 leaves a trail, bit 3 makes it fall slowly
 * @return 0, or -1 when no effect is free
 */
s32 effectSpawnKind11(f32 *position, u16 roll, u16 heading, u16 pitch, u16 spinX, u16 spinY, u16 spinZ, u16 direction,
                      u16 coneMax, u16 coneMin, f32 speed, SceneModelPart *part, s32 frame, u8 flags) {
    Vec3f offset;
    f32 matrix[4][4] = {
        { 1.0f, 0.0f, 0.0f, 0.0f },
        { 0.0f, 1.0f, 0.0f, 0.0f },
        { 0.0f, 0.0f, 1.0f, 0.0f },
        { 0.0f, 0.0f, 0.0f, 1.0f },
    };
    EffectKind11 *effect = effectAllocate(1, 0x11, sizeof(EffectKind11));
    u16 yaw;
    u16 cone;
    f32 horizontal;

    if (effect == NULL) {
        return -1;
    }
    effect->position = *(Vec3f *)position;
    effect->flags = flags;
    effect->spin[0] = spinX;
    effect->spin[1] = spinY;
    effect->spin[2] = spinZ;
    effect->part = part;
    effect->frame = frame;
    if (part != NULL) {
        effectKind11ComputeBounds(sceneGet(), part, &effect->pivot.x);
    } else {
        effect->pivot.x = 0.0f;
        effect->pivot.y = 0.0f;
        effect->pivot.z = 0.0f;
    }
    yaw = direction + (randomNext() & 0x1FFF) - 0x1000;
    cone = coneMin + randomNext() % (coneMax - coneMin);
    horizontal = angleSin(cone);
    if (flags & 8) {
        effect->velocity.y = (randomFloatScaled(0.2f) + 0.9f) * -2.0f;
        effect->velocity.x = angleSin(yaw) * 2.5f * (randomFloatScaled(0.2f) + 0.9f);
        effect->velocity.z = angleCos(yaw) * 2.5f * (randomFloatScaled(0.2f) + 0.9f);
    } else {
        effect->velocity.x = horizontal * 8.0f * angleSin(yaw) * speed;
        effect->velocity.y = angleCos(cone) * 8.0f;
        effect->velocity.z = horizontal * 8.0f * angleCos(yaw) * speed;
    }
    matrixFromEulerAngles16(matrix, pitch, heading, roll);
    matrixTransformPoint(matrix, &effect->pivot, &offset);
    effect->position.x += offset.x;
    effect->position.y += offset.y;
    effect->position.z += offset.z;
    effect->pivot.x = -effect->pivot.x;
    effect->pivot.y = -effect->pivot.y;
    effect->pivot.z = -effect->pivot.z;
    effect->rotation[0] = roll;
    effect->rotation[1] = heading;
    effect->rotation[2] = pitch;
    if (flags & 8) {
        effect->position.y -= randomFloatScaled(30.0f);
    }
    return 0;
}
#include <ultra64.h>
#include "shared/bt_records.h"
#include "shared/bt_externs.h"

void effectUpdateEmber(EffectKind11 *d, s32 *state) {
    u8 flags;

    if (d->flags & 8) {
        if (!(randomNext() & 0xF)) {
            d->velocity.x = -d->velocity.x;
            d->velocity.z = -d->velocity.z;
        }
    } else {
        d->velocity.y -= 0.25f;
    }
    flags = d->flags;
    d->position.x += d->velocity.x;
    d->position.y += d->velocity.y;
    d->position.z += d->velocity.z;
    if (flags & 2) {
        d->flags = flags ^= 4;
        if (flags & 4) {
            effectSpawnKind26(&d->position.x, (flags & 0x10) ? 0x19 : 0x15);
        }
    }
    if ((!(d->velocity.y < 0.0f) || (!(d->flags & 1) && ((d->flags & 0xA) || (randomNext() & 7)))) && (d->position.y > 0.0f)) {
        d->rotation[0] += d->spin[0];
        d->rotation[1] += d->spin[1];
        d->rotation[2] += d->spin[2];
        return;
    }
    *state = 2;
}
#include "shared/bt_span_1000_code_8008011c.h"

void objectDrawTransformed(EffectKind11 *obj) {
    ViewMatrix xf = D_80071C04;
    s32 session;

    if (obj->part != 0) {
        session = sceneGet();
        objectBuildTransformSinCos(&xf, &obj->pivot, &obj->position, obj->rotation[2], obj->rotation[1], obj->rotation[0]);
        sceneQueuePointForVisibleViews((Scene *)session, (SceneModelPart *)obj->part, &xf, &obj->position, obj->frame);
    }
}
#include "shared/bt_span_1000_code_80107168.h"

#include "game/world_data.h"

/**
 * Break a map object apart: blast, sound, and one flying piece for each part of its broken model.
 * @param effect the effect
 * @param state where the new state of the effect goes |
 */
void effectKind12Update(EffectKind12 *effect, s32 *state) {
    Vec3f position;
    QueryResult *hits[32];
    char request[32];
    char reply[16];
    PointZX center;
    s32 count;
    s32 i;
    Scene *scene;
    SceneObject *object;
    SceneModelRef *model;
    SceneModelRange *group;

    position.x = effect->x;
    position.y = 0.0f;
    position.z = effect->z;
    if (!(effect->options & 1)) {
        s32 hit;

        if (effect->options & 0x10) {
            if (!(effect->options & 8)) {
                center.x = position.x;
                center.z = position.z;
                effectSpawnKind26(&position, 0x16);
                effectBroadcastRadius(effect, &center, 108.0f, 20.0f, 0xFF);
            }
        } else {
            effectSpawnKind26(&position, 5);
        }
        spatialQueryBox(&D_803B8254[effect->record].box, 0x100, hits, &count);
        for (hit = 0; hit < count; hit++) {
            if ((u32)hits[hit] >= 4 && D_802C3804[hits[hit]->kind].callback != 0) {
                D_802C3804[hits[hit]->kind].callback(hits[hit], (QueryObject *)effect, 0, request, reply);
            }
        }
    }
    if ((effect->options & 4) && !(effect->options & 8)) {
        effectSpawnKind26(&position, 0x14);
        soundSetVolumeByNearestPlayer(4, position.x, position.z);
    }
    effect->options &= ~8;
    scene = sceneGet();
    object = &scene->objects[effect->object];
    if (object->alternateModel != -1) {
        SceneModelRange *range = &scene->objectModels[object->alternateModel];

        model = &scene->modelRefs[range->first + 1];
    } else {
        model = &scene->modelRefs[object->model];
    }
    group = &scene->modelGroups[model->first];
    if (effect->aimed) {
        for (i = 0; i < group->count; i++) {
            s32 frame = object->flags & 0xF;

            if (frame >= 14) {
                frame = 0;
            }
            effectSpawnKind11(&position.x, 0, object->heading, 0, randomNext() % 1280, randomNext() % 1280, randomNext() % 1280,
                              effect->heading, 0x4000, 0x2000, 2.0f, &scene->modelParts[group->first + i], frame,
                              effect->options & 1);
        }
    } else {
        for (i = 0; i < group->count; i++) {
            s32 frame = object->flags & 0xF;
            s32 spinX;
            s32 spinY;
            s32 spinZ;
            s32 direction;
            s32 flags;

            if (frame >= 14) {
                frame = 0;
            }
            spinX = (randomNext() % 1280) & 0xFFFF;
            spinY = (randomNext() % 1280) & 0xFFFF;
            spinZ = (randomNext() % 1280) & 0xFFFF;
            direction = (randomNext() % 0xFFFF) & 0xFFFF;
            if (!(effect->options & 1)) {
                flags = randomNext() % (gameModeGet() * 8) == 0 ? 2 : 0;
            } else {
                flags = 1;
            }
            effectSpawnKind11(&position.x, 0, object->heading, 0, spinX, spinY, spinZ, direction, 0x2000, 0, 1.0f,
                              &scene->modelParts[group->first + i], frame, flags);
        }
    }
    spatialRecordRemove(effect->record);
    *state = 2;
    object->flags &= 0xF;
}
#include "game/sys_80076000.h"
#include "shared/bt_span_1000_code_800f29f0.h"

void effectSpawnSpinBurst(f32 *arg0, s32 count) {
    s32 i;

    for (i = 0; i < count; i++) {
        effectSpawnKind11(arg0, 0, 0, 0, randomNext() % 1280, randomNext() % 1280, randomNext() % 1280, randomNext() % 65535,
                          0x2000, 0, 1.0f, NULL, 0, 0x12);
    }
}

/**
 * Throw every part of a model in one direction.
 * @param model which model
 * @param position the origin of the model
 * @param roll the angle about z
 * @param heading the angle about y
 * @param pitch the angle about x
 * @param direction the ground direction
 * @param frame the animation frame |
 */
void effectSpawnModelDebris(s32 model, f32 *position, u16 roll, u16 heading, u16 pitch, u16 direction, s32 frame) {
    Scene *scene = sceneGet();
    SceneModelRef *ref = &scene->modelRefs[model];
    SceneModelRange *group = &scene->modelGroups[ref->first];
    s32 i;

    for (i = 0; i < group->count; i++) {
        effectSpawnKind11(position, roll, heading, pitch, randomNext() % 1280, randomNext() % 1280, randomNext() % 1280,
                          direction, 0x4000, 0x2000, 2.0f, &scene->modelParts[group->first + i], frame, 0);
    }
}

/**
 * Throw every part of a model up and to all sides.
 * @param model which model
 * @param position the origin of the model
 * @param roll the angle about z
 * @param heading the angle about y
 * @param pitch the angle about x
 * @param frame the animation frame
 * @param flags the flags of each piece, or 0 for a trail on one in eight |
 */
void effectSpawnModelDebrisAt(s32 model, f32 *position, u16 roll, u16 heading, u16 pitch, s32 frame, u8 flags) {
    Scene *scene = sceneGet();
    SceneModelRef *ref = &scene->modelRefs[model];
    SceneModelRange *group = &scene->modelGroups[ref->first];
    s32 spinX;
    s32 spinY;
    s32 spinZ;
    s32 direction;
    s32 i;

    for (i = 0; i < group->count; i++) {
        spinX = (randomNext() % 1280) & 0xFFFF;
        spinY = (randomNext() % 1280) & 0xFFFF;
        spinZ = (randomNext() % 1280) & 0xFFFF;
        direction = (randomNext() % 0xFFFF) & 0xFFFF;
        effectSpawnKind11(position, roll, heading, pitch, spinX, spinY, spinZ, direction, 0x2000, 0, 1.0f,
                          &scene->modelParts[group->first + i], frame, flags ? flags : (randomNext() & 7) == 0 ? 2 : 0);
    }
}
#include "shared/bt_span_1000_code_8008f248.h"
#include <PR/abi.h>
#include "shared/bt_span_1000_code_8008b1f0.h"
#include "span_1000/code_8008f4ec.h"

/* effectAllocate: types.abi.declared: reuse existing C; propagated semantic conflicts remain named */
/* spatialRecordInsert: types.abi.declared: reuse existing C; propagated semantic conflicts remain named; types.abi.draft_words: complete O32 argument slots, including caller stack operands */

/* types.abi.stack_argument: spatialRecordInsert: stack16: all mapped call sites prove the operand */
/* types.abi.stack_argument: spatialRecordInsert: stack20: all mapped call sites prove the operand */
/* types.abi.stack_argument: spatialRecordInsert: stack24: all mapped call sites prove the operand */
                                                  /* size = 0x50 */

s32 effectSpawnKind12(s32 arg0, s32 arg1, s32 arg2, u16 arg3, s32 arg4, s32 arg5, s32 arg6, s32 arg7, s8 arg8) {
    EffectKind12 *effect;

    effect = effectAllocate(0, 0x12, 0x20);
    if (effect == 0) {
        return -1;
    }
    effect->object = arg0;
    effect->options = arg8;
    effect->record = spatialRecordInsert((s32) effect, arg1, arg2, arg4, arg5, arg6, arg7, (arg8 & 1) ? 0x20 : 0xF95F, arg3 & 0xFFFF);
    effect->x = arg1;
    effect->z = arg2;
    effect->aimed = 0;
    return 0;
}

void effectFillReport(EffectKind12 *effect, void *unused1, void *unused2, PositionReport *report)
{
    report->valid = 1;
    report->x = effect->x;
    report->z = effect->z;
}
void effectAimAtTarget(EffectKind12 *entity, s32 unused, f32 *target) {
    f32 dx = target[1] - (f32)entity->x;
    f32 dz = target[0] - (f32)entity->z;

    if ((dx != 0.0f) | (dz != 0.0f)) {
        entity->aimed = 1;
        if (-dx < 0.0f) {
            entity->heading = -angleFromRadiansLookup(-dz / sqrtf(dx * dx + dz * dz));
        } else {
            entity->heading = angleFromRadiansLookup(-dz / sqrtf(dx * dx + dz * dz));
        }
    }
    entity->options |= 8;
    effectMoveToFreeList(entity);
}
void effectAimAtPoint(EffectKind12 *mover, s32 unused, PointZX *point) {
    f32 dy = point->x - (f32)mover->x;
    f32 dx = point->z - (f32)mover->z;
    s16 heading;

    if (dy != 0.0f || dx != 0.0f) {
        mover->aimed = 1;
        if (-dy < 0.0f) {
            heading = -angleFromRadiansLookup(-dx / sqrtf(dy * dy + dx * dx));
        } else {
            heading = angleFromRadiansLookup(-dx / sqrtf(dy * dy + dx * dx));
        }
        mover->heading = heading;
    }
    effectMoveToFreeList(mover);
}
