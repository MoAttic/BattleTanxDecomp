#include "game/scene_records.h"
#include "include_asm.h"

INCLUDE_DATA("span_1000", D_8010CB5C);

#include "shared/bt_span_1000_code_8008b1f0.h"
#include "game/sys_80076000.h"

#include "shared/bt_player.h"
#include "shared/bt_records.h"
#include "shared/bt_span_1000_code_8008011c.h"
#include "shared/bt_span_1000_code_800824e4.h"
#include "game/display_state.h"
#include "game/model_calls.h"
#include "game/object_calls.h"
#include "game/overlay_drawing.h"

/* A phase that runs from 0 to 127 and back again. */
#define PHASE_WAVE(phase) (((phase) ^ ((s8)(phase) >> 31)) & 0x7F)

/* Put one corner of a side at its place around the effect. The point is the corner of a box of size one. */
#define PLACE_CORNER(corner, point) \
    (corner).x = position->x + width * (point)->x; \
    (corner).y = position->y + height * (point)->y; \
    (corner).z = position->z + width * (point)->z

static const ViewMatrix identityView = {
    {{1.0f, 0.0f, 0.0f, 0.0f}, {0.0f, 1.0f, 0.0f, 0.0f}, {0.0f, 0.0f, 1.0f, 0.0f}, {0.0f, 0.0f, 0.0f, 1.0f}}, NULL
};

/**
 * Draw a disc on the ground for each view that sees it. It grows, glows for some time and fades away.
 * @param effect the disc
 */
void effectDrawOverlayDisc(EffectKind2B *effect) {
    u8 envColor[4];
    u8 primColor[4];
    u8 *envFrom = D_auto_80142C98;
    u8 *envTo = D_auto_80142C9C;
    u8 *primFrom = D_auto_80142CA0;
    u8 *primTo = D_auto_80142CA4;
    ViewMatrix matrix = identityView;
    f32 blend = 1.0f;
    u8 alpha = 255;
    Scene *scene = sceneGet();
    Vec3f *position;
    AttachedCamera *camera;
    PlayerRecord *player;
    ViewMatrix *projection;
    f32 radius;
    f32 previous;
    s32 views;
    s32 steps;
    s32 factor;
    f64 half;
    u8 phase;
    s32 i;
    u16 perspNorm;

    switch (effect->mode) {
    case 0:
        if (effect->growTicks-- > 0) {
            blend -= effect->growTicks * effect->drift;
        } else {
            half = 0.5;
            factor = 1;
            do {
                steps = (s32)(factor * (127.0f / effect->holdTicks) + half);
                factor += 2;
            } while (steps < 2);
            effect->drift = steps;
            effect->mode = 1;
        }
        break;
    case 1:
        if (effect->holdTicks-- > 0) {
            phase = effect->envPhase;
            phase = PHASE_WAVE(phase);
            blend = phase / 127.0f;
        } else {
            effect->drift = blend / effect->fadeTicks;
            effect->mode = 2;
        }
        break;
    case 2:
        envFrom = D_auto_80142C9C;
        envTo = D_auto_80142CA8;
        primFrom = D_auto_80142CA4;
        primTo = D_80142CAC;
        if (effect->fadeTicks-- > 0) {
            previous = blend;
            blend -= effect->fadeTicks * effect->drift;
            alpha = (u32)((previous - blend) * 255.0f);
        } else {
            effect->mode = 3;
            alpha = 0;
        }
        break;
    case 3:
        break;
    default:
        return;
    }
    matrixSetYRotationTranslation(matrix.matrix, effect->position.x, effect->position.y, effect->position.z, effect->facingX, effect->facingZ);
    matrixAppendCachedList1(&matrix, 2);
    position = &effect->position;
    views = gameModeGet();
    if (effect->mode == 3) {
        return;
    }
    menuAppendBackgroundList(1);
    if (effect->shape == 0) {
        radius = 20.0f;
        textureLoadTileFromTable(2, effect->currentIndex, 0);
        textureLoadTileFromTable(2, effect->nextIndex, 1);
    } else {
        radius = 500.0f;
        textureLoadTileFromTable(0, effect->currentIndex, 0);
        textureLoadTileFromTable(0, effect->nextIndex, 1);
    }
    colorLerpRgba(envColor, envFrom, envTo, blend);
    envColor[3] = alpha;
    colorLerpRgba(primColor, primFrom, primTo, blend);
    primColor[3] = effect->blend;
    frameSetOverlayEnvColor(envColor);
    frameOverlaySetPrimColor(primColor);
    for (i = 0; i < views; i++) {
        if (pointInsideRadius((s32)scene, i, position->x, position->z)
            && !sceneViewSphereIsCulled(position->x, position->z, radius, &scene->views[i])) {
            player = playerGetRecord(i);
            camera = playerGetCamera(player);
            perspNorm = player->perspNorm;
            projection = &player->matrix;
            frameCallList1((void *)playerGetValue0F4(player));
            frameLoadProjectionOverlay(projection, perspNorm);
            matrixAppendCachedList1Alt(&camera->view, 1);
            frameCallList1((void *)effect->displayList);
        }
    }
}

/**
 * Draw a flat sign, or the sides of a box or a wedge, around an effect for each view.
 * @param effect the effect
 */
void effectDrawOverlayQuad(EffectKind2B *effect) {
    Vec3f corners[4];
    u8 envColor[4];
    u8 primColor[4];
    Vec3f *position;
    AttachedCamera *camera;
    PlayerRecord *player;
    ViewMatrix *projection;
    f32 width;
    f32 height;
    s32 views;
    s32 i;
    s32 side;
    Vec3f *point;
    u8 phase;
    u16 perspNorm;

    menuAppendBackgroundList(1);
    textureLoadTileFromTable(2, effect->currentIndex, 0);
    textureLoadTileFromTable(2, effect->nextIndex, 1);
    gfxAppendSlotMatrixList1(2);
    views = gameModeGet();
    phase = effect->envPhase;
    colorLerpRgba(envColor, D_80142CB0, D_auto_80142CB4, PHASE_WAVE(phase) / 127.0f);
    phase = effect->primPhase;
    colorLerpRgba(primColor, D_auto_80142CB8, D_auto_80142CBC, PHASE_WAVE(phase) / 127.0f);
    primColor[3] = effect->blend;
    frameSetOverlayEnvColor(envColor);
    frameOverlaySetPrimColor(primColor);
    width = effect->halfWidth;
    height = effect->halfHeight;
    position = &effect->position;
    for (i = 0; i < views; i++) {
        player = playerGetRecord(i);
        camera = playerGetCamera(player);
        perspNorm = player->perspNorm;
        projection = &player->matrix;
        frameCallList1((void *)playerGetValue0F4(player));
        frameLoadProjectionOverlay(projection, perspNorm);
        matrixAppendCachedList1Alt(&camera->view, 1);
        switch (effect->shape) {
        case 2:
            planePointFromBasis(camera, position, -width, -height, &corners[0]);
            planePointFromBasis(camera, position, width, -height, &corners[1]);
            planePointFromBasis(camera, position, width, height, &corners[2]);
            planePointFromBasis(camera, position, -width, height, &corners[3]);
            frameEmitQuad((s32)effect, (f32 (*)[3])corners);
            break;
        case 4:
            for (side = 0; side < 4; side++) {
                s32 *row = D_auto_80142BE0[side];

                point = &D_auto_80142B80[row[0]];
                PLACE_CORNER(corners[0], point);
                point = &D_auto_80142B80[row[1]];
                PLACE_CORNER(corners[1], point);
                point = &D_auto_80142B80[row[2]];
                PLACE_CORNER(corners[2], point);
                point = &D_auto_80142B80[row[3]];
                PLACE_CORNER(corners[3], point);
                frameEmitQuad((s32)effect, (f32 (*)[3])corners);
            }
            break;
        case 3:
            for (side = 0; side < 3; side++) {
                s32 *row = D_auto_80142C68[side];

                point = &D_auto_80142C20[row[0]];
                PLACE_CORNER(corners[0], point);
                point = &D_auto_80142C20[row[1]];
                PLACE_CORNER(corners[1], point);
                point = &D_auto_80142C20[row[2]];
                PLACE_CORNER(corners[2], point);
                point = &D_auto_80142C20[row[3]];
                PLACE_CORNER(corners[3], point);
                frameEmitQuad((s32)effect, (f32 (*)[3])corners);
            }
            break;
        }
    }
}
#include <ultra64.h>
#include "game/sys_80076000.h"
#include "shared/bt_span_1000_code_800a9fc4.h"

void frameEmitQuad(s32 unused, f32 (*v)[3]) {
    f32 one = 1.0f;
    D_80142CC0 += 0x64;
    frameBeginVertexBatch();
    frameSetViewportScale(one, one);
    frameAddVertexXYZ((*v)[0], (*v)[1], (*v)[2]);
    v++;
    frameSetViewportScale(0.0f, one);
    frameAddVertexXYZ((*v)[0], (*v)[1], (*v)[2]);
    v++;
    frameSetViewportScale(0.0f, 0.0f);
    frameAddVertexXYZ((*v)[0], (*v)[1], (*v)[2]);
    v++;
    frameSetViewportScale(one, 0.0f);
    frameAddVertexXYZ((*v)[0], (*v)[1], (*v)[2]);
    frameEmitVertexLoadOverlay();
    frameEmitTriangleOverlay(0, 1, 2);
    frameEmitTriangleOverlay(0, 2, 3);
}

#include "shared/bt_records.h"
#include "shared/bt_externs.h"

void effectDispatchIfListNotFull(EffectKind2B *obj) {
    void *other = obj;

    if (frameListsIsFull() == 0) {
        if (obj->shape < 2) {
            effectDrawOverlayDisc(obj);
        } else {
            effectDrawOverlayQuad(other);
        }
    }
}
void unitCancelValue1C(EffectKind2B *record, s32 enabled)
{
    if (enabled == 0) {
        record->lifetime = 0;
    }
}
