#ifndef SHARED_BT_SPAN_1000_CODE_800A27D0_H
#define SHARED_BT_SPAN_1000_CODE_800A27D0_H
#include <ultra64.h>
/* The direct caller overwrites v0 immediately after this call. */
extern void callbackControlSetFF(s32);
#include "shared/bt_callback_state.h"
extern s32 callbackWordFlagGet(struct PlayerRecord *player);





extern s32 callbackWordValueGet(struct PlayerRecord *player);


struct PlayerRecord;
extern void playerCameraAttachToUnit(struct PlayerRecord *player);


extern void playerAddPoint(s32 arg0, float *arg1, s32 arg2, s32 arg3);















#endif
