#ifndef GAME_OVERLAY_DRAWING_H
#define GAME_OVERLAY_DRAWING_H

#include <ultra64.h>
#include "game/mapped_calls.h"

extern f32 D_80074F88;
extern f32 D_80074FCC;
extern u8 D_80141120[4];
extern s32 D_80141124;
extern f32 D_auto_80074FD0;
extern f32 D_auto_80074FD4;
extern f32 D_auto_80074FD8;
extern f32 D_auto_80074FDC;
extern f32 D_auto_80074FE0;
extern f32 D_auto_80074FE4;
extern f32 D_auto_80074FE8;
extern f32 D_auto_80074FEC;
extern f32 D_auto_80074FF0;
extern f32 D_auto_80074FF4;
extern f32 D_auto_80074FF8;
extern s32 D_auto_80141058;
extern s32 D_auto_801410B8;
extern u8 D_auto_80141121;
extern u8 D_auto_80141122;
extern s32 D_auto_80141128;
extern s32 D_auto_8014112C;
extern s32 D_auto_80141130;
extern s32 D_auto_8035BCC0;
extern u8 D_80142CB0[4];
extern struct Vec3f D_auto_80142B80[8];
extern s32 D_auto_80142BE0[4][4];
extern struct Vec3f D_auto_80142C20[6];
extern s32 D_auto_80142C68[3][4];
extern u8 D_auto_80142CB4[4];
extern u8 D_auto_80142CB8[4];
extern u8 D_auto_80142CBC[4];
extern f32 D_80075590;
extern u8 D_80142CD4;
extern s32 D_80142CD8;
extern f32 D_auto_80075594;
extern f32 D_auto_80075598;
extern f32 D_auto_8007559C;
extern u8 D_auto_80142CD5;
extern u8 D_auto_80142CD6;
extern s32 D_auto_80142CDC;
extern s32 D_auto_80142CE0;
extern s32 D_auto_80142CE4;

void frameSetVertexColor(const u8 *);
void planePointFromBasis(void *, void *, f32, f32, void *);
void matrixAppendCachedList1Alt(void *, u8);
void frameLoadProjectionOverlay(void *, u16);
s32 gfxAppendSlotMatrixList1(s32);
void frameCallList1(void *);
void menuAppendBackgroundList(u16);
void textureLoadBlockFromTable(u32, u16);

#endif
