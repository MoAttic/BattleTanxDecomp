#include "include_asm.h"

#include "shared/bt_span_1000_code_8011e3f0.h"
#include <ultra64.h>








#include "shared/bt_span_1000_code_8011f7f0.h"
#include "span_1000/code_8007963c.h"
#include "sdk/libultra.h"


 /* extern */




void callbackSetupSource0(LoadFilter *arg0, s32 (*arg1)(void *), s32 arg2) {
    callbackRecordSetup(arg0, adpcmDecoderPull, adpcmDecoderSetParameter, 0);
    arg0->state = audioHeapAllocate(0, 0, arg2, 1, 0x20);
    arg0->loopState = audioHeapAllocate(0, 0, arg2, 1, 0x20);
    arg0->dma = arg1(&arg0->dmaState);
    arg0->lastSample = 0;
    arg0->first = 1;
    arg0->memoryIn = 0;
}

