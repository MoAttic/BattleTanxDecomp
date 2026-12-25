#ifndef GAME_CART_CALLS_H
#define GAME_CART_CALLS_H

#include <ultra64.h>

/* code_800768e4 */
s32 cartCommandString202(u8 *arg0, s32 arg1);
s32 cartCommandString303(u8 *arg0, s32 arg1);
s32 cartCommand404(s32 arg0);
int cartCommand707(s32 arg0, s32 arg1, s32 arg2);

extern void cartRestoreInterrupts(int a);

#endif
