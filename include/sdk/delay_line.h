#ifndef SDK_DELAY_LINE_H
#define SDK_DELAY_LINE_H

#include "sdk/filter_coefficients.h"

#include "sdk/resampler.h"

/* The settings of one tap of the delay line, eight for each tap. */
enum {
    DELAY_INPUT,
    DELAY_OUTPUT,
    DELAY_FEEDBACK,
    DELAY_FEED_FORWARD,
    DELAY_GAIN,
    DELAY_RATE,
    DELAY_DEPTH,
    DELAY_CUTOFF
};

/* One tap: how far back it reads and writes, how it mixes, and the wave that bends its pitch. */
typedef struct DelayTap {
    u32 input, output;
    s16 feedForward, feedback, gain;
    f32 rate, phase;
    s32 offset;
    f32 depth;
    DelayFilter *filter;
    Resampler *resampler;
} DelayTap;

typedef struct DelayLine {
    AudioSource *input;
    Acmd *(*pull)(void *, s16 *, s32, s32, Acmd *);
    s32 (*setFilterParameter)();
    s16 inputOffset, outputOffset;
    s32 type;
    s16 *start, *cursor;
    u32 length;
    DelayTap *taps;
    u8 count;
    s32 (*setParameter)(void *, s32, void *);
} DelayLine;

s32 delayLineSetParameter(void *filter, s32 parameter, void *value);
Acmd *delayLinePull(void *filter, s16 *output, s32 count, s32 time, Acmd *commands);

#endif
