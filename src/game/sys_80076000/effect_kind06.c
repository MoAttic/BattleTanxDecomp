#include "ultra64.h"
#include "game/sys_80076000.h"
#include "game/mapped_calls.h"
#include "game/mapped_data.h"
#include "shared/bt_externs.h"
#include "span_1000/code_8008f4ec.h"
#include "shared/bt_span_1000_code_8008011c.h"
#include "shared/bt_span_1000_code_800f29f0.h"
#include "include_asm.h"

typedef struct ModelEffect {
    EffectHeader header;
    f32 z, x;
    u16 angle, heading, tilt;
    s32 record;
    s32 object;
    s16 model, brokenModel;
    s16 length;
    s16 health;
    u8 turn;
    u8 flags;
} ModelEffect;

void effectModelPlaceObject(void *arg0) {
    f32 matrix[4][4];
    ModelEffect *effect = arg0;
    Scene *scene = sceneGet();
    SceneObject *object = &scene->objects[effect->object];
    s32 index = object->alternateModel;

    if (index != -1) {
        SceneModelRange *range = scene->objectModels + index;
        u16 first = range->first;
        s16 model;

        if (effect->flags & 1) {
            model = first + 3;
        } else {
            model = first + 1;
        }
        object->model = model;
        matrixIdentity(matrix);
        matrixSetYRotationScaled(matrix, effect->x, effect->z, effect->heading);
        matrixPackFixed(matrix, (s32 *)object->transform);
    }
}

void effectModelDrawTilted(ModelEffect *effect) {
    f32 matrix[4][4], rotated[4][4];
    struct {
        f32 transform[4][4];
        s32 flags;
    } model;
    s32 angle;
    f32 height = 0.0f;

    if (effect->tilt != 0) {
        model.flags = 0;
        matrixIdentity(matrix);
        angle = effect->angle - effect->heading;
        if (angle < 0) {
            angle = effect->heading - effect->angle;
        }
        targetSetRotationBasis(matrix, effect->x, height, effect->z, (u16)angle);
        matrixRotateXByAngle(matrix, rotated, effect->tilt);
        matrixRotateYByAngle(rotated, model.transform, effect->heading);
        sceneDrawModelIfVisible((s32)sceneGet(), effect->model, (s32)model.transform, 3, 0, &effect->z);
    }
}

/** The record of a destructible prop effect. */
typedef struct Kind06Effect {
    EffectHeader header;
    f32 z, x;
    u16 angle, heading, tilt;
    s32 record;
    s32 object;
    s16 model, brokenModel;
    s16 length;
    s16 health;
    u8 turn; /* 1 or 2: the way it swings when it meets an obstacle, 0 until then */
    u8 flags;
} Kind06Effect;

u16 angleFromRadiansShifted(f32);
#include "game/contact_data.h"
#include "shared/bt_span_1000_code_8008f248.h"

/* The answer of a thing that does not answer. */
static const EffectReply noReply = {1, 0, 0, 0};

/**
 * Put a scene object where a falling effect lies, turned as the effect.
 * @param object the object
 * @param effect the effect
 */
static inline void objectTurn(SceneObject *object, Kind06Effect *effect) {
    f32 matrix[4][4];

    matrixIdentity(matrix);
    matrixSetYRotationScaled(matrix, effect->x, effect->z, effect->heading);
    matrixPackFixed(matrix, (s32 *)object->transform);
}

void effectKind06Update(EffectHeader *header, s32 *state) {
    Kind06Effect *effect = (Kind06Effect *)header;
    SegmentHit hit;
    f32 to[2];
    f32 reach;
    s32 blocked, wedged;
    f32 dx, dz;
    s32 angle;
    u16 heading;

    effect->tilt += 0x800;
    reach = angleSin(effect->tilt) * effect->length;
    to[1] = effect->x + reach * angleSin(effect->heading);
    to[0] = effect->z + reach * angleCos(effect->heading);
    blocked = 0;
    wedged = 0;
    {
        if (spatialRayCast(&effect->z, to, 8, &hit, -1)) {
            HitReport report;
            EffectReply reply;
            if ((u32)hit.object >= 4) {
                reply = noReply;
                if (D_802C3804[((QueryResult *)hit.object)->kind].callback) {
                    D_802C3804[((QueryResult *)hit.object)->kind].callback((QueryResult *)hit.object, (QueryObject *)effect, 0, &report, &reply);
                }
                if (reply.code == 0) {
                    blocked = 1;
                }
            } else {
                blocked = 1;
            }
            if (blocked) {
                if (effect->turn == 0) {
                    if (hit.normalX < 0.0f) {
                        angle = -angleFromRadiansLookup(hit.normalZ);
                    } else {
                        angle = angleFromRadiansLookup(hit.normalZ);
                    }
                    if ((u16)((effect->heading - (s32)(angle | 0xFFFF0000)) % 0x10000) <= 0x8000) {
                        effect->turn = 2;
                    } else {
                        effect->turn = 1;
                    }
                }
                heading = effect->heading;
                effect->heading = effect->turn == 1 ? heading + 0x400 : heading - 0x400;
                to[1] = effect->x + reach * angleSin(effect->heading);
                to[0] = effect->z + reach * angleCos(effect->heading);
                if (spatialRayCast(&effect->z, to, 8, &hit, -1)) {
                    HitReport edgeReport;
                    EffectReply edgeReply;
                    if ((u32)hit.object >= 4) {
                        edgeReply = noReply;
                        if (D_802C3804[((QueryResult *)hit.object)->kind].callback) {
                            D_802C3804[((QueryResult *)hit.object)->kind].callback((QueryResult *)hit.object, (QueryObject *)effect, 0, &edgeReport, &edgeReply);
                        }
                        if (edgeReply.code == 0) {
                            wedged = 1;
                        }
                    } else {
                        wedged = 1;
                    }
                    if (wedged) {
                        dx = hit.x - effect->x;
                        dz = hit.z - effect->z;
                        effect->tilt = angleFromRadiansShifted(sqrtf(dx * dx + dz * dz) / effect->length);
                    }
                }
            }
        }
    }
    if (effect->tilt >= 0x4000) {
        AreaBox box;
        QueryResult *hits[16];
        BlastReport blast;
        s32 count;
        s32 i;
        Scene *scene;
        SceneObject *object;

        areaBoxInit(&box, (s32)effect->x, (s32)effect->z, -20, 20, 0, effect->length, effect->heading);
        spatialQueryBox(&box, 0x200, hits, &count);
        blast.damage = 1;
        blast.owner = -1;
        blast.center.x = effect->x;
        blast.center.z = effect->z;
        blast.radius = effect->length;
        for (i = 0; i < count; i++) {
            if ((u32)hits[i] >= 4 && D_802C3804[hits[i]->kind].callback) {
                D_802C3804[hits[i]->kind].callback(hits[i], (QueryObject *)effect, 7, &blast, NULL);
            }
        }
        soundSetVolumeByNearestPlayer(effect->flags & 1 ? 0x25 : 8, effect->x, effect->z);
        scene = sceneGet();
        object = &scene->objects[effect->object];
        if (object->alternateModel != -1) {
            SceneModelRange *range = &scene->objectModels[object->alternateModel];
            u16 first = range->first;

            object->model = effect->flags & 1 ? first + 3 : first + 1;
            objectTurn(object, effect);
        }
        *state = 2;
        ((Scene *)sceneGet())->objects[effect->object].flags |= 0xF0;
    }
}

/**
 * Place a destructible prop effect on a scene object.
 *
 * @behavior Take the models after the object model of the variant, register a spatial record around the position and
 * return 0, or -1 when no effect slot is free.
 */
s32 effectSpawnKind06(f32 x, f32 z, s32 object, s16 angle, u16 range, s32 flags) {
    Kind06Effect *effect;
    Scene *scene;
    s16 kind;
    u8 variant;

    effect = effectAllocate(0, 6, sizeof(Kind06Effect));
    kind = flags;
    if (effect == NULL) {
        return -1;
    }
    scene = sceneGet();
    effect->object = object;
    variant = flags & 1;
    effect->model = variant + scene->objects[object].model;
    if (variant) {
        effect->brokenModel = scene->objects[object].model + 2;
    }
    effect->x = x;
    effect->z = z;
    effect->tilt = 0;
    effect->heading = 0;
    effect->angle = angle;
    effect->length = range;
    effect->health = 10;
    effect->flags = kind;
    effect->record = spatialRecordInsert((s32)effect, (s32)x, (s32)z, 10, -10, 10, -10, 0x52, 0);
    return 0;
}

/**
 * Damage a destructible prop effect.
 *
 * @behavior Take the strength of the striker from the health of the prop. A prop without health breaks: it leaves the
 * update list, throws debris when its variant has a broken model and drops its spatial record.
 */
void effectKind06EventHit(Kind06Effect *effect, EffectContact *hit, HitReport *impact, s32 *reply) {
    f32 origin[3];
    f32 damage;
    s16 health;
    s32 next;
    s32 record;
    Scene *scene;

    if (hit->header.kind == 0) {
        health = effect->health;
        if (health != 0) {
            damage = hit->unit->speed * 10.0f;
            next = health - 1;
            if (1.0f < damage) {
                next = health - (s16)(s32)damage;
            }
            if ((effect->health = next & (~(s16)next >> 31)) == 0) {
                modeFlagsClear(effect->record, 0x10);
            }
            *reply = 0;
            return;
        }
        scene = sceneGet();
        soundSetVolumeByNearestPlayer(7, effect->x, effect->z);
        effectMoveToFreeList(effect);
        if (effect->flags & 1) {
            origin[0] = effect->x;
            origin[1] = 0.0f;
            origin[2] = effect->z;
            effectSpawnModelDebrisAt(effect->brokenModel, origin, 0, effect->angle, 0, 0, 8);
            effectSpawnModelDebrisAt(effect->brokenModel, origin, 0, (effect->angle + 0x2000) & 0xFFFF, 0, 0, 8);
        }
        effect->tilt = 1;
        effect->heading = impact->heading;
        scene->objects[effect->object].flags &= 0xF;
        record = effect->record;
        if (record >= 0) {
            spatialRecordRemove(record);
            effect->record = -1;
        }
        *reply = 4;
    } else {
        *reply = 1;
    }
}
#include <ultra64.h>
#include "game/sys_80076000.h"
#include "shared/bt_records.h"
#include "shared/bt_externs.h"

void effectReportValuesEFCA8(Kind06Effect *effect, s32 arg1, s32 arg2, PositionReport *report)
{
    if (effect->tilt == 0) {
        report->valid = 1;
        report->x = effect->x;
        report->z = effect->z;
    }
}
#include "span_1000/code_8008f4ec.h"
#include "shared/bt_span_1000_code_800f29f0.h"
#include "shared/bt_span_1000_code_8008011c.h"

void effectHitFaceSource(Kind06Effect *effect, s32 arg1, PointZX *pos) {
    Scene *session;
    f32 dz;
    f32 dx;

    if (effect->tilt != 0) {
        return;
    }
    session = sceneGet();
    effectMoveToFreeList(effect);
    effect->tilt = 1;
    dz = pos->x - effect->x;
    dx = pos->z - effect->z;
    if ((dz != 0.0f) | (dx != 0.0f)) {
        if (-dz < 0.0f) {
            effect->heading = -angleFromRadiansLookup(-dx / sqrtf(dz * dz + dx * dx));
        } else {
            effect->heading = angleFromRadiansLookup(-dx / sqrtf(dz * dz + dx * dx));
        }
    } else {
        effect->heading = 0;
    }
    session->objects[effect->object].flags &= 0xF;
    if (effect->record >= 0) {
        spatialRecordRemove(effect->record);
        effect->record = -1;
    }
}
void effectHitFaceSourceAlt(Kind06Effect *effect, s32 arg1, PointZX *pos) {
    Scene *session;
    f32 dz;
    f32 dx;

    if (effect->tilt != 0) {
        return;
    }
    session = sceneGet();
    effectMoveToFreeList(effect);
    effect->tilt = 1;
    dz = pos->x - effect->x;
    dx = pos->z - effect->z;
    if ((dz != 0.0f) | (dx != 0.0f)) {
        if (-dz < 0.0f) {
            effect->heading = -angleFromRadiansLookup(-dx / sqrtf(dz * dz + dx * dx));
        } else {
            effect->heading = angleFromRadiansLookup(-dx / sqrtf(dz * dz + dx * dx));
        }
    } else {
        effect->heading = 0;
    }
    session->objects[effect->object].flags &= 0xF;
    if (effect->record >= 0) {
        spatialRecordRemove(effect->record);
        effect->record = -1;
    }
}
#include "shared/bt_span_1000_code_800824e4.h"

/**
 * Answer an event sent to a sign: a hit, a question for its place, a push that lets it fall over, or a contact.
 * @param marker the sign
 * @param sender the effect that sends the event
 * @param event the event number
 * @param point the place or the report of the event
 * @param reply where the answer goes
 */
void effectKind06Event(Kind06Effect *marker, s32 sender, u32 event, f32 *point, s32 *reply) {
    Scene *scene;
    f32 dx, dz;

    switch (event) {
    case 0:
        effectKind06EventHit((Kind06Effect *)marker, (EffectContact *)sender, (HitReport *)point, reply);
        break;
    case 2:
        if (!marker->tilt) {
            *(u8 *)reply = 1;
            ((f32 *)reply)[2] = marker->x;
            ((f32 *)reply)[1] = marker->z;
        }
        break;
    case 3:
        if (!marker->tilt) {
            scene = sceneGet();
            effectMoveToFreeList(marker);
            marker->tilt = 1;
            dx = point[1] - marker->x;
            dz = point[0] - marker->z;
            if (dx != 0.0f || dz != 0.0f) {
                if (-dx < 0.0f) {
                    marker->heading = -angleFromRadiansLookup(-dz / sqrtf(dx * dx + dz * dz));
                } else {
                    marker->heading = angleFromRadiansLookup(-dz / sqrtf(dx * dx + dz * dz));
                }
            } else {
                marker->heading = 0;
            }
            scene->objects[marker->object].flags &= 15;
            if (marker->record >= 0) {
                spatialRecordRemove(marker->record);
                marker->record = -1;
            }
        }
        break;
    case 7:
        effectHitFaceSourceAlt(marker, sender, point);
        break;
    }
}
