#include "sdk/audio_calls.h"
#include "ultra64.h"
#include "game/sys_80076000.h"
#include "game/mapped_calls.h"
#include "game/mapped_data.h"
#include "span_1000/code_800e9538.h"
#include "sdk/libultra.h"
#include "span_1000/code_8007963c.h"


void callbackSetupSource4(void *arg0, s32 arg1) {
    EnvelopeFilter *arg0Record = arg0;
    callbackRecordSetup((AudioFilter *)arg0, &audioVoiceUpdateEnvelope, &callbackSourceCommand, 4);
    arg0Record->state = audioHeapAllocate(0, 0, arg1, 1, 0x50);
    arg0Record->first = 1;
    arg0Record->motion = 0;
    arg0Record->volume = 1;
    arg0Record->leftTarget = 1;
    arg0Record->rightTarget = 1;
    arg0Record->leftGain = 1;
    arg0Record->rightGain = 1;
    arg0Record->dryAmount = 0;
    arg0Record->wetAmount = 0;
    arg0Record->leftRate = 1;
    arg0Record->leftRateLow = 0;
    arg0Record->delta = 0;
    arg0Record->segmentEnd = 0;
    arg0Record->pan = 0;
    arg0Record->updateHead = 0;
    arg0Record->updateTail = 0;
    arg0Record->sources = 0;
}
