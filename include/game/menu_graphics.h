#ifndef GAME_MENU_GRAPHICS_H
#define GAME_MENU_GRAPHICS_H

#include <ultra64.h>

extern f32 D_800736F4;
extern f32 D_800738A8;
extern s32 D_800736A0;
extern s32 D_800736A8;
extern s32 D_800736E8;
extern s32 D_800737C0;
extern s32 D_800737CC;
extern s32 D_800737DC;
extern s32 D_800737E8;
extern s32 D_800737F4;
extern s32 D_80073804;
extern s32 D_80073814;
extern s32 D_80073824;
extern s32 D_80073838;
extern s32 D_80073840;
extern s32 D_80073848;
extern s32 D_80073850;
extern s32 D_80073854;
extern s32 D_80073860;
extern s32 D_80073874;
extern s32 D_80073884;
extern s32 D_8007389C;
extern s32 D_80134AAC;
extern s32 D_auto_800736B4;
extern s32 D_auto_800736C4;
extern s32 D_auto_800736D0;
extern s32 D_auto_800736E0;
extern s32 D_auto_80073858;
extern s32 D_auto_80073894;
extern s32 D_auto_80134AD4;
extern s32 D_auto_80134AFC;
extern s32 D_auto_80134B24;
extern s32 D_auto_80134B38;
extern s32 D_auto_80134B48;
extern s32 D_auto_80134B58;
extern s32 D_auto_80134B68;
extern s32 D_auto_80134B78;
extern s32 D_auto_80134BE0;
extern s32 D_auto_80134DE0;
extern s32 D_auto_80134E40;
extern s8 D_80073698;
extern u8 D_auto_80135766;

/* The gangs, by gang. */
extern s32 D_auto_80134030[];    /* how wide its name is drawn */
extern s32 D_auto_80134960[];    /* the text about it */
extern f32 D_auto_80134988[][4]; /* its four abilities, each from 0 to 1 */
extern s32 D_auto_80134A28[];    /* the picture of its first weapon, 0 for none */
extern s32 D_auto_80134A50[];    /* the picture of its second weapon, 0 for none */

s32 gfxDrawTextureTileScaledAlt(Gfx **, u8 *, u8 *, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, f32, f32);

#endif
