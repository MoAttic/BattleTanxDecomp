#include "shared/bt_records.h"
#ifndef BT_MENU_RENDER_H
#define BT_MENU_RENDER_H
#include <ultra64.h>
#include "shared/bt_gfx.h"

/* Menu drawing and timer interfaces reconstructed from the callee argument
 * reads. Existing scalar return contracts are retained when this caller
 * ignores their result. The timer returns its 64-bit O32 v0/v1 pair. */
/* The address of a picture of the unpacked screen: the screen begins with the offsets of its pictures. The sum is made of
 * numbers, as the cartridge makes it. A picture is a palette of 0x200 bytes and its pixels. */
#define SCREEN_PICTURE(index) (((u32 *)D_803275F4)[index] + (u32)D_803275F4)

/* Draw a picture of the screen file in its own colors. */
#define SCREEN_DRAW_PICTURE(index, x, y, width, height) \
    gDPLoadTLUT_pal256(D_803276D4++, SCREEN_PICTURE(index)); \
    gfxDrawTextureTileScaled(&D_803276D4, (u8 *)(SCREEN_PICTURE(index) + 0x200), 2, 1, width, height, 32, 32, x, y, width, height, 0, 0, \
                             1.0f, 1.0f);

/* The color of the text of a menu row: the chosen one stands out. */
#define MENU_ROW_COLOR(chosen) \
    if (chosen) { \
        textSetColor(255, 80, 0, 255); \
    } else { \
        textSetColor(150, 10, 0, 255); \
    }

s32 soundStopSlot(s32);
void screenTransitionSetup(s32 previous, s32 next);
s32 titleScreenRun(void);
s32 introScreenRun(void);
#include "game/warning_screen_draw.h"
s32 creditsImageScreenRun(void);
s32 imageScreen1Run(void);
s32 digitScreenRun(void);
s32 optionsScreenRun(void);
s32 settingsScreenRun(void);
s32 imageScreen4Run(void);
s32 controllerSetupScreenRun(void);
s32 menuRunPlayerSelect(void);
s32 indexScreenRun(void);
void value801416F0SetFA(void);
void audioForwardCall80079C20(s32);
int gameMusicStop(void);
void musicSetVolume(int);
void introScreenDrawState01(void);
void introScreenDrawState02(void);
void introScreenDrawState03(void);
void introScreenDrawState05(void);
void introScreenDrawState06(void);
void introScreenDrawState07(void);
void introScreenDrawState08(void);
void introScreenDrawState0A(void);
void introScreenDrawState0B(void);
void introScreenDrawState0C(void);
void introScreenDrawState0D(void);
void introScreenDrawState0F(void);
void introScreenDrawState10(void);
void introScreenDrawState11(void);
void introScreenDrawState12(void);
s32 stringLength(const u8 *text);
#include "game/legal_screen_state.h"
void gfxAppendFilledRect(Gfx **list, s32 x, s32 y, s32 width, s32 height, s32 red, s32 green, s32 blue, s32 alpha);
void tableSelectIndex(s32);
void textSetPosition(int, int);
void textSetColor(int, int, int, int);
void textDrawStringCentered(Gfx **, char *, int, int);
extern void gfxSetTextRenderState(Gfx **gfxp);
void introScreenDrawFrame(f32 unused);

#endif
