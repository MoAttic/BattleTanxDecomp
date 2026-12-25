#include <ultra64.h>
#include "game/overlay_drawing.h"
#include "game/sys_80076000.h"

s32 D_80141050 = 7;

Gfx billboardSetupList[] = {
    gsDPPipeSync(),
    gsDPSetCycleType(G_CYC_2CYCLE),
    gsDPSetRenderMode(G_RM_PASS, G_RM_AA_XLU_SURF2),
    gsDPSetCombineLERP(0, 0, 0, TEXEL1, TEXEL0, 0, TEXEL1, 0,
        ENVIRONMENT, SHADE, COMBINED, SHADE, COMBINED, 0, SHADE, 0),
    gsDPSetTextureFilter(G_TF_BILERP),
    gsDPSetTextureConvert(G_TC_FILT),
    gsDPSetTexturePersp(G_TP_PERSP),
    gsDPSetTextureDetail(G_TD_CLAMP),
    gsDPSetTextureLOD(G_TL_TILE),
    gsDPSetTextureLUT(G_TT_NONE),
    gsSPClearGeometryMode(G_FOG),
    gsSPEndDisplayList(),
};

Gfx overlaySetupList[] = {
    gsDPPipeSync(),
    gsDPSetCycleType(G_CYC_1CYCLE),
    gsDPSetRenderMode(G_RM_AA_XLU_SURF, G_RM_AA_XLU_SURF2),
    gsSPTexture(0x8000, 0x8000, 0, G_TX_RENDERTILE, G_ON),
    gsDPSetCombineLERP(PRIMITIVE, 0, TEXEL0, 0, 0, 0, 0, TEXEL0,
        PRIMITIVE, 0, TEXEL0, 0, 0, 0, 0, TEXEL0),
    gsDPSetTextureFilter(G_TF_BILERP),
    gsDPSetTextureConvert(G_TC_FILT),
    gsDPSetTexturePersp(G_TP_PERSP),
    gsDPSetTextureDetail(G_TD_CLAMP),
    gsDPSetTextureLOD(G_TL_TILE),
    gsDPSetTextureLUT(G_TT_NONE),
    gsSPClearGeometryMode(G_FOG),
    gsSPEndDisplayList(),
};

u8 D_80141120[4] = {
    0x00, 0x00, 0x00, 0xFF,
};
