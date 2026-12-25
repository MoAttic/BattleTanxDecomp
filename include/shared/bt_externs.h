#ifndef SHARED_BT_EXTERNS_H
#define SHARED_BT_EXTERNS_H
#include <ultra64.h>
#include "shared/bt_records.h"
s32 stringSize(u8 *);
extern void matrixBuildLookAt(f32 mf[4][4], f32 eyeX, f32 eyeY, f32 eyeZ, f32 atX, f32 atY, f32 atZ,
                           f32 upX, f32 upY, f32 upZ);
extern f32 D_800710B4;
extern void targetSetRotationBasis(void *target, s32 value14, f32 height, s32 value10, u16 flags);
extern void matrixPackFixed(f32 values[4][4], s32 *packed);
extern s32 sceneLoadGroupSetRefCounted(Unknown80087634Part1 *bank, s32 set, s32 hold);
extern s16 modelLoadFromCart(Unknown80088280Part2 *src, Unknown80088280Part3 *dst, s32 index);
extern void vec3CopyToUnk30(void *target, void *vector);
extern f32 D_80071CDC;
extern Unknown8008FC9C D_80071C04;
extern void objectBuildTransformSinCos(Unknown8008FC9C *out, void *a, void *b, u16 c, s32 d, s32 e);
extern void sceneQueuePointForVisibleViews(s32 session, s32 model, Unknown8008FC9C *xf, void *b, s32 e);
extern f32 D_80071E9C;
extern void playerShowTimedMessage(void *owner, s32 key, f32 value);
extern void unitQueueDrawParts(void *member);
extern f32 D_80072C84;
extern s32 unitQueryNearbyByKind(CombatUnit *unit);
extern s32 entityFindReachablePoint(Unknown800A75EC *entity);
extern void unitSetModeFromVisibility(CombatUnit *unit, s32 active);
extern f32 D_80072DEC;
extern s32 pakDeleteFile(Unknown800A979CPart1 *pfs, u16 companyCode, u32 gameCode, u8 *gameName, u8 *extName);
extern s32 pakCountFreePages(Unknown800A979CPart1 *pfs, s32 *freeBytes);
extern char D_80073D70[];
extern char D_80073D84[];
extern void hudDrawStatusPanelTitled(s32 arg0, s32 arg1, s32 arg2, s32 arg3);
extern void hudDrawStatusPanelDetails(void);
extern void passwordFormatForLevel(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, char *out);
extern char D_80073C80[];
extern char D_80073D90[];
extern f32 D_800744F8;
extern void aiScoreContextInit(Unknown800E26DCPart2 *context, s16 memberId);
extern void aiQueueRunUntil(Unknown800E26DCPart2 *context, u32 depth);
extern void callbackStackPush(Unknown800E26DCPart1 *stack, s32 play);
extern void recordClearSixFields(void *record);
extern f32 D_800749A8;
extern s32 effectKind0CSpawn(void *spawnArgs, u16 arg1, u8 arg2, s16 arg3, s32 arg4, s32 arg5, s32 arg6, s32 arg7);
extern f64 D_80074DF8;
#include "game/video_fade.h"
extern Unknown80105290 D_80142904[48];
extern char D_80075424[];
extern char D_80075428[];
extern s32 frameListsIsFull(void);
extern void effectDrawOverlayDisc(Unknown8010CAE8 *obj);
extern void effectDrawOverlayQuad(void *obj);
extern void effectKind2DDrawLineTextured(Unknown8010D388 *line, f32 *pos);
extern f32 D_800755A0;
extern s32 sceneLoadGroupRefCounted(Unknown800874F4Part1 *bank, s32 group, s32 hold);
extern s32 modelCacheAddModel(Unknown800874F4Part1 *bank, s32 index, s32 hold);
extern f32 D_800749F0;
extern s32 unitUpdateSpatialBox(Unknown800A75EC *entity, s32 a, s32 b, u16 c);
extern s32 D_80138FBC;

extern s32 D_801B4AA8;

extern s32 D_802C13F0;

#endif
