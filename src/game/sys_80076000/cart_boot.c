#include "include_asm.h"
#include "game/cart_boot.h"


#include "game/cart_boot.h"
#include <ultra64.h>





#include "span_1000/code_80077930.h"
#include "game/sys_80076000.h"


/* Wait for PI DMA completion before returning the buffer to the caller. */
void cartDmaRead(s32 arg0, s32 arg1, s32 arg2) {
    OSIoMesg request;
    s32 temp;

    if (arg2 != 0) {
        bzero(&request, sizeof(request));
        bzero(&temp, 4);
        osInvalDCache(arg1, arg2);
        osPiStartDma(&request, 0, 0, arg0, arg1, arg2, &D_8014C0B0);
        osRecvMesg(&D_8014C0B0, 0, 1);
    }
}

void bootStartIdleThread(s32 arg0) {
    osInitialize();
    osCreateThread(&D_8014B9F0, 1, bootIdleThread, arg0, &D_801499F0, 0xF);
    osStartThread(&D_8014B9F0);
}

#include "game/cart_boot.h"
#include "span_1000/code_80077930.h"


 /* extern */
 /* extern */
            /* extern */
                   /* extern */


/* Start the PI manager and main thread, then yield to runnable threads. */
void bootIdleThread(s32 arg0) {
    osCreatePiManager(0x96, &D_8014C070, &D_8014BD50, 0xC8);
    osCreateThread(&D_8014BBA0, 2, &bootCreateQueueAndRunMain, arg0, &D_8014B9F0, 0xA);
    osStartThread(&D_8014BBA0);
    osSetThreadPri(0, 0);
loop_1:
    goto loop_1;
}

#include "game/mapped_calls.h"

void bootCreateQueueAndRunMain(void *arg) {
    osCreateMesgQueue(&D_8014C0B0, D_auto_8014C090, 8);
    gameFrameRunSteps(2);
}

INCLUDE_DATA("span_1000", D_80077B08);
