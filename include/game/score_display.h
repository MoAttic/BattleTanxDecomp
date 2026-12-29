#ifndef GAME_SCORE_DISPLAY_H
#define GAME_SCORE_DISPLAY_H

#include <ultra64.h>

extern f32 D_80074044;
extern f32 D_8007411C;
extern s32 D_80073F50;
extern s32 D_80073F58;
extern s32 D_80073F70;
extern s32 D_80073F88;
extern s32 D_80073FA4;
extern s32 D_80073FBC;
extern s32 D_80073FC4;
extern s32 D_80073FDC;
extern s32 D_80073FE8;
extern s32 D_80073FFC;
extern s32 D_80074008;
extern s32 D_80074024;
extern s32 D_80074038;
extern s32 D_800740C0;
extern s32 D_800740C8;
extern s32 D_800740E8;
extern s32 D_800740F8;
extern s32 D_80074110;
extern s32 D_auto_80074018;
extern s32 D_auto_800740D4;
extern s32 D_auto_80074108;
extern s32 D_auto_80135210;
extern s32 D_auto_80135224;
extern s32 D_auto_8013523B;
extern s32 D_auto_8013524F;
extern s32 D_auto_80135263;
extern s32 D_auto_80135274;
extern s32 D_auto_80135284;
extern s32 D_auto_80135294;
extern s32 D_auto_80328408;
extern s32 D_auto_8032840C;
extern s8 D_80073D34;
extern s8 D_800740AC;
extern s8 D_800740B4;

s32 value803B75ACSet(s32);

/* The controller setup screen. The first three are pictures of the frame of each player. */
extern s32 D_80134FF0[];         /* its title */
extern s32 D_auto_80135000[];    /* its side */
extern s32 D_auto_80135010[];    /* its foot */
extern u8 D_auto_80135020[];     /* the picture of a button, by the number of its bit from 1 on */
extern s32 D_auto_80135044[];    /* where the frames begin, by the number of players */
extern char D_80135058[][9][11]; /* what the rows are called, by preset */
extern char D_801351E4[][9];     /* what the presets are called */

#endif
