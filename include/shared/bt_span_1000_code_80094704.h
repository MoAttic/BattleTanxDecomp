#ifndef SHARED_BT_SPAN_1000_CODE_80094704_H
#define SHARED_BT_SPAN_1000_CODE_80094704_H
#include <ultra64.h>
extern int returnZero80096760();


extern void audioPlayerCallForwardA8EF8(int a, int b);


/* One controller sample: the button mask (D-pad and C buttons mirrored on use), the stick and the error of the read. */
typedef struct PadSample {
    u16 buttons;
    u8 stickX;
    u8 stickY;
    u8 error;
} PadSample;

/* The samples of the four controllers, copied as one. */
typedef struct PadSamples {
    PadSample players[4];
} PadSamples;
/* The resolved sample at D_802D8140: the stick, the held mask and what only one of the two samples holds. */
typedef struct ButtonState {
    u8 stickX;
    u8 stickY;
    s32 buttons;
    u32 pressed, released;
} ButtonState;
ButtonState *controllerReadRaw(s32 player);
extern ButtonState *controllerReadMirrored(s32 arg0);











#endif
