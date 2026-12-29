#include "ultra64.h"
#include "game/sys_80076000.h"
#include "game/mapped_calls.h"
#include "game/mapped_data.h"
#include "span_1000/code_800e9538.h"
#include "span_1000/code_8007963c.h"

void callbackSetupResampler(AudioFilter *arg0, s32 arg1) {
    callbackRecordSetup(arg0, resamplerPull, resamplerSetParameter, 1);
    (*(s32 *)((u8 *)(arg0) + 0x14)) = audioHeapAllocate(0, 0, arg1, 1, 0x20);
    (*(s32 *)((u8 *)(arg0) + 0x24)) = 1;
    (*(s32 *)((u8 *)(arg0) + 0x30)) = 0;
    (*(s32 *)((u8 *)(arg0) + 0x1C)) = 0;
    (*(s32 *)((u8 *)(arg0) + 0x28)) = 0;
    (*(s32 *)((u8 *)(arg0) + 0x2C)) = 0;
    (*(f32 *)((u8 *)(arg0) + 0x20)) = 0.0f;
    (*(f32 *)((u8 *)(arg0) + 0x18)) = 1.0f;
}
