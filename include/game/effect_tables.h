#ifndef GAME_EFFECT_TABLES_H
#define GAME_EFFECT_TABLES_H

#include <ultra64.h>
#include "shared/bt_span_1000_code_8008b1f0.h"

/* The four kinds of turrets, by their size. */
extern s16 D_auto_80125FC0[4]; /* how far a ray goes */
extern s16 D_auto_80125FC8[4]; /* how fast the turret turns */
extern Vec3f D_auto_80125FD0[4]; /* the left barrel */
extern s32 D_auto_80126000[4]; /* the model of the left barrel, before the right one, or 0 */
extern f32 D_auto_80126018[4]; /* how far a shot pushes the barrel back */
extern s32 D_auto_80126028[4]; /* the weapon */
extern u32 D_auto_80126048[4]; /* one in how many shots ends the search for who hit it */
extern s32 D_auto_80126058[4]; /* 1 when the time between two shots changes */

extern f32 D_auto_80126068[5]; /* the time to the next shot, by shotIndex */
extern f32 D_80126080[]; /* what stretches the time of a turret, by the boxes of its team */
extern s32 D_801B4AA8;

s32 refCountGet(u8);
s32 objectSetLinkIfEmpty(void *, void *);

#endif
