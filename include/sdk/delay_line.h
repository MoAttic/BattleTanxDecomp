#ifndef SDK_DELAY_LINE_H
#define SDK_DELAY_LINE_H

#include "sdk/filter_coefficients.h"

f32 audioLfoStep(void *tap, s32 count);

typedef struct DelayResampler {
    AudioFilter filter;
    void *state;
    f32 ratio;
    s32 unity;
    f32 fraction;
    s32 flags;
} DelayResampler;

typedef struct DelayTap {
    s32 input, output;
    s16 feedForward, feedback, gain;
    f32 rate, phase;
    s32 offset;
    f32 depth;
    DelayFilter *filter;
    DelayResampler *resampler;
} DelayTap;

typedef struct DelayLine {
    AudioSource *input;
    void *(*pull)(struct DelayLine *, s32, s32, s32, Acmd *);
    s32 (*setFilterParameter)();
    s16 inputOffset, outputOffset;
    s32 type;
    u32 start, cursor;
    s32 length;
    DelayTap *taps;
    u8 count;
    s32 (*setParameter)(struct DelayLine *, s32, s32 *);
} DelayLine;

void *audioLowPassBuildCommands(void *filter, s32 destination, s32 count, void *commands);
void *delayLineSaveRing(void *line, u32 address, s32 source, s32 count, void *commands);
void *delayLineLoadRing(void *line, u32 address, s32 destination, s32 count, void *commands);
void *delayLineReadTap(void *line, DelayTap *tap, s32 destination, s32 count, void *commands);
s32 delayLineSetParameter(DelayLine *line, s32 parameter, s32 *value);
void *delayLinePull(DelayLine *line, s32 buffer, s32 count, s32 offset, Acmd *commands);

#endif
