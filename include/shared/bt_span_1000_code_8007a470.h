#ifndef SHARED_BT_SPAN_1000_CODE_8007A470_H
#define SHARED_BT_SPAN_1000_CODE_8007A470_H
#include <ultra64.h>
#include "sdk/libultra.h"





extern s32 D_801B4AB4;


extern s32 value80134E5CGet(void);


extern int D_80134E5C;


extern s32 gameModeGet(void);


extern void noopStub8007C298(void);


extern s32 playerGetCount(void);


extern int gameStateValue204Get(void);


extern s32 gameGetTick();


extern int returnEleven(void);


extern int D_801B4AB8;










typedef struct AudioDmaBuffer {
    ListNode link;
    u32 startAddr, lastFrame;
    u8 *ptr;
} AudioDmaBuffer;
typedef struct AudioDmaLists { AudioDmaBuffer *firstUsed, *firstFree; } AudioDmaLists;
typedef struct AudioTask {
    u32 type, flags;
    u64 *ucodeBoot;
    u32 ucodeBootSize;
    u64 *ucode;
    u32 ucodeSize;
    u64 *ucodeData;
    u32 ucodeDataSize;
    u64 *dramStack;
    u32 dramStackSize;
    u64 *outputBuff;
    u64 *outputBuffSize;
    u64 *dataPtr;
    u32 dataSize;
    u64 *yieldDataPtr;
    u32 yieldDataSize;
} AudioTask;
struct AudioFrameInfo;
typedef struct AudioDoneMessage { s16 type; struct AudioFrameInfo *frame; } AudioDoneMessage;
typedef struct AudioFrameInfo {
    s16 *outputBuffer;
    s16 frameSamples;
    AudioTask task;
    AudioDoneMessage message;
} AudioFrameInfo;

#endif

