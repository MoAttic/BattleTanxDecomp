#ifndef GAME_MENU_CALLBACKS_H
#define GAME_MENU_CALLBACKS_H

#include <ultra64.h>
#include "game/mapped_calls.h"
#include "game/cart_boot.h"
#include "span_1000/code_800aa098.h"

#include "game/screen_data.h"

typedef void (*MenuCallback)();
extern MenuCallback D_auto_80327678[21];
extern u8 *D_auto_801B4AA4, *D_auto_80327618, *D_auto_8032761C;
extern s32 D_auto_80327610, D_auto_80327674, D_auto_803276CC;
extern u8 D_auto_B02E2CD0;

void screenLoadImage7(void);
void optionsScreenDraw(s32);
void screenLoadImage3(void);
void screenLoadImage8(void);
void saveScreenDraw(void);
void screenLoadImage5(void);
void screenLoadImage9(void);

#endif
