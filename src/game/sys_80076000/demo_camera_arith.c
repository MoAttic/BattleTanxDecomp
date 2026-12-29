#include "game/render_calls.h"
#include "include_asm.h"
#include <ultra64.h>
#include "game/sys_80076000.h"
#include "shared/bt_span_1000_code_800f29f0.h"
#include "game/mapped_data.h"
#include "game/ai_commands.h"
#include "game/effect_drawing.h"

/* The 64 bit words one line of a loaded tile takes, by the bytes of a texel, and for four bit texels. */
#define TILE_LINE(start, end, bytes) ((((end) - (start) + 1) * (bytes) + 7) >> 3)
#define TILE_LINE_4B(start, end) (((((end) - (start) + 1) >> 1) + 7) >> 3)

/**
 * Cover an area of the screen with a texture larger than the texture memory, tile by tile and at a scale.
 * @param list the display list
 * @param texture the picture
 * @param format its format
 * @param size its texel size
 * @param width its width
 * @param height not read
 * @param tileWidth the width of a tile
 * @param tileHeight the height of a tile
 * @param x the left edge on the screen
 * @param y the top edge
 * @param drawWidth how wide to draw
 * @param drawHeight how high to draw
 * @param offsetX where to start in the picture, along x
 * @param offsetY where to start along y
 * @param scaleX texels for each pixel along x
 * @param scaleY texels for each pixel along y
 */
void gfxDrawTextureTileScaled(void *list, void *texture, s32 format, s32 size, s32 width, s32 height,
                   s32 tileWidth, s32 tileHeight, s32 x, s32 y, s32 drawWidth, s32 drawHeight,
                   s32 offsetX, s32 offsetY, f32 scaleX, f32 scaleY) {
    Gfx *cmd = *(Gfx **)list;
    s32 bytes = size;
    s32 dsdx, dtdy, stepX, stepY;
    s32 left, top, right, bottom, s, t, startX, startY;

    switch ((u32)bytes) {
    case G_IM_SIZ_4b:
        bytes = G_IM_SIZ_4b_LINE_BYTES;
        break;
    case G_IM_SIZ_8b:
        bytes = G_IM_SIZ_8b_LINE_BYTES;
        break;
    case G_IM_SIZ_16b:
        bytes = G_IM_SIZ_16b_LINE_BYTES;
        break;
    case G_IM_SIZ_32b:
        bytes = G_IM_SIZ_32b_LINE_BYTES;
        break;
    }
    dsdx = (s32)(scaleX * 1024.0f);
    dtdy = (s32)(scaleY * 1024.0f);
    stepX = (s32)(tileWidth / scaleX);
    stepY = (s32)(tileHeight / scaleY);
    for (top = y, t = offsetY; top < y + drawHeight; top += stepY, t += tileHeight) {
        for (left = x, s = offsetX; left < x + drawWidth; left += stepX, s += tileWidth) {
            gDPSetTextureImage(cmd++, format, size, width, texture);
            gDPSetTile(cmd++, format, size, TILE_LINE(s, s + tileWidth, bytes), 0, G_TX_LOADTILE, 0,
                       G_TX_CLAMP, 0, 0, G_TX_CLAMP, 0, 0);
            gDPLoadSync(cmd++);
            gDPLoadTile(cmd++, G_TX_LOADTILE, s * 4, t * 4, (s + tileWidth) * 4, (t + tileHeight) * 4);
            gDPPipeSync(cmd++);
            gDPSetTile(cmd++, format, size, TILE_LINE(s, s + tileWidth, bytes), 0, G_TX_RENDERTILE, 0,
                       G_TX_CLAMP, 0, 0, G_TX_CLAMP, 0, 0);
            gDPSetTileSize(cmd++, G_TX_RENDERTILE, 0, 0, tileWidth * 4, tileHeight * 4);
            right = MIN(left + stepX, x + drawWidth);
            bottom = MIN(top + stepY, y + drawHeight);
            right <<= 2;
            bottom <<= 2;
            startX = left << 2;
            startY = top << 2;
            gSPScisTextureRectangle(cmd++, startX, startY, right, bottom, G_TX_RENDERTILE, 0, 0, dsdx, dtdy);
        }
    }
    *(Gfx **)list = cmd;
}

/**
 * The same for a picture of 16 colors.
 * @param list the display list
 * @param texture the picture
 * @param format not read
 * @param width its width
 * @param height not read
 * @param tileWidth the width of a tile
 * @param tileHeight the height of a tile
 * @param x the left edge on the screen
 * @param y the top edge
 * @param drawWidth how wide to draw
 * @param drawHeight how high to draw
 * @param offsetX where to start in the picture, along x
 * @param offsetY where to start along y
 * @param scaleX texels for each pixel along x
 * @param scaleY texels for each pixel along y
 */
void gfxDrawTextureTileScaledAlt(void *list, void *texture, s32 format, s32 width, s32 height,
                   s32 tileWidth, s32 tileHeight, s32 x, s32 y, s32 drawWidth, s32 drawHeight,
                   s32 offsetX, s32 offsetY, f32 scaleX, f32 scaleY) {
    Gfx *cmd = *(Gfx **)list;
    s32 dsdx, dtdy, stepX, stepY;
    s32 left, top, right, bottom, s, t, startX, startY;

    dsdx = (s32)(scaleX * 1024.0f);
    dtdy = (s32)(scaleY * 1024.0f);
    stepX = (s32)(tileWidth / scaleX);
    stepY = (s32)(tileHeight / scaleY);
    for (top = y, t = offsetY; top < y + drawHeight; top += stepY, t += tileHeight) {
        for (left = x, s = offsetX; left < x + drawWidth; left += stepX, s += tileWidth) {
            gDPSetTextureImage(cmd++, G_IM_FMT_CI, G_IM_SIZ_8b, width >> 1, texture);
            gDPSetTile(cmd++, G_IM_FMT_CI, G_IM_SIZ_8b, TILE_LINE_4B(s, s + tileWidth), 0, G_TX_LOADTILE, 0,
                       G_TX_CLAMP, 0, 0, G_TX_CLAMP, 0, 0);
            gDPLoadSync(cmd++);
            gDPLoadTile(cmd++, G_TX_LOADTILE, s * 2, t * 4, (s + tileWidth) * 2, (t + tileHeight) * 4);
            gDPPipeSync(cmd++);
            gDPSetTile(cmd++, G_IM_FMT_CI, G_IM_SIZ_4b, TILE_LINE_4B(s, s + tileWidth), 0, G_TX_RENDERTILE, 0,
                       G_TX_CLAMP, 0, 0, G_TX_CLAMP, 0, 0);
            gDPSetTileSize(cmd++, G_TX_RENDERTILE, 0, 0, tileWidth * 4, tileHeight * 4);
            right = MIN(left + stepX, x + drawWidth);
            bottom = MIN(top + stepY, y + drawHeight);
            right <<= 2;
            bottom <<= 2;
            startX = left << 2;
            startY = top << 2;
            gSPScisTextureRectangle(cmd++, startX, startY, right, bottom, G_TX_RENDERTILE, 0, 0, dsdx, dtdy);
        }
    }
    *(Gfx **)list = cmd;
}

void demoCameraInit(void)
{
    u8 first;
    first = randomNext() % (u32)D_80141050;
    D_8035BC40.glow = 0;
    D_8035BC40.frame = first;
    D_8035BC40.nextFrame = (u32)(first + 1) % (u32)D_80141050;
    D_8035BC40.envPhase = randomNext();
    D_8035BC40.primPhase = randomNext();
    D_8035BC40.frameBlend = 0;
    D_8035BC40.frameBlendStep = 0x80;
    D_8035BC40.halfWidth = 10.0f;
    D_8035BC40.halfHeight = 10.0f;
    perspectiveBuildMatrix(&D_8035BC80, &D_8035BCC4, 37.0f, 4.0f / 3.0f, 16.0f, 8000.0f, 1.0f);
}

#include "shared/bt_records.h"
#include "shared/bt_externs.h"

/**
 * Find the corners of an upright rectangle about a point.
 * @param extents the line that holds its half width and half height
 * @param center the middle
 * @param corners receives the four corners
 */
inline void quadCornersFromExtents(EffectKind2D *extents, Vec3f *center, Vec3f *corners) {
    f32 cosine = angleCos(0);
    f32 offsetZ = extents->halfWidth * -angleSin(0);
    f32 halfHeight = extents->halfHeight;
    f32 offsetX = extents->halfWidth * cosine;

    corners[0].z = corners[3].z = center->z + offsetZ;
    corners[0].x = corners[3].x = center->x + offsetX;
    corners[1].z = corners[2].z = center->z - offsetZ;
    corners[1].x = corners[2].x = center->x - offsetX;
    corners[0].y = corners[1].y = center->y - halfHeight;
    corners[2].y = corners[3].y = center->y + halfHeight;
}
#include "game/overlay_drawing.h"
#include "game/frame_state.h"
#include "shared/bt_span_1000_code_800f45c8.h"
/**
 * Draw a rectangle with the texture that is loaded.
 * @param corners its four corners
 * @param low the start of the texture
 * @param high its end
 */
static inline void overlayEmitQuad(Vec3f *corners, f32 low, f32 high) {
    frameBeginVertexBatch();
    frameSetViewportScale(low, high);
    frameAddVertexXYZ(corners[0].x, corners[0].y, corners[0].z);
    frameSetViewportScale(high, high);
    frameAddVertexXYZ(corners[1].x, corners[1].y, corners[1].z);
    frameSetViewportScale(high, low);
    frameAddVertexXYZ(corners[2].x, corners[2].y, corners[2].z);
    frameSetViewportScale(low, low);
    frameAddVertexXYZ(corners[3].x, corners[3].y, corners[3].z);
    frameEmitVertexLoadOverlay();
    frameEmitTriangleOverlay(0, 1, 2);
    frameEmitTriangleOverlay(0, 2, 3);
}

/**
 * Draw the glowing panel that turns behind a menu, and move its colors and its picture on.
 * @param arg0 the number of its light texture
 */
void hudDrawRotatingOverlay(s32 arg0) {
    Vec3f corners[4];
    Vec3f center;
    u8 envColor[4];
    u8 primColor[4];
    ViewMatrix view = {{{1.0f, 0.0f, 0.0f, 0.0f}, {0.0f, 1.0f, 0.0f, 0.0f}, {0.0f, 0.0f, 1.0f, 0.0f}, {0.0f, 0.0f, 0.0f, 1.0f}}, NULL};
    f32 cosine, sine, depthX, depthZ;
    s32 pass;
    u8 wave;

    D_auto_8035BCC0 = 0;
    matrixIdentity(view.matrix);
    matrixBuildLookAt(view.matrix, 375.0f, 65.0f, -1500.0f, 375.0f, 65.0f, -1300.0f, 0.0f, 1.0f, 0.0f);
    D_8035BC40.envPhase += 1;
    D_8035BC40.primPhase += 1;
    D_8035BC40.frameBlend += D_8035BC40.frameBlendStep;
    if ((u16)D_8035BC40.frameBlend >= 256) {
        D_8035BC40.frameBlend = 0;
        D_8035BC40.frame++;
        D_8035BC40.nextFrame++;
        D_8035BC40.frame %= (u32)D_80141050;
        D_8035BC40.nextFrame %= (u32)D_80141050;
    }
    /* Each phase runs up and then down again. */
    wave = D_8035BC40.envPhase;
    wave = (wave ^ ((s8)wave >> 7)) & 0x7F;
    colorLerpRgba(envColor, &D_80141124, &D_auto_80141128, wave / 127.0f);
    wave = D_8035BC40.primPhase;
    wave = (wave ^ ((s8)wave >> 7)) & 0x7F;
    colorLerpRgba(primColor, &D_auto_8014112C, &D_auto_80141130, wave / 127.0f);
    frameSetVertexColor(primColor);
    frameSetOverlayEnvColor(envColor);
    D_80141120[0] = D_80141120[1] = D_80141120[2] = D_8035BC40.glow;
    frameOverlaySetPrimColor(D_80141120);
    frameCallList1(&D_auto_801410B8);
    textureLoadBlockFromTable(3, arg0);
    gfxAppendSlotMatrixList1(2);
    cosine = angleCos(0);
    sine = angleSin(0);
    depthZ = cosine * 4.0f;
    depthX = sine * 4.0f;
    for (pass = 0; pass < 2; pass++) {
        f32 low = 0.0f;
        f32 high = 1.0f;

        center.x = depthX * pass + 375.0f;
        center.z = depthZ * pass + -1400.0f;
        center.y = 50.0f;
        quadCornersFromExtents(&D_8035BC40, &center, corners);
        playerGetCamera(playerGetRecord(0));
        frameLoadProjectionOverlay(D_8035BC80, D_8035BCC4);
        matrixAppendCachedList1Alt(&view, 1);
        overlayEmitQuad(corners, low, high);
    }
    frameCallList1(&D_auto_80141058);
    textureLoadTileFromTable(0, D_8035BC40.frame, 1);
    for (pass = 0; pass < 2; pass++) {
        f32 low = 0.0f;
        f32 high = 1.0f;

        center.x = depthX * pass + 375.0f;
        center.z = depthZ * pass + -1400.0f;
        center.y = 50.0f;
        quadCornersFromExtents(&D_8035BC40, &center, corners);
        playerGetCamera(playerGetRecord(0));
        frameLoadProjectionOverlay(D_8035BC80, D_8035BCC4);
        matrixAppendCachedList1Alt(&view, 1);
        overlayEmitQuad(corners, low, high);
    }
}

/**
 * Cover a rectangle of the screen with a color that may be translucent.
 * @param list the display list
 * @param x the left edge
 * @param y the top edge
 * @param width its width
 * @param height its height
 * @param red the red part
 * @param green the green part
 * @param blue the blue part
 * @param alpha how opaque it is
 */
void gfxAppendFilledRect(list, x, y, width, height, red, green, blue, alpha)
    Gfx **list;
    s32 x, y, width, height;
    s8 red, green, blue, alpha;
{
    Gfx *gfx = *list;

    gDPPipeSync(gfx++);
    gDPSetCombineMode(gfx++, G_CC_PRIMITIVE, G_CC_PRIMITIVE);
    gDPSetRenderMode(gfx++, G_RM_XLU_SURF, G_RM_XLU_SURF2);
    gDPSetPrimColor(gfx++, 1, 1, red, green, blue, alpha);
    gSPTextureRectangle(gfx++, x * 4, y * 4, (x + width) * 4, (y + height) * 4, 0, 0, 0, 1 << 10, 1 << 10);
    *list = gfx;
}

/**
 * Unpack a block: read its size, then single bytes and runs that repeat what stands in a window of the last 4096
 * bytes.
 * @param sourceSize the size of the packed block
 * @param source the packed block
 * @param destinationSize how much fits
 * @param destination receives the bytes
 * @return 0, or -1 when it is empty or does not fit
 */
s32 arithDecompressBlock(u32 sourceSize, u8 *source, u32 destinationSize, u8 *destination) {
    s32 i;
    u8 *place;
    u8 blank;
    s32 symbol;
    s32 offset;
    s32 length;
    s32 cursor;
    u32 written;

    D_auto_8035CD1C = 0;
    D_auto_8035CD20 = 0x20000;
    D_8035CD24 = 0;
    D_80362104 = 0;
    D_80362108 = 0;
    D_auto_803620F4 = sourceSize;
    D_803620FC = source;
    D_auto_803620F8 = destinationSize;
    D_auto_80362100 = destination;
    D_auto_8035BCD0 = *(u32 *)D_803620FC;
    D_803620FC += 4;
    if (D_auto_8035BCD0 == 0 || destinationSize < D_auto_8035BCD0) {
        return -1;
    }
    randomFillState();
    compressInitModel();
    blank = ' ';
    for (i = 4096 - 60 - 1, place = &D_auto_8035BCE0[i]; i >= 0; i--) {
        *place-- = blank;
    }
    cursor = 4096 - 60;
    written = 0;
    while (written < D_auto_8035BCD0) {
        symbol = arithDecodeSymbol();
        if (symbol < 256) {
            *D_auto_80362100++ = symbol;
            D_auto_8035BCE0[cursor++] = symbol;
            cursor &= 0xFFF;
            written++;
        } else {
            i = (cursor - arithDecodePosition() - 1) & 0xFFF;
            length = symbol - 253;
            for (offset = 0; offset < length; offset++) {
                symbol = D_auto_8035BCE0[(i + offset) & 0xFFF];
                *D_auto_80362100++ = symbol;
                D_auto_8035BCE0[cursor++] = symbol;
                cursor &= 0xFFF;
                written++;
            }
        }
    }
    return 0;
}
