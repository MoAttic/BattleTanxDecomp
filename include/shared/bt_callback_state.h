#ifndef CALLBACK_STATE_H
#define CALLBACK_STATE_H
#include <ultra64.h>
/* callbackStateClear stores a word at offset 0x18. */
typedef struct CallbackState {
    u8 reserved[0x18];
    s32 state;
} CallbackState;
/* sequenceGetTicks loads a word at offset 0x0C. */
typedef struct CallbackValue {
    u8 reserved[0x0C];
    s32 value;
} CallbackValue;

/** @behavior Word at 0x10 and byte at 0x14 read by the adjacent callback getters. */
typedef struct CallbackWord { u8 reserved[0x10]; s32 value; u8 flag; } CallbackWord;

extern void callbackStateClear(struct CallbackState *arg0);

extern s32 sequenceGetTicks(s32 arg0);

#endif
