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

#include "shared/bt_span_1000_code_8008f248.h"
#include <ultra64.h>
#include "span_1000/code_8008f4ec.h"

struct FrameVertex;

/**
 * Weigh a moment of a span on a parabola.
 *
 * @behavior Return 256 times one minus the square of the distance from the end over the square of the duration, so
 * the weight is 0 at elapsed 0 and 256 when elapsed equals the duration.
 *
 * @param elapsed time passed since the start of the span
 * @param duration length of the span, not zero
 * @return weight in 1/256 steps
 */
inline s32 fadeParabolaWeight(s32 elapsed, s32 duration) {
    s32 remaining = duration - elapsed;

    return ((duration * duration - remaining * remaining) << 8) / (duration * duration);
}


/*
 * Copies the two 16-bit fields at offsets 8 and 0xA from one structure to
 * another.  Both loads are `lhu` and both stores are `sh`, which fixes the
 * fields as unsigned 16-bit halfwords, and the single register reused for both
 * copies is what a named temporary variable produces.
 */



inline void recordCopyUnk8UnkA(FrameVertex *src, FrameVertex *dst) {
    unsigned short value;

    value = src->tc[0];
    dst->tc[0] = value;
    value = src->tc[1];
    dst->tc[1] = value;
}

struct E;




/* pairArrayCopy -- copies the pair of halfwords at 0x8 and 0xA from each of n 16-byte records to another array. */


inline void pairArrayCopy(int n, FrameVertex *src, FrameVertex *dst) {
    int i;
    for (i = 0; i < n; i++) {
        dst[i].tc[0] = src[i].tc[0];
        dst[i].tc[1] = src[i].tc[1];
    }
}

#include "game/mapped_data.h"

inline void displayListCopyVertexTexCoords(Gfx *from, Gfx *to) {
    FrameVertex *vertices;
    FrameVertex *copy;
    s32 count;
    s32 offset;
    s32 i, k;

    for (i = 0; from[i].words.w0 != 0xB8000000; i++) {
        if (*(u8 *)&from[i] == 4) {
            vertices = (FrameVertex *)from[i].words.w1;
            offset = (u8 *)vertices - (u8 *)from;
            count = from[i].dma.len >> 10;
            copy = (FrameVertex *)((u8 *)to + offset);
            for (k = 0; k < count; k++) {
                recordCopyUnk8UnkA(&vertices[k], &copy[k]);
            }
        }
    }
}

#include "game/sys_80076000.h"
#include "shared/bt_records.h"
#include "shared/bt_externs.h"

inline void colorPointLerp(s32 t, FrameVertex *start, FrameVertex *end, FrameVertex *out)
{
    out->ob[0] = start->ob[0] + (((end->ob[0] - start->ob[0]) * t) >> 8);
    out->ob[1] = start->ob[1] + (((end->ob[1] - start->ob[1]) * t) >> 8);
    out->ob[2] = start->ob[2] + (((end->ob[2] - start->ob[2]) * t) >> 8);
    out->cn[0] = start->cn[0] + (((s32)(end->cn[0] - start->cn[0]) * t) >> 8);
    out->cn[1] = start->cn[1] + (((s32)(end->cn[1] - start->cn[1]) * t) >> 8);
    out->cn[2] = start->cn[2] + (((s32)(end->cn[2] - start->cn[2]) * t) >> 8);
}

inline void colorPointLerpArray(s32 t, s32 count, FrameVertex *start, FrameVertex *end, FrameVertex *out)
{
    s32 i;

    for (i = 0; i < count; i++) {
        out[i].ob[0] = start[i].ob[0] + (((end[i].ob[0] - start[i].ob[0]) * t) >> 8);
        out[i].ob[1] = start[i].ob[1] + (((end[i].ob[1] - start[i].ob[1]) * t) >> 8);
        out[i].ob[2] = start[i].ob[2] + (((end[i].ob[2] - start[i].ob[2]) * t) >> 8);
        out[i].cn[0] = start[i].cn[0] + (((s32)(end[i].cn[0] - start[i].cn[0]) * t) >> 8);
        out[i].cn[1] = start[i].cn[1] + (((s32)(end[i].cn[1] - start[i].cn[1]) * t) >> 8);
        out[i].cn[2] = start[i].cn[2] + (((s32)(end[i].cn[2] - start[i].cn[2]) * t) >> 8);
    }
}

#ifdef NON_MATCHING
/* Intermediate frames keep the destination texture coordinates and alpha.
 * The low half of the shifted product also handles descending components. */
static s16 sceneBlendComponent(s32 from, s32 to, s32 weight) {
    return from + (((u32)(to - from) * weight) >> 8);
}

void modelBlendVertices(s32 weight, Gfx *start, Gfx *end, Gfx *output) {
    Vtx *vertices;
    s32 i, offset;

    if (weight == 0) {
        for (i = 0; start[i].words.w0 != 0xB8000000; i++) {
            if (*(u8 *)&start[i] == G_VTX) {
                vertices = (Vtx *)start[i].words.w1;
                offset = (u8 *)vertices - (u8 *)start;
                bcopy(vertices, (u8 *)output + offset, (start[i].dma.len >> 10) * sizeof(Vtx));
            }
        }
    } else if (weight == 256) {
        for (i = 0; start[i].words.w0 != 0xB8000000; i++) {
            if (*(u8 *)&end[i] == G_VTX) {
                vertices = (Vtx *)end[i].words.w1;
                offset = (u8 *)vertices - (u8 *)end;
                bcopy(vertices, (u8 *)output + offset, (end[i].dma.len >> 10) * sizeof(Vtx));
            }
        }
    } else {
        for (i = 0; start[i].words.w0 != 0xB8000000; i++) {
            if (*(u8 *)&start[i] == G_VTX) {
                vertices = (Vtx *)start[i].words.w1;
                offset = (u8 *)vertices - (u8 *)start;
                colorPointLerpArray(weight, start[i].dma.len >> 10, (FrameVertex *)vertices, (FrameVertex *)((u8 *)end + offset),
                                    (FrameVertex *)((u8 *)output + offset));
            }
        }
    }
}
#else
INCLUDE_ASM("span_1000", modelBlendVertices);
#endif
inline EffectKind13 *effectKind13Create(s32 model, s32 transform, s32 point)
{
    EffectKind13 *effect;

    effect = effectAllocate(0, 0x13, sizeof(EffectKind13));
    if (effect == 0) {
        return 0;
    }
    effect->model = model;
    effect->transform = transform;
    effect->point = point;
    return effect;
}
#include "shared/bt_span_1000_code_80091a60.h"
#include "shared/bt_span_1000_code_8008011c.h"
#include "shared/bt_span_1000_code_80091a60.h"
#include "shared/bt_navigation_mesh.h"
#include "game/sys_80076000.h"
/* effectFinishReturn2 -- stores 2 through its second argument and returns 2. */

int effectFinishReturn2(void *unused, int *out) {
    *out = 2;
    return 2;
}

void sceneStartEffectFromRecord(EffectKind13 *arg0) {
    sceneDrawModelIfSphereVisible(sceneGet(), arg0->model, 0, arg0->transform, 6, 0, arg0->point, 150.0f);
}

EffectKind09 *effectSpawnKind09(s32 index, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6, u16 heading, u8 flags)
{
    EffectKind09 *effect;
    Scene *context;
    SceneModelRange *slot;
    SceneObject *entry;

    effect = effectAllocate(0, 9, 0x20);
    if (effect == 0) {
        return 0;
    }
    effect->flags = flags;
    effect->object = index;
    context = sceneGet();
    entry = &context->objects[effect->object];
    slot = &context->objectModels[entry->alternateModel];
    effect->record = spatialRecordInsert(effect, arg1, arg2, arg3, arg4, arg5, arg6, 0x56, heading);
    {
        EffectKind09 *e = effect;
        u8 v = slot->count;
        e->step = 0;
        e->tick = 0;
        e->ramsLeft = 0xA;
        e->contactTick = 0;
        e->stepCount = v;
        return e;
    }
}
EffectKind05 *effectSpawnKind05Sprite(s32 group, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6, u16 arg7,
                                 s32 flags, u8 arg9) {
    EffectKind05 *effect;
    Scene *tables;
    SceneObject *groupInfo;
    SceneModelRange *set;
    s16 attr;
    u8 mode;

    effect = effectAllocate(0, 5, 0x28);
    mode = flags;
    if (effect == 0) {
        return 0;
    }
    effect->object = group;
    tables = sceneGet();
    groupInfo = &tables->objects[effect->object];
    set = &tables->objectModels[groupInfo->alternateModel];
    effect->record = spatialRecordInsert(effect, arg1, arg2, arg3, arg4, arg5, arg6, 0xF85F, arg7);
    if (flags & 8) {
        effect->stepCount = set->count - 2;
    } else if (flags & 4) {
        effect->stepCount = set->count - 1;
    } else {
        effect->stepCount = set->count;
    }
    attr = (-((mode & 0x20) == 0) & 0x11) | 1;
    effect->step = 0;
    effect->tick = 0;
    effect->flags = mode;
    effect->remaining = attr;
    effect->drawing = 0;
    effect->smoke = 0;
    effect->explosive = arg9;
    return effect;
}
static inline SceneModelRange *modelGroup(Scene *scene, s32 model) {
    SceneModelRef *ref = &scene->modelRefs[model];

    return &scene->modelGroups[ref->first];
}

void effectKind09Update(EffectKind09 *effect, s32 *result) {
    Scene *scene;
    SceneObject *object;
    SceneModelRange *models;
    SceneModelRange *current;
    SceneModelRange *start;
    SceneModelRange *end;
    SceneModelRef *refs;
    SceneModelRef *shownRef;
    SceneModelRef *next;
    SceneModelRef *last;
    s32 i;
    s32 left;
    SceneModelPart *from;
    SceneModelPart *to;
    s32 full;
    s16 weight;

    if (effect->flags & 2) {
        Vec3f position;
        s32 model;

        scene = sceneGet();
        object = &scene->objects[effect->object];
        models = &scene->objectModels[object->alternateModel];
        position.x = object->x;
        position.y = 0.0f;
        position.z = object->z;
        if (models->count >= 3) {
            model = models->first + 2;
        } else {
            model = models->first;
        }
        if (effect->flags & 8) {
            effectSpawnModelDebris(model, &position, 0, object->heading, 0, effect->heading, object->flags & 15);
        } else {
            effectSpawnModelDebrisAt(model, &position, 0, object->heading, 0, object->flags & 15, 0);
        }
        object->flags &= 15;
        spatialRecordRemove(effect->record);
        *result = 2;
        return;
    }
    effect->tick++;
    full = 225;
    left = 15 - effect->tick;
    weight = (full - left * left) * 256 / full;
    scene = sceneGet();
    object = &scene->objects[effect->object];
    models = &scene->objectModels[object->alternateModel];
    refs = scene->modelRefs;
    shownRef = &refs[object->model];
    next = &refs[models->first + (u8)effect->step];
    last = &refs[models->first + (u8)effect->step + 1];
    current = &scene->modelGroups[shownRef->first];
    start = &scene->modelGroups[next->first];
    end = &scene->modelGroups[last->first];
    if (current->count != start->count || current->count != end->count) {
        return;
    }
    if (effect->tick == 1) {
        Vec3f position;

        soundSetVolumeByNearestPlayer(2, object->x, object->z);
        position.x = object->x;
        position.z = object->z;
        position.y = 0.0f;
        effectSpawnKind26(&position, 7);
        for (i = 0; i < current->count; i++) {
            s32 shown = end->first + i;
            s32 hidden = current->first + i;

            from = &scene->modelParts[shown];
            to = &scene->modelParts[hidden];
            to->frame = from->frame;
            to->animation = from->animation;
        }
    }
    for (i = 0; i < current->count; i++) {
        SceneModelPart *before;

        to = &scene->modelParts[current->first + i];
        before = &scene->modelParts[start->first + i];
        from = &scene->modelParts[end->first + i];
        modelBlendVertices(weight, &((Gfx *)scene->parts)[before->part], &((Gfx *)scene->parts)[from->part], &((Gfx *)scene->parts)[to->part]);
    }
    if (effect->tick == 15) {
        effect->tick = 0;
        effect->step++;
        modeFlagsClear(effect->record, 0x44);
        *result = 1;
        object->kind = 0x1C;
    }
}

#include <ultra64.h>
#include "shared/bt_player.h"

void quadScaleAboutCenter(PlayerPoint *point) {
    f32 x, z;
    s32 i;

    x = (point[0].x + point[1].x + point[2].x + point[3].x) / 4.0f;
    z = (point[0].z + point[1].z + point[2].z + point[3].z) / 4.0f;
    for (i = 0; i < 4; i++) {
        point[i].x = x + (point[i].x - x) * 1.1f;
        point[i].z = z + (point[i].z - z) * 1.1f;
    }
}

void effectScaleExtents(QueryBox *effect)
{
    f32 scale;

    scale = 1.2f;
    effect->minX = (s32)(effect->minX * scale);
    effect->maxX = (s32)(effect->maxX * scale);
    effect->minZ = (s32)(effect->minZ * scale);
    effect->maxZ = (s32)(effect->maxZ * scale);
    effect->radius = (s32)(effect->radius * scale);
}
#include "shared/bt_span_1000_code_80091a60.h"
#include "shared/bt_span_1000_code_80107168.h"
/**
 * Run the callbacks of every result near a query object.
 *
 * @behavior Scale the query box, collect nearby results and dispatch their callbacks.
 */
void objectQueryRunCallbacks(QueryObject *object) {
    QueryWork work;
    int i;
    float scaledBox3, scaledBox4, scaledBox5, scaledBox6, scaledBox7;
    work.box = D_803B8254[object->index].box;
    scaledBox3 = work.box.minX * 1.2f;
    scaledBox4 = work.box.maxX * 1.2f;
    scaledBox5 = work.box.minZ * 1.2f;
    scaledBox6 = work.box.maxZ * 1.2f;
    scaledBox7 = work.box.radius * 1.2f;
    work.box.minX = (int)scaledBox3;
    work.box.maxX = (int)scaledBox4;
    work.box.minZ = (int)scaledBox5;
    work.box.maxZ = (int)scaledBox6;
    work.box.radius = (int)scaledBox7;
    spatialQueryBox(&work.box, 0x20, work.results, &work.count);
    for (i = 0; i < work.count; i++) {
        if ((u32)work.results[i] >= 4 && D_802C3804[work.results[i]->kind].callback != 0) {
            D_802C3804[work.results[i]->kind].callback(work.results[i], object, 0, work.callbackData, work.callbackOutput);
        }
    }
}

#include "game/contact_data.h"
#include "game/navigation_calls.h"
#include "shared/bt_externs.h"
#include "shared/bt_span_1000_code_800824e4.h"

/**
 * Shakes the unit each player drives, the more the nearer it is to a place. 1000 units away nothing is felt.
 * @param x the place
 * @param z the place on the other axis
 */
static inline void sceneShakeUnits(s32 x, s32 z) {
    s32 players = gameModeGet();
    CombatUnit *unit;
    f32 dx, dz, distance;
    s16 id;
    u16 i;

    for (i = 0; i < players; i++) {
        id = playerGetRecord(i)->selectedUnit;
        if (id != 0xFF) {
            unit = unitGetRecord(id);
            dx = x - unit->position[0];
            dz = z - unit->position[2];
            distance = dx * dx + dz * dz;
            distance = distance / 1000000.0;
            if (distance < 1.0) {
                distance = 1.0f - distance;
                distance = distance * 1.5f;
                unitClampValues3E0And3E4(unit, distance, distance);
            }
        }
    }
}

/**
 * Counts one more broken wall of a player's bunker.
 * @param player the player
 */
static inline void playerCountWall(u8 player) {
    PlayerStation *station = (PlayerStation *)playerGetRecord(player)->pointId;

    if (station != NULL) {
        station->wallsBroken++;
    }
}

/**
 * Collapses a scene object: blends its model into the next one of the series, and ends with a prop or nothing.
 * @param target the effect of the object
 * @param result gets 1 to go on and 2 at the end
 */
void effectKind05Update(void *target, s32 *result) {
    EffectKind05 *effect = target;
    Scene *scene;
    SceneObject *object;
    SceneModelRange *models;
    SceneModelRange *current;
    SceneModelRange *start;
    SceneModelRange *end;
    SceneModelPart *from;
    SceneModelPart *to;
    SceneModelPart *before;
    SceneModelRef *model;
    SceneModelRef *next;
    SceneModelRef *last;
    s16 weight;
    s32 count;
    SceneModelRef *refs;
    s32 i;

    if (effect->flags & 1) {
        sceneShakeUnits(D_803B8248[effect->record].body.x - D_803B8238, D_803B8248[effect->record].body.z - D_803B823C);
        effect->tick++;
        weight = fadeParabolaWeight(effect->tick, 60);
        scene = sceneGet();
        object = &scene->objects[effect->object];
        models = &scene->objectModels[object->alternateModel];
        refs = scene->modelRefs;
        model = &refs[object->model];
        next = &refs[models->first + effect->step];
        last = &refs[models->first + effect->step + 1];
        current = &scene->modelGroups[model->first];
        start = &scene->modelGroups[next->first];
        end = &scene->modelGroups[last->first];
        count = current->count;
        if (effect->tick == 1) {
            if (effect->step == 0) {
                objectQueryRunCallbacks((QueryObject *)effect);
            }
            switch (object->kind) {
            case 11:
                playerCountWall(D_801260A4[0]);
                break;
            case 12:
                playerCountWall(D_801260A4[1]);
                break;
            case 13:
                playerCountWall(D_801260A4[2]);
                break;
            case 14:
                playerCountWall(D_801260A4[3]);
                break;
            }
            object->mode = 1;
            if (effect->smoke != NULL) {
                if (effect->smoke->header.serial == effect->smokeSerial) {
                    unitCancelValue1C(effect->smoke, 0);
                }
                effect->smoke = NULL;
            }
            if (effect->step == effect->stepCount - 2 && ((effect->flags & 8) || (effect->flags & 4))) {
                effect->drawing = effectKind13Create(models->first + models->count - 1, (s32)object->transform, (s32)&object->z);
            }
            for (i = 0; i < count; i++) {
                s32 shown = end->first + i;
                s32 hidden = current->first + i;

                from = &scene->modelParts[shown];
                to = &scene->modelParts[hidden];
                to->frame = from->frame;
                to->animation = from->animation;
                displayListCopyVertexTexCoords(&((Gfx *)scene->parts)[from->part], &((Gfx *)scene->parts)[to->part]);
            }
            if (!(effect->flags & 0x10)) {
                pointInitLoop(D_803B8248[effect->record]);
                soundSetVolumeByNearestPlayer(0, object->x, object->z);
            }
        }
        for (i = 0; i < count; i++) {
            to = &scene->modelParts[current->first + i];
            before = &scene->modelParts[start->first + i];
            from = &scene->modelParts[end->first + i];
            modelBlendVertices(weight, &((Gfx *)scene->parts)[before->part], &((Gfx *)scene->parts)[from->part], &((Gfx *)scene->parts)[to->part]);
        }
        if (effect->tick == 15 && count < end->count && (effect->flags & 0x40) && effect->remaining > 0) {
            EffectKind2BParams smoke;
            SceneModelPart *part = &scene->modelParts[end->first + end->count - 1];
            Gfx *picture = &((Gfx *)scene->parts)[part->part];

            smoke.shape = 1;
            smoke.position.z = object->z;
            smoke.position.x = object->x;
            smoke.position.y = 0.0f;
            smoke.position.z = object->z;
            smoke.facingX = angleSin(object->heading);
            smoke.facingZ = angleCos(object->heading);
            smoke.displayList = (s32)picture;
            smoke.lifetime = -1;
            smoke.halfWidth = smoke.halfHeight = 100;
            smoke.growTicks = 30;
            smoke.holdTicks = 16000;
            smoke.fadeTicks = 60;
            effect->smoke = effectSpawnKind2B(&smoke);
            if (effect->smoke != NULL) {
                effect->smokeSerial = effect->smoke->header.serial;
            }
        }
        if (effect->tick == 60) {
            effect->tick = 0;
            effect->step++;
            if (effect->step == effect->stepCount - 1) {
                meshDisableKind(effect->meshKind);
                if (effect->drawing != NULL) {
                    effectMoveToFreeList(effect->drawing);
                    effect->drawing = NULL;
                }
                if (effect->flags & 8) {
                    scene = sceneGet();
                    object = &scene->objects[effect->object];
                    models = &scene->objectModels[object->alternateModel];
                    object->model = models->first + effect->step + 1;
                    object->kind = 0x1D;
                    model = &scene->modelRefs[object->model];
                    spatialRecordRemove(effect->record);
                    effectSpawnKind10(effect->object, object->x, object->z, model->minX, model->maxX, model->minZ, model->maxZ, object->heading,
                                      effect->explosive);
                    *result = 2;
                    return;
                }
                if (effect->flags & 4) {
                    scene = sceneGet();
                    object = &scene->objects[effect->object];
                    models = &scene->objectModels[object->alternateModel];
                    object->model = models->first + effect->step + 1;
                    object->kind = 0x1C;
                }
                spatialRecordRemove(effect->record);
                *result = 2;
            }
            if (effect->remaining > 0) {
                effect->flags &= 0x6F;
                *result = 1;
            }
        }
    } else {
        if (effect->step < effect->stepCount - 1) {
            effect->step++;
            scene = sceneGet();
            object = &scene->objects[effect->object];
            models = &scene->objectModels[object->alternateModel];
            object->model = models->first + effect->step;
            if (effect->flags & 2) {
                objectComputeBoundingCorners(scene, object, effect->record);
            }
        }
        *result = 1;
    }
}

/**
 * Tells a player that a wall of the bunker is hit.
 * @param player the player
 */
static inline void playerWarnWallHit(u8 player) {
    playerShowTimedMessage(playerGetRecord(player), 1, 3.0f);
}

/**
 * Gives a player of another team 1000 points for a wall of a bunker.
 * @param player the player that owns the bunker
 * @param hit the report of the hit
 */
static inline void playerRewardWall(u8 player, HitReport *hit) {
    PlayerRecord *owner = playerGetRecord(player);
    PlayerRecord *winner = playerGetRecord(hit->player);

    if (owner->team != winner->team) {
        playerRecordAddScore(winner, 1000);
    }
}

/**
 * Takes a hit on a collapsing object. When it holds no more, the next step of the collapse starts.
 * @param effect the effect of the object
 * @param sender the effect that hits
 * @param hit the report of the hit
 * @param result gets what the hitting effect does next
 */
void sequenceDamageHandleEvent(EffectKind05 *effect, EffectContact *sender, HitReport *hit, s32 *result) {
    SceneObject *object;

    switch (sender->header.kind) {
    case 2:
    case 12:
    case 22:
    case 34:
        object = &sceneGet()->objects[effect->object];
        if (object->kind == 20 && !hit->direct) {
            hit->damage = 0;
        }
        if (effect->flags & 0x80) {
            *result = 0;
            effect->remaining -= hit->damage;
            if (effect->remaining < 0) {
                effect->remaining = 0;
            }
            return;
        }
        effect->remaining -= hit->damage;
        if (effect->remaining < 0) {
            effect->remaining = 0;
        }
        switch (object->kind) {
        case 11:
            playerWarnWallHit(D_801260A4[0]);
            break;
        case 12:
            playerWarnWallHit(D_801260A4[1]);
            break;
        case 13:
            playerWarnWallHit(D_801260A4[2]);
            break;
        case 14:
            playerWarnWallHit(D_801260A4[3]);
            break;
        }
        if (effect->remaining == 0) {
            effectMoveToFreeList(effect);
            effect->flags |= 0x80;
            *result = 0;
            effectKind04ReleaseByOwner(effect);
            effect->remaining = (-((effect->flags & 0x20) == 0) & 0x11) | 1;
            if (effect->step == effect->stepCount - 2) {
                switch (object->kind) {
                case 11:
                    playerRewardWall(D_801260A4[0], hit);
                    break;
                case 12:
                    playerRewardWall(D_801260A4[1], hit);
                    break;
                case 13:
                    playerRewardWall(D_801260A4[2], hit);
                    break;
                case 14:
                    playerRewardWall(D_801260A4[3], hit);
                    break;
                }
            }
        } else {
            *result = 2;
        }
        break;
    case 0:
        unitPlayHitSound(sender->unit, 0x11);
    default:
        *result = 0;
        break;
    }
}
void effectReportNodePosition(void *arg0, s32 unused1, s32 unused2, void *arg3) {
    void *temp_v0;

    if ((s32) (*(u8 *)((u8 *)(arg0) + 0xE)) < ((*(u8 *)((u8 *)(arg0) + 0xD)) - 1)) {
        (*(s8 *)((u8 *)(arg3) + 0)) = 1;
        temp_v0 = (*(s32 *)((u8 *)(sceneGet()) + 0x568)) + ((*(s16 *)((u8 *)(arg0) + 0x14)) * 0x58);
        (*(f32 *)((u8 *)(arg3) + 8)) = (f32) (*(f32 *)((u8 *)(temp_v0) + 0x4C));
        (*(f32 *)((u8 *)(arg3) + 4)) = (f32) (*(f32 *)((u8 *)(temp_v0) + 0x48));
    }
}
#include "game/sys_80076000.h"
#include "span_1000/code_8008f4ec.h"
void sequenceEffectAdvanceStepFlagged(EffectKind05 *effect)
{
    if (effect->step < effect->stepCount - 1) {
        effectMoveToFreeList(effect);
        effectKind04ReleaseByOwner(effect);
        effect->flags |= 0x10;
    }
}

void sequenceEffectAdvanceStep(EffectKind05 *effect)
{
    if (effect->step < effect->stepCount - 1) {
        effectMoveToFreeList(effect);
        effectKind04ReleaseByOwner(effect);
    }
}
/**
 * Answer a contact or position report for a sequence effect.
 *
 * @behavior Forward event 0 to the damage handler. For event 2, while steps remain, set the report flag and write
 * the position of the followed scene object into the report. Other events and finished sequences fall through to
 * the remaining cases.
 */
void effectSequenceReport(void *arg0, EffectContact *sender, u32 event, void *arg3, void *arg4) {
    EffectKind05 *effect = arg0;
    SceneObject *entry;

    switch (event) {
    case 0:
        sequenceDamageHandleEvent(arg0, sender, arg3, arg4);
        return;
    case 2:
        if (effect->step < effect->stepCount - 1) {
            *(s8 *)arg4 = 1;
            entry = &sceneGet()->objects[effect->object];
            ((f32 *)arg4)[2] = entry->x;
            ((f32 *)arg4)[1] = entry->z;
            return;
        }
        return;
    case 3:
        if (effect->step < effect->stepCount - 1) {
            effectMoveToFreeList(arg0);
            effectKind04ReleaseByOwner(arg0);
            effect->flags |= 0x10;
            return;
        }
        break;
    case 7:
        if (effect->step < effect->stepCount - 1) {
            effectMoveToFreeList(arg0);
            effectKind04ReleaseByOwner(arg0);
        }
        break;
    }
}
#include "shared/bt_unit.h"


/**
 * Whether a collapsing object shows its last model. The first flag keeps one model back.
 * @param effect the effect
 * @return 1 at the last model
 */
static inline s32 sequenceAtLastStep(EffectKind09 *effect) {
    return (u8)effect->step == effect->stepCount - ((effect->flags & 1) ? 2 : 1);
}

void sequenceContactHandleEvent(EffectKind09 *effect, EffectContact *sender, void *unused, s32 *result) {
    CombatUnit *unit;
    s32 tick;

    switch (sender->header.kind) {
    case 2:
    case 12:
    case 22:
    case 34:
    case 44:
        if ((u8)effect->step == effect->stepCount - ((effect->flags & 1) ? 2 : 1)) {
            *result = 1;
            break;
        }
        if (effect->flags & 1) {
            if (!(effect->flags & 4)) {
                effect->flags |= 2;
            }
        } else {
            effect->flags |= 4;
        }
        effectMoveToFreeList(effect);
        *result = 0;
        break;
    case 0:
        if (effect->ramsLeft) {
            unit = sender->unit;
            unit->pitchVelocity -= 6.0;
            if (effect->ramsLeft & 1) {
                unit->rollVelocity -= 2.0f;
            } else {
                unit->rollVelocity += 2.0f;
            }
            if (--effect->ramsLeft == 0) {
                modeFlagsClear(effect->record, 0x10);
            }
            *result = 0;
        } else if ((u8)effect->step == 0) {
            effectMoveToFreeList(effect);
            effect->flags |= 4;
            tick = D_801B4AA0;
            if (effect->contactTick + 10 < tick) {
                *result = 5;
                effect->contactTick = tick;
            } else {
                *result = 1;
            }
        } else {
            tick = D_801B4AA0;
            if (effect->contactTick + 10 < tick) {
                *result = 4;
                effect->contactTick = tick;
            } else {
                *result = 1;
            }
        }
        break;
    default:
        *result = 1;
        break;
    }
}

inline void effectReportNodePositionUnlessFlag(void *arg0, s32 unused1, s32 unused2, void *arg3) {
    void *temp_v0;

    if (!((*(u8 *)((u8 *)(arg0) + 0xC)) & 4)) {
        (*(s8 *)((u8 *)(arg3) + 0)) = 1;
        temp_v0 = (*(s32 *)((u8 *)(sceneGet()) + 0x568)) + ((*(s16 *)((u8 *)(arg0) + 0x12)) * 0x58);
        (*(f32 *)((u8 *)(arg3) + 8)) = (f32) (*(f32 *)((u8 *)(temp_v0) + 0x4C));
        (*(f32 *)((u8 *)(arg3) + 4)) = (f32) (*(f32 *)((u8 *)(temp_v0) + 0x48));
    }
}
/**
 * Push a scripted object over, away from a point, unless it lies already.
 * @param contact the object
 * @param unused1 not read
 * @param point the point it falls away from
 */
inline void sequenceContactMarkNearA(EffectKind09 *contact, s32 unused1, f32 *point) {
    SceneObject *object;
    f32 dx, dz;

    if (contact->flags & 4) {
        return;
    }
    contact->flags |= 3;
    object = &sceneGet()->objects[contact->object];
    dx = point[1] - object->x;
    dz = point[0] - object->z;
    if ((dx != 0.0f) | (dz != 0.0f)) {
        contact->flags |= 8;
        if (-dx < 0.0f) {
            contact->heading = -angleFromRadiansLookup(-dz / sqrtf(dx * dx + dz * dz));
        } else {
            contact->heading = angleFromRadiansLookup(-dz / sqrtf(dx * dx + dz * dz));
        }
    }
    effectMoveToFreeList(contact);
}

/**
 * Push a scripted object over, away from a point, unless it lies already.
 * @param contact the object
 * @param unused1 not read
 * @param point the point it falls away from
 */
inline void sequenceContactMarkNearB(EffectKind09 *contact, s32 unused1, f32 *point) {
    SceneObject *object;
    f32 dx, dz;

    if (contact->flags & 4) {
        return;
    }
    contact->flags |= 3;
    object = &sceneGet()->objects[contact->object];
    dx = point[1] - object->x;
    dz = point[0] - object->z;
    if ((dx != 0.0f) | (dz != 0.0f)) {
        contact->flags |= 8;
        if (-dx < 0.0f) {
            contact->heading = -angleFromRadiansLookup(-dz / sqrtf(dx * dx + dz * dz));
        } else {
            contact->heading = angleFromRadiansLookup(-dz / sqrtf(dx * dx + dz * dz));
        }
    }
    effectMoveToFreeList(contact);
}
/**
 * Hand an event sent to a scripted object to the part that answers it.
 * @param contact the object
 * @param sender the effect that sends the event
 * @param event the event number
 * @param data the report of the event
 * @param result where the answer goes
 */
void sequenceContactDispatch(EffectKind09 *contact, EffectContact *sender, u32 event, void *data, void *result) {
    switch (event) {
    case 0:
        sequenceContactHandleEvent(contact, sender, data, result);
        break;
    case 2:
        effectReportNodePositionUnlessFlag(contact, 0, 0, result);
        break;
    case 3:
        sequenceContactMarkNearA(contact, 0, data);
        break;
    case 7:
        sequenceContactMarkNearB(contact, 0, data);
        break;
    }
}
INCLUDE_DATA("span_1000", D_80093D2C);
