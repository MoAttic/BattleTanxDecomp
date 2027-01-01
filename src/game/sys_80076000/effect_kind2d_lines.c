#include "game/unit_actions.h"
#include "game/render_calls.h"
#include "include_asm.h"

#include "shared/bt_span_1000_code_8008b1f0.h"
#include "game/sys_80076000.h"
#include "shared/bt_span_1000_code_800f29f0.h"
#include "span_1000/code_8008f4ec.h"










s32 effectSpawnKind2D(EffectKind2DParams *params)
{
    EffectKind2D *effect;
    u8 phase;

    effect = effectAllocate(1, 0x2D, 0x3C);
    if (effect == 0) {
        return -1;
    }
    effect->position = params->position;
    effect->angle = params->angle;
    effect->spawnArgument = params->spawnArgument;
    effect->panelCount = params->panelCount;
    effect->lifetime = params->lifetime;
    effect->halfWidth = params->halfWidth;
    effect->halfHeight = params->halfHeight;
    phase = randomNext() & 7;
    effect->frame = phase;
    effect->glow = 0x80;
    effect->nextFrame = (phase + 1) % D_80142CD0;
    effect->envPhase = randomNext();
    effect->primPhase = randomNext();
    effect->frameBlend = 0;
    effect->frameBlendStep = 0x80;
    return 0;
}

#include <ultra64.h>
#include "shared/bt_records.h"
#include "shared/bt_externs.h"

void effectUpdateKind2DFrames(EffectKind2D *effect) {
    s32 timer;
    u16 phase;

    timer = effect->lifetime;
    if (timer != -1) {
        if (timer != 0) {
            effect->lifetime = timer - 1;
        }
    }
    if (effect->glow > 0) {
        effect->glow -= randomNext() & 1;
        if (effect->glow < 0) {
            effect->glow = 0;
        }
    }
    effect->envPhase++;
    effect->primPhase++;
    phase = effect->frameBlend + effect->frameBlendStep;
    effect->frameBlend = phase;
    if (phase >= 0x100) {
        effect->frame++;
        effect->nextFrame++;
        effect->frame = effect->frame % D_80142CD0;
        effect->frameBlend = 0;
        effect->nextFrame = effect->nextFrame % D_80142CD0;
    }
}
#include "game/sys_80076000.h"
#include "shared/bt_span_1000_code_800f29f0.h"
inline void quadCornersKind2D(EffectKind2D *quad, f32 *center, f32 corners[4][3]) {
    u16 angle = quad->angle;
    f32 cosValue = angleCos(angle);
    f32 dz = quad->halfWidth * -angleSin(angle);
    f32 h = quad->halfHeight;
    f32 dx = quad->halfWidth * cosValue;

    corners[0][2] = corners[3][2] = center[2] + dz;
    corners[0][0] = corners[3][0] = center[0] + dx;
    corners[1][2] = corners[2][2] = center[2] - dz;
    corners[1][0] = corners[2][0] = center[0] - dx;
    corners[0][1] = corners[1][1] = center[1] - h;
    corners[2][1] = corners[3][1] = center[1] + h;
}

#include "game/mapped_calls.h"
#include "game/mapped_data.h"
#include "shared/bt_span_1000_code_8008011c.h"
#include "game/overlay_drawing.h"
#include "shared/bt_player.h"

/**
 * Draw a rectangle with the texture that is loaded.
 * @param corners its four corners
 * @param low the start of the texture
 * @param high its end
 */
static inline void frameEmitTexturedQuad(f32 corners[4][3], f32 low, f32 high) {
    frameBeginVertexBatch();
    frameSetViewportScale(low, high);
    frameAddVertexXYZ(corners[0][0], corners[0][1], corners[0][2]);
    frameSetViewportScale(high, high);
    frameAddVertexXYZ(corners[1][0], corners[1][1], corners[1][2]);
    frameSetViewportScale(high, low);
    frameAddVertexXYZ(corners[2][0], corners[2][1], corners[2][2]);
    frameSetViewportScale(low, low);
    frameAddVertexXYZ(corners[3][0], corners[3][1], corners[3][2]);
    frameEmitVertexLoadOverlay();
    frameEmitTriangleOverlay(0, 1, 2);
    frameEmitTriangleOverlay(0, 2, 3);
}

/**
 * Draw one panel of a glowing line for each view: two layers of light, then its picture.
 * @param line the line
 * @param center the middle of the panel
 */
void effectKind2DDrawLineTextured(EffectKind2D *line, f32 *center) {
    f32 corners[4][3];
    u8 envColor[4];
    u8 primColor[4];
    f32 point[3];
    AttachedCamera *camera;
    PlayerRecord *player;
    u16 perspNorm;
    ViewMatrix *projection;
    f32 cosine;
    f32 sine;
    f32 depthX;
    f32 depthZ;
    f32 low;
    f32 high;
    s32 views;
    s32 i;
    s32 pass;
    u8 phase;

    phase = line->envPhase;
    colorLerpRgba(envColor, D_80142CD8, D_auto_80142CDC, PHASE_WAVE(phase) / 127.0f);
    phase = line->primPhase;
    colorLerpRgba(primColor, D_auto_80142CE0, D_auto_80142CE4, PHASE_WAVE(phase) / 127.0f);
    frameSetVertexColor(primColor);
    frameSetOverlayEnvColor(envColor);
    D_80142CD4[0] = D_80142CD4[1] = D_80142CD4[2] = line->glow;
    frameOverlaySetPrimColor(D_80142CD4);
    menuAppendBackgroundList(4);
    textureLoadBlockFromTable(1, 0);
    gfxAppendSlotMatrixList1(2);
    perspNorm = 0;
    views = gameModeGet();
    cosine = angleCos(line->angle);
    sine = angleSin(line->angle);
    depthZ = cosine * 4.0f;
    depthX = sine * 4.0f;
    projection = NULL;
    high = 1.0f;
    low = 0.0f;
    for (pass = 0; pass < 2; pass++) {
        point[0] = center[0] + depthX * pass;
        point[2] = center[2] + depthZ * pass;
        point[1] = center[1];
        quadCornersKind2D(line, point, corners);
        for (i = 0; i < views; i++) {
            player = playerGetRecord(i);
            camera = playerGetCamera(player);
            projection = &player->matrix;
            perspNorm = player->perspNorm;
            frameCallList1((void *)playerGetValue0F4(player));
            frameLoadProjectionOverlay(projection, perspNorm);
            matrixAppendCachedList1Alt(&camera->view, 1);
            frameEmitTexturedQuad(corners, low, high);
        }
    }
    menuAppendBackgroundList(3);
    textureLoadTileFromTable(0, line->frame, 1);
    high = 1.0f;
    low = 0.0f;
    for (pass = 0; pass < 2; pass++) {
        point[0] = center[0] + depthX * pass;
        point[2] = center[2] + depthZ * pass;
        point[1] = center[1];
        quadCornersKind2D(line, point, corners);
        for (i = 0; i < views; i++) {
            player = playerGetRecord(i);
            camera = playerGetCamera(player);
            frameCallList1((void *)playerGetValue0F4(player));
            frameLoadProjectionOverlay(projection, perspNorm);
            matrixAppendCachedList1Alt(&camera->view, 1);
            frameEmitTexturedQuad(corners, low, high);
        }
    }
}
void effectKind2DDrawLine(EffectKind2D *line) {
    f32 pos[3];
    f32 c;
    f32 step;
    f32 s;
    f32 dx;
    f32 dz;
    s32 i;

    i = 0;
    c = angleCos(line->angle);
    s = angleSin(line->angle);
    step = line->halfWidth + line->halfWidth;
    dz = step * -s;
    dx = step * c;
    pos[2] = line->position.z - dz * line->panelCount / 2.0f;
    pos[0] = line->position.x - dx * line->panelCount / 2.0f;
    pos[1] = line->position.y;
    for (; i < line->panelCount; i++) {
        effectKind2DDrawLineTextured(line, pos);
        pos[2] += dz;
        pos[0] += dx;
    }
}

INCLUDE_DATA("span_1000", D_800755A4);
