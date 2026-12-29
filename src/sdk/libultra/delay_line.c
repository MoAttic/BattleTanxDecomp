#include "ultra64.h"
#include "game/sys_80076000.h"
#include "game/mapped_calls.h"
#include "game/mapped_data.h"
#include "include_asm.h"

#include "sdk/delay_line.h"

#ifdef NON_MATCHING
void *delayLineSaveRing(void *arg0, u32 arg1, s32 arg2, s32 arg3, void *arg4) {
    s32 sp24;
    u32 sp28;
    s32 sp2C;
    void *sp30;
    void *sp3C;
    void *sp44;
    u32 sp4C;
    s32 temp_a2;
    s32 temp_t3;
    s32 temp_t6;
    u32 temp_a3;
    u32 temp_t1;
    u32 temp_v0;
    u32 var_a1;
    void *temp_s0;
    void *temp_s0_2;
    void *temp_s0_3;
    void *temp_s0_4;
    void *temp_s0_5;
    void *var_s0;

    var_a1 = arg1;
    temp_v0 = (*(u32 *)((u8 *)(arg0) + 0x14));
    temp_t6 = (*(s32 *)((u8 *)(arg0) + 0x1C)) * 2;
    temp_t1 = temp_v0 + temp_t6;
    if (var_a1 < temp_v0) {
        var_a1 += temp_t6;
    }
    temp_a2 = arg3 * 2;
    temp_a3 = temp_a2 + var_a1;
    temp_s0 = arg4 + 8;
    if (temp_t1 < temp_a3) {
        (*(s32 *)((u8 *)(arg4) + 0)) = 0x08000000;
        temp_t3 = ((s32) (temp_t1 - var_a1) >> 1) * 2;
        temp_s0_2 = arg4 + 8;
        (*(s32 *)((u8 *)(arg4) + 4)) = (s32) ((arg2 << 0x10) | (temp_t3 & 0xFFFF));
        (*(s32 *)((u8 *)(arg4) + 8)) = 0x06000000;
        sp44 = temp_s0_2;
        sp24 = temp_t3;
        sp4C = temp_t1;
        sp28 = temp_a3;
        sp2C = temp_a2;
        temp_s0_3 = temp_s0_2 + 8;
        (*(u32 *)((u8 *)(temp_s0_2) + 4)) = osVirtualToPhysical((void *) var_a1);
        (*(s32 *)((u8 *)(temp_s0_2) + 8)) = 0x08000000;
        temp_s0_4 = temp_s0_3 + 8;
        (*(s32 *)((u8 *)(temp_s0_3) + 4)) = (s32) (((temp_t3 + arg2) << 0x10) | ((((s32) (temp_a3 - temp_t1) >> 1) * 2) & 0xFFFF));
        (*(s32 *)((u8 *)(temp_s0_3) + 8)) = 0x06000000;
        sp3C = temp_s0_4;
        temp_s0_5 = temp_s0_4 + 8;
        (*(u32 *)((u8 *)(temp_s0_4) + 4)) = osVirtualToPhysical((void *) (*(u32 *)((u8 *)(arg0) + 0x14)));
        (*(s32 *)((u8 *)(temp_s0_5) + 4)) = (s32) (temp_a2 & 0xFFFF);
        (*(s32 *)((u8 *)(temp_s0_4) + 8)) = 0x08000000;
        var_s0 = temp_s0_5 + 8;
    } else {
        (*(s32 *)((u8 *)(arg4) + 0)) = 0x08000000;
        (*(s32 *)((u8 *)(arg4) + 4)) = (s32) ((arg2 << 0x10) | (temp_a2 & 0xFFFF));
        (*(s32 *)((u8 *)(arg4) + 8)) = 0x06000000;
        sp30 = temp_s0;
        var_s0 = temp_s0 + 8;
        (*(u32 *)((u8 *)(temp_s0) + 4)) = osVirtualToPhysical((void *) var_a1);
    }
    return var_s0;
}

void *delayLineLoadRing(void *arg0, u32 arg1, s32 arg2, s32 arg3, void *arg4) {
    s32 sp24;
    u32 sp28;
    s32 sp2C;
    void *sp34;
    void *sp3C;
    void *sp44;
    u32 sp4C;
    s32 temp_a2;
    s32 temp_t6;
    s32 temp_t6_2;
    u32 temp_a3;
    u32 temp_a3_2;
    u32 temp_t1;
    u32 temp_v0;
    u32 var_a1;
    u32 var_a3;
    void *temp_s0;
    void *temp_s0_2;
    void *temp_s0_3;
    void *temp_s0_4;
    void *var_s0;

    var_a1 = arg1;
    temp_v0 = (*(u32 *)((u8 *)(arg0) + 0x14));
    temp_t6 = (*(s32 *)((u8 *)(arg0) + 0x1C)) * 2;
    temp_t1 = temp_v0 + temp_t6;
    if (var_a1 < temp_v0) {
        var_a1 += temp_t6;
    }
    temp_a2 = arg3 * 2;
    temp_a3 = temp_a2 + var_a1;
    temp_s0 = arg4 + 8;
    if (temp_t1 < temp_a3) {
        temp_t6_2 = ((s32) (temp_t1 - var_a1) >> 1) * 2;
        (*(s32 *)((u8 *)(arg4) + 0)) = (s32) ((arg2 & 0xFFFF) | 0x08000000);
        temp_s0_2 = arg4 + 8;
        (*(u32 *)((u8 *)(arg4) + 4)) = (u32) (temp_t6_2 & 0xFFFF);
        (*(s32 *)((u8 *)(arg4) + 8)) = 0x04000000;
        sp44 = temp_s0_2;
        sp24 = temp_t6_2;
        sp4C = temp_t1;
        sp28 = temp_a3;
        sp2C = temp_a2;
        temp_s0_3 = temp_s0_2 + 8;
        (*(u32 *)((u8 *)(temp_s0_2) + 4)) = osVirtualToPhysical((void *) var_a1);
        (*(s32 *)((u8 *)(temp_s0_2) + 8)) = (s32) (((sp24 + arg2) & 0xFFFF) | 0x08000000);
        temp_s0_4 = temp_s0_3 + 8;
        (*(s32 *)((u8 *)(temp_s0_3) + 4)) = (s32) ((((s32) (temp_a3 - temp_t1) >> 1) * 2) & 0xFFFF);
        (*(s32 *)((u8 *)(temp_s0_3) + 8)) = 0x04000000;
        sp3C = temp_s0_4;
        var_s0 = temp_s0_4 + 8;
        (*(u32 *)((u8 *)(temp_s0_4) + 4)) = osVirtualToPhysical((void *) (*(u32 *)((u8 *)(arg0) + 0x14)));
        var_a3 = temp_a2 & 0xFFFF;
    } else {
        temp_a3_2 = temp_a2 & 0xFFFF;
        (*(u32 *)((u8 *)(arg4) + 4)) = temp_a3_2;
        (*(s32 *)((u8 *)(arg4) + 0)) = (s32) ((arg2 & 0xFFFF) | 0x08000000);
        (*(s32 *)((u8 *)(arg4) + 8)) = 0x04000000;
        sp28 = temp_a3_2;
        sp34 = temp_s0;
        var_s0 = temp_s0 + 8;
        var_a3 = temp_a3_2;
        (*(u32 *)((u8 *)(temp_s0) + 4)) = osVirtualToPhysical((void *) var_a1);
    }
    (*(s32 *)((u8 *)(var_s0) + 0)) = 0x08000000;
    (*(u32 *)((u8 *)(var_s0) + 4)) = var_a3;
    return var_s0 + 8;
}

#include "sdk/delay_line.h"

void *delayLineReadTap(void *delay, DelayTap *tap, s32 destination, s32 count, void *commands) {
    u32 base = ((u32 *)delay)[6];
    f32 ratio, samples;
    s32 length, consumed, skip;
    u32 address;
    u32 *cmd;

    if (!tap->resampler) {
        return delayLineLoadRing(delay, base - tap->output * 2, destination, count, commands);
    }
    length = tap->output - tap->input;
    ratio = 1.0 - (s32)(audioLfoStep(tap, count) / length * 32768.0f) / 32768.0f;
    samples = tap->resampler->fraction + ratio * count;
    consumed = (s32)samples;
    tap->resampler->fraction = samples - consumed;
    address = base - (tap->output - tap->offset) * 2;
    skip = (address & 7) >> 1;
    cmd = delayLineLoadRing(delay, address - skip * 2, 0x280, consumed + skip, commands);
    *cmd++ = 0x08000000 | (0x280 + skip * 2);
    *cmd++ = ((u32)destination << 16) | ((count * 2) & 0xFFFF);
    *cmd++ = 0x05000000 | ((u32)(tap->resampler->flags & 255) << 16) |
        ((s32)(ratio * 32768.0f) & 0xFFFF);
    *cmd++ = osVirtualToPhysical(tap->resampler->state);
    tap->resampler->flags = 0;
    tap->offset += consumed - count;
    return cmd;
}

#include "sdk/audio_filters.h"

s32 delayLineSetParameter(DelayLine *line, s32 parameter, s32 *value) {
    s32 index = parameter - 2;
    DelayTap *tap = &line->taps[index / 8];
    f32 frequency;

    switch (index & 7) {
    case 0: tap->input = *value & ~7; break;
    case 1: tap->output = *value & ~7; break;
    case 2: tap->feedback = *value; break;
    case 3: tap->feedForward = *value; break;
    case 4: tap->gain = *value; break;
    case 5:
        frequency = (f32)*value / 1000.0f;
        tap->rate = (2.0 * frequency) / ((AlSynth *)audioSynthDriver)->outputRate;
        break;
    case 6:
        tap->depth = (u32)(tap->output - tap->input) * ((f32)*value / D_auto_80075E90);
        break;
    case 7:
        if (tap->filter) {
            tap->filter->cutoff = *value;
            audioSetFilterTaps(tap->filter);
        }
        break;
    }
    return 0;
}
#else
INCLUDE_ASM("span_1000", delayLineSaveRing);
INCLUDE_ASM("span_1000", delayLineLoadRing);
INCLUDE_ASM("span_1000", delayLineReadTap);
INCLUDE_ASM("span_1000", delayLineSetParameter);
#endif
