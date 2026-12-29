#include "ultra64.h"
#include "game/sys_80076000.h"
#include "game/mapped_calls.h"
#include "game/mapped_data.h"
#include "include_asm.h"
#include "span_1000/code_8007963c.h"


s16 musicGetDivision(void) {
    return sequenceGetDivision(D_80150350);
}

void audioInitDriver(s32 input) {
    AlSynConfig config;
    f32 samples;
    f64 rounded;
    s32 whole;

    audioHeapInit(&D_80150340, &D_auto_80152FA8, 0x61A80);
    config.maxVVoices = 0x30;
    config.maxPVoices = 0x30;
    config.maxUpdates = 0xC4;
    config.dmaproc = audioDriverStateInit;
    config.fxType = input;
    config.outputRate = osAiSetFrequency(22050);
    config.heap = (AlHeap *)&D_80150340;
    audioSynthDriverAttach((s32)D_801502F0, (s32)&config);
    samples = (2.0f * (f32) config.outputRate) / D_800710E0;
    whole = (s32) samples;
    rounded = (f64) whole;
    D_801B4A40 = whole;
    if (whole < 0) {
        rounded += D_800710E8;
    }
    if ((f32) rounded < samples) {
        D_801B4A40 = whole + 1;
    }
    if (D_801B4A40 & 0xF) {
        D_801B4A40 = (D_801B4A40 & ~0xF) + 0x10;
    }
    D_80152EE8 = D_801B4A40 - 0x10;
    D_auto_80152EF8 = D_801B4A40 + 0x60;
}
