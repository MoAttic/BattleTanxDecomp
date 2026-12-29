#include "game/unit_actions.h"
#include "include_asm.h"

#include "ultra64.h"
#include "game/sys_80076000.h"
#include "game/mapped_calls.h"
#include "game/mapped_data.h"
#include "game/camera_tables.h"
#include "shared/bt_camera.h"
#include "shared/bt_externs.h"
#include "shared/bt_unit.h"
#include "shared/bt_span_1000_code_8008b1f0.h"
#include "shared/bt_span_1000_code_80091a60.h"
#include "shared/bt_span_1000_code_800f29f0.h"

#define ABS(x) ((x) < 0 ? -(x) : (x))

/**
 * Start a camera behind a thing.
 * @param camera the camera
 * @param offset where the eye is from the thing, and behind it where the camera looks
 * @param anchor the thing
 * @param mode what the thing is asked for
 */
void queryObjectInit(AttachedCamera *camera, Vec3f *offset, EffectHeader *anchor, s32 mode) {
    AnchorFrame frame;
    f32 matrix[4][4];
    Vec3f *eye;
    Vec3f *at;

    camera->header.kind = 0x25;
    camera->blend = 64;
    camera->eyeOffset = offset;
    camera->previousOffset = offset;
    camera->anchor = anchor;
    camera->anchorArg = mode;
    camera->floor = -1;
    camera->fraction = 1.0f;
    matrixIdentity(matrix);
    eye = &camera->eye;
    at = &camera->at;
    frame.request = mode;
    frame.frame = 0;
    if (D_802C3804[anchor->kind].callback) {
        D_802C3804[anchor->kind].callback((QueryResult *)anchor, (QueryObject *)camera, 1, &frame, matrix);
    }
    matrixTransformPoint(matrix, &offset[0], eye);
    matrixTransformPoint(matrix, &offset[1], at);
    camera->up.x = 0.0f;
    camera->up.y = 1.0f;
    camera->up.z = 0.0f;
    camera->roll = 0;
    matrixBuildLookAt(camera->view.matrix, camera->eye.x, camera->eye.y, camera->eye.z, camera->at.x, camera->at.y, camera->at.z,
                      camera->up.x, camera->up.y, camera->up.z);
}

/* The answer of a thing that does not answer. */
static const EffectReply noReply = {1, 0, 0, 0};

/**
 * Pull the eye of a camera in front of a wall that stands between it and what it follows.
 * @param camera the camera
 * @param target where the eye should be
 * @param result where the eye goes
 * @param start where the thing is
 * @param fraction where the part of the way that is free goes
 */
void queryRayBlocked(AttachedCamera *camera, Vec3f *target, Vec3f *result, f32 *start, f32 *fraction) {
    SegmentHit hit;
    f32 end[2];
    HitReport report;
    EffectReply reply;
    s32 blocked = 0;

    end[1] = target->x;
    end[0] = target->z;
    if (spatialRayCast(start, end, 1, &hit, -1)) {
        if ((u32)hit.object < 4) {
            blocked = 1;
        } else {
            reply = noReply;
            if (D_802C3804[((QueryResult *)hit.object)->kind].callback) {
                D_802C3804[((QueryResult *)hit.object)->kind].callback((QueryResult *)hit.object, (QueryObject *)camera, 0, &report, &reply);
            }
            if (reply.code == 0) {
                blocked = 1;
            }
        }
    }
    if (blocked) {
        result->x = hit.x;
        result->z = hit.z;
        if (ABS(target->x - start[1]) > ABS(target->z - start[0])) {
            *fraction = (hit.x - start[1]) / (target->x - start[1]);
        } else {
            *fraction = (hit.z - start[0]) / (target->z - start[0]);
        }
        result->y = (target->y - 50.0f) * *fraction + 50.0f;
    } else {
        *result = *target;
        *fraction = 1.0f;
    }
}

/**
 * Move a camera with the thing it follows and build its view: it blends to a new place, stays in front of walls and
 * spins when its unit teleports.
 * @param camera the camera
 */
void cameraRebuildViewMatrix(AttachedCamera *camera) {
    AnchorFrame frame;
    f32 matrix[4][4];
    Vec3f offset;
    Vec3f target;
    Vec3f eyeNow;
    Vec3f eyeBefore;
    Vec3f atNow;
    Vec3f atBefore;
    Vec3f wanted;
    f32 from[2];
    Vec3f upright = {0.0f, 1.0f, 0.0f};
    Vec3f point;
    Vec3f previousTarget;
    f32 fraction;
    Vec3f *eye = &camera->eye;
    Vec3f *at = &camera->at;
    Vec3f *up = &camera->up;
    s32 tick;

    camera->fraction += 0.05f;
    if (camera->fraction > 1.0f) {
        camera->fraction = 1.0f;
    }
    offset.x = camera->eyeOffset->x * camera->fraction;
    offset.y = (camera->eyeOffset->y - 50.0f) * camera->fraction + 50.0f;
    offset.z = camera->eyeOffset->z * camera->fraction;
    target = camera->eyeOffset[1];
    matrixIdentity(matrix);
    frame.request = camera->anchorArg;
    frame.frame = 0;
    if (D_802C3804[camera->anchor->kind].callback) {
        D_802C3804[camera->anchor->kind].callback((QueryResult *)camera->anchor, (QueryObject *)camera, 1, &frame, matrix);
    }
    if (camera->anchorArg == 3) {
        matrixViewFromModel(matrix, camera->view.matrix, (f32 *)eye, (f32 *)at);
    } else {
        if (camera->blend == 64) {
            matrixTransformPoint(matrix, &offset, &wanted);
            matrixTransformPoint(matrix, &target, at);
        } else {
            point.x = camera->previousOffset->x * camera->fraction;
            point.y = (camera->previousOffset->y - 50.0f) * camera->fraction + 50.0f;
            point.z = camera->previousOffset->z * camera->fraction;
            previousTarget = camera->previousOffset[1];
            matrixTransformPoint(matrix, &offset, &eyeNow);
            matrixTransformPoint(matrix, &target, &atNow);
            matrixTransformPoint(matrix, &point, &eyeBefore);
            matrixTransformPoint(matrix, &previousTarget, &atBefore);
            wanted.x = eyeBefore.x + (eyeNow.x - eyeBefore.x) * camera->blend / 64.0f;
            wanted.y = eyeBefore.y + (eyeNow.y - eyeBefore.y) * camera->blend / 64.0f;
            wanted.z = eyeBefore.z + (eyeNow.z - eyeBefore.z) * camera->blend / 64.0f;
            camera->at.x = atBefore.x + (atNow.x - atBefore.x) * camera->blend / 64.0f;
            camera->at.y = atBefore.y + (atNow.y - atBefore.y) * camera->blend / 64.0f;
            camera->at.z = atBefore.z + (atNow.z - atBefore.z) * camera->blend / 64.0f;
            camera->blend += 4;
            if (camera->blend > 64) {
                camera->blend = 64;
            }
        }
        from[1] = matrix[3][0];
        from[0] = matrix[3][2];
        queryRayBlocked(camera, &wanted, eye, from, &fraction);
        camera->fraction *= fraction;
        eye->x = from[1] + (eye->x - from[1]) * 0.8f;
        eye->z = from[0] + (eye->z - from[0]) * 0.8f;
        if (D_auto_8013576B) {
            f32 dx, dz, distance;
            s32 angle;

            dx = at->x - eye->x;
            dz = at->z - eye->z;
            distance = sqrtf(dx * dx + dz * dz);
            dx /= distance;
            dz /= distance;
            if (dx < 0.0f) {
                angle = -angleFromRadiansLookup(dz);
            } else {
                angle = angleFromRadiansLookup(dz);
            }
            up->x = -dz * angleSin((u16)(camera->roll + angle));
            up->z = dx * angleSin((u16)(camera->roll + angle));
            up->y = angleCos((u16)(camera->roll + angle));
            camera->roll += 0x400;
        } else if (camera->anchor->kind == 0 && (tick = ((EffectContact *)camera->anchor)->unit->teleportTick) != 0) {
            f32 dx, dz, distance;
            s32 angle;

            dx = at->x - eye->x;
            dz = at->z - eye->z;
            angle = (D_801B4AA0 - tick) * 0xFFFF / 30;
            distance = sqrtf(dx * dx + dz * dz);
            dz /= distance;
            dx /= distance;
            up->x = -dz * angleSin((u16)angle);
            up->z = dx * angleSin((u16)angle);
            up->y = angleCos((u16)angle);
        } else {
            matrixRotateVectorArray(matrix, (f32 *)&upright, (f32 *)up);
        }
        matrixBuildLookAt(camera->view.matrix, eye->x, eye->y, eye->z, at->x, at->y, at->z, up->x, up->y, up->z);
    }
    if (camera->floor != -1) {
        f32 view[4][4];
        f32 viewEye[3];
        f32 viewAt[3];
        f32 dx, dy, dz, distance;

        frame.request = camera->anchorArg;
        frame.frame = 15;
        if (D_802C3804[camera->anchor->kind].callback) {
            D_802C3804[camera->anchor->kind].callback((QueryResult *)camera->anchor, (QueryObject *)camera, 1, &frame, matrix);
        }
        matrixViewFromModel(matrix, view, viewEye, viewAt);
        dx = viewAt[0] - viewEye[0];
        dy = viewAt[1] - viewEye[1];
        dz = viewAt[2] - viewEye[2];
        distance = sqrtf(dx * dx + dy * dy + dz * dz);
        point.x = viewEye[0] + dx / distance * 40.0f;
        point.y = viewEye[1] + dy / distance * 40.0f;
        point.z = viewEye[2] + dz / distance * 40.0f;
        dx = point.x - camera->motion.x;
        dy = point.y - camera->motion.y;
        dz = point.z - camera->motion.z;
        if (dx * dx + dy * dy + dz * dz > 900.0f || camera->count - camera->floor >= 30) {
            effectSpawnKind26(&point, value80137908Get());
            camera->floor = camera->count;
            camera->motion.x = point.x;
            camera->motion.y = point.y;
            camera->motion.z = point.z;
        }
        camera->count++;
    }
}
#include "game/sys_80076000.h"

void cameraSetAnchor(AttachedCamera *camera, EffectHeader *anchor) {
    camera->anchor = anchor;
    cameraRebuildViewMatrix(camera);
}
#include "game/sys_80076000.h"
#include "shared/bt_camera.h"
void cameraSetEyeOffset(AttachedCamera *camera, Vec3f *offset) {
    camera->previousOffset = camera->eyeOffset;
    camera->eyeOffset = offset;
    camera->blend = 0;
    cameraRebuildViewMatrix(camera);
}

void cameraSetEyeOffsetBlended(AttachedCamera *camera, Vec3f *offset) {
    camera->previousOffset = camera->eyeOffset;
    camera->eyeOffset = offset;
    camera->blend = 64;
    cameraRebuildViewMatrix(camera);
}

#include <ultra64.h>
#include "shared/bt_records.h"
#include "shared/bt_externs.h"

void cameraSetTargetOffset(AttachedCamera *record, s32 value) { record->previousOffset = value; record->blend = 0; cameraRebuildViewMatrix(record); }
void cameraSetAnchorMode(AttachedCamera *camera, s32 mode) {
    camera->anchorArg = mode;
    cameraRebuildViewMatrix(camera);
}
void planePointFromBasis(AttachedCamera *arg0, Vec3f *arg1, f32 arg2, f32 arg3, Vec3f *arg4) {
    (arg4->x) = (f32) ((arg1->x) + (arg2 * (arg0->view.matrix[0][0])) + (arg3 * (arg0->view.matrix[0][1])));
    (arg4->y) = (f32) ((arg1->y) + (arg2 * (arg0->view.matrix[1][0])) + (arg3 * (arg0->view.matrix[1][1])));
    (arg4->z) = (f32) ((arg1->z) + (arg2 * (arg0->view.matrix[2][0])) + (arg3 * (arg0->view.matrix[2][1])));
}
void cameraSetLookAt(AttachedCamera *camera, f32 eyeX, f32 eyeY, f32 eyeZ, f32 atX, f32 atY, f32 atZ) {
    matrixBuildLookAt(camera->view.matrix, eyeX, eyeY, eyeZ, atX, atY, atZ, 0.0f, 1.0f, 0.0f);
    camera->view.fixed = 0;
    camera->eye.x = eyeX;
    camera->eye.y = eyeY;
    camera->eye.z = eyeZ;
    camera->at.x = atX;
    camera->at.y = atY;
    camera->at.z = atZ;
}
#include "game/sys_80076000.h"
#include "shared/bt_camera.h"
void cameraResetMotion(AttachedCamera *camera) {
    f32 zero = 0.0f;
    camera->floor = -1000;
    camera->count = 0;
    camera->motion.z = zero;
    camera->motion.y = zero;
    camera->motion.x = zero;
}

#include "game/mapped_calls.h"
#include "shared/bt_externs.h"

void *cameraEffectCreate(f32 x, f32 z, u16 angle, s8 mode, u8 index) {
    CameraEffect *effect;

    effect = effectSlotFree(1, 7, 0x24);
    if (effect == NULL) {
        return NULL;
    }
    effect->mode = mode;
    switch ((u8)mode) {
    case 0:
    case 2:
    case 3:
        effect->angle = angle;
        effect->x = x;
        effect->z = z;
        effect->index = index;
        break;
    }
    effect->startTick = (s32) D_801B4AA8;
    return effect;
}

#include "game/effect_drawing.h"
#include "game/mapped_data.h"
s32 pointInsideBounds(f32, f32);
f32 angleSin(u32);
f32 angleCos(u32);

#include "shared/bt_span_1000_code_80094704.h"
#include "shared/bt_span_1000_code_8008b1f0.h"
/**
 * The unit a watching player takes over: the first active one in mode 2, or by the visibility rules.
 * @param camera the camera
 * @param mode 2 for the first active unit, 0 for the rules
 * @return the unit, or NULL
 */
static inline CombatUnit *cameraPickUnit(CameraEffect *camera, s32 mode) {
    if (gameGetCurrentState()->mode == 2) {
        return squadFindActiveUnit(playerGetRecord(camera->index));
    }
    return squadSetModesFromVisibility(playerGetRecord(camera->index), mode);
}

/**
 * Move the camera of an effect for this frame, by the camera kind.
 * @param arg0 the camera effect
 * @param arg1 where the new state of the effect goes |
 */
void queryObjectUpdateByKind(QueryObject *arg0, s32 *arg1) {
    CameraEffect *camera = (CameraEffect *)arg0;
    PointZX end;
    SegmentHit hit;
    HitReport report;
    EffectReply reply;
    ButtonState *pad, *stick;
    PlayerRecord *player;
    CombatUnit *unit;
    f32 speed;
    s32 blocked;

    switch ((u8)camera->mode) {
    case 0:
        if (D_8012578C != 7) {
            camera->angle += 0x200;
        }
        break;
    case 3:
        pad = controllerReadMirrored(camera->index);
        player = playerGetRecord(camera->index);
        if (pad->pressed & player->controlFlags[4]) {
            unit = cameraPickUnit(camera, 2);
            if (unit != NULL) {
                if (player->locked == 0) {
                    if (!(unit->flags & 4)) {
                        unit->turretHeading = unit->hullHeading;
                    }
                }
                cameraAttachEffect(playerGetRecord(camera->index), unit->effect);
                *arg1 = 2;
                break;
            }
        }
        if (camera->startTick + 30 < (s32)D_801B4AA8) {
            unit = cameraPickUnit(camera, 0);
            if (unit != NULL) {
                if (player->locked == 0) {
                    if (!(unit->flags & 4)) {
                        unit->turretHeading = unit->hullHeading;
                    }
                }
                cameraAttachEffect(playerGetRecord(camera->index), unit->effect);
                *arg1 = 2;
            }
        }
        break;
    case 2:
        blocked = 0;
        stick = controllerReadMirrored(camera->index);
        camera->angle -= (u32)((s8)stick->stickX * 10 * D_801257B0);
        speed = (s8)stick->stickY * 0.6f * D_801257B0;
        end.x = camera->x + speed * angleSin(camera->angle);
        end.z = camera->z + speed * angleCos(camera->angle);
        if (pointInsideBounds(end.x, end.z)) {
            if (spatialRayCast(&camera->z, &end.z, 1, &hit.object, -1)) {
                if ((u32)hit.object < 4) {
                    blocked = 1;
                } else {
                    reply = noReply;
                    report.position.y = 0;
                    report.position.x = hit.x;
                    report.position.z = hit.z;
                    report.heading = camera->angle;
                    report.damage = 0;
                    report.player = camera->index;
                    if (D_802C3804[((EffectHeader *)hit.object)->kind].callback != NULL) {
                        D_802C3804[((EffectHeader *)hit.object)->kind].callback((QueryResult *)hit.object, (QueryObject *)camera, 0, &report, &reply);
                    }
                    if (reply.code == 0) {
                        blocked = 1;
                    }
                }
            }
            if (blocked) {
                camera->x = hit.x + angleSin(camera->angle) * (speed > 0.0f ? -1 : 1);
                camera->z = hit.z + angleCos(camera->angle) * (speed > 0.0f ? -1 : 1);
            } else {
                camera->x = end.x;
                camera->z = end.z;
            }
        }
        break;
    }
}
void cameraApplyAnchorTarget(CameraEffect *record, s32 unused, AnchorFrame *source, void *target)
{
    switch ((u8)record->mode) {
    case 0:
    case 2:
    case 3:
        matrixIdentity(target);
        targetSetRotationBasis(target, record->x, 0, record->z, record->angle);
        break;
    case 1:
        modeAnimFrameMatrix(target, source->frame);
        break;
    }
}
void cameraApplyAnchorTargetIfEnabled(CameraEffect *record, s32 unused, s32 enabled,
                                       AnchorFrame *source, void *target)
{
    if (enabled == 1) {
        switch ((u8)record->mode) {
        case 0:
        case 2:
        case 3:
            matrixIdentity(target);
            targetSetRotationBasis(target, record->x, 0, record->z, record->angle);
            break;
        case 1:
            modeAnimFrameMatrix(target, source->frame);
            break;
        }
    }
}
INCLUDE_ASM("span_1000", func_80078E2C);

#include "game/mapped_data.h"
#include "span_1000/code_80078e30.h"

void videoSchedulerStart(s32 threadId, s32 priority, u8 mode, u8 retraceCount, s32 bufferCount) {
    OSThread *thread;

    osCreateMesgQueue((OSMesgQueue *)D_8014E0D0, (void **) (D_8014E0D0 + 0x18), 8);
    osCreateViManager(0xFE);
    osViSetMode((OSViMode *)(&D_auto_801462A0 + mode * sizeof(OSViMode)));
    osViSetSpecialFeatures(0x42U);
    osViBlack(1U);
    osSetEventMesg(4U, (OSMesgQueue *)D_8014E0D0, (void *)0x29B);
    osSetEventMesg(9U, (OSMesgQueue *)D_8014E0D0, (void *)0x29C);
    osSetEventMesg(0xEU, (OSMesgQueue *)D_8014E0D0, (void *)0x29E);
    osViSetEvent((OSMesgQueue *)D_8014E0D0, (void *)0x29A, retraceCount);
    D_auto_8014E2BC = (s16) bufferCount;
    recordResetState1E8((Scheduler *)D_8014E0D0);
    thread = (OSThread *)(D_8014E0D0 + 0x38);
    osCreateThread(thread, threadId, (void (*)(void *)) schedulerMessageLoop, (OSMesgQueue *)D_8014E0D0, &D_801502E0, priority);
    osStartThread(thread);
}
