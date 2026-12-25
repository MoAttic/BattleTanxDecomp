#include <ultra64.h>
#include "game/display_state.h"
#include "game/sys_80076000.h"

s32 D_80142B50[4] = {
    0x0, 0x400, 0x0, 0x400,
};

s32 D_80142B60[4] = {
    0x0, 0x0, 0x400, 0x400,
};

u16 D_80142B70[8] = {
    5, 0, 7, 4, 1, 2, 3, 6,
};

f32 cubeVertices[8][3] = {
    { -1.0f, -1.0f, -1.0f },
    { -1.0f, -1.0f, 1.0f },
    { 1.0f, -1.0f, 1.0f },
    { 1.0f, -1.0f, -1.0f },
    { -1.0f, 1.0f, -1.0f },
    { -1.0f, 1.0f, 1.0f },
    { 1.0f, 1.0f, 1.0f },
    { 1.0f, 1.0f, -1.0f },
};

s32 cubeFaces[4][4] = {
    { 0, 1, 5, 4 },
    { 1, 2, 6, 5 },
    { 2, 3, 7, 6 },
    { 3, 0, 4, 7 },
};

f32 prismVertices[6][3] = {
    { -0.5f, -1.0f, 0.288f },
    { 0.5f, -1.0f, 0.288f },
    { 0.0f, -1.0f, -0.577f },
    { -0.5f, 1.0f, 0.288f },
    { 0.5f, 1.0f, 0.288f },
    { 0.0f, 1.0f, -0.577f },
};

s32 prismFaces[3][4] = {
    { 0, 1, 4, 3 },
    { 1, 2, 5, 4 },
    { 2, 0, 3, 5 },
};

u8 burstColorOuter[4] = {
    0xFF, 0xFF, 0x00, 0xFF,
};

u8 burstColorInner[4] = {
    0xFF, 0xFF, 0x40, 0xFF,
};

u8 burstColorFlash[4] = {
    0xFF, 0x00, 0x00, 0xFF,
};

u8 burstColorEdge[4] = {
    0x80, 0x00, 0x00, 0xFF,
};

u8 burstColorSmoke[4] = {
    0x80, 0x80, 0x80, 0xFF,
};

u8 D_80142CAC[4] = {
    0x40, 0x40, 0x00, 0xFF,
};
