/*
 * The effect filter: a delay line with taps that feed back, are filtered and are bent in pitch, for echo, chorus and reverb.
 * The file is compiled as a whole (-O3).
 */
#include <ultra64.h>
#include "sdk/delay_line.h"

#include "sdk/libultra.h"

#define TEMP_IN 0
#define TEMP_OUT 0x140
#define TEMP_RESAMPLE 0x280
#define UNITY_PITCH 32768.0f
#define WAVE_RANGE 2.0
#define HUNDREDTH_CENTS 173123.404906676
#define SWAP_BUFFERS(a, b) { s16 swap = b; b = a; a = swap; }

f32 audioLfoStep(DelayTap *tap, s32 count);
Acmd *audioLowPassBuildCommands(DelayFilter *filter, s32 buffer, s32 count, Acmd *commands);
Acmd *delayLineSaveRing(DelayLine *line, s16 *place, s32 buffer, s32 count, Acmd *commands);
Acmd *delayLineLoadRing(DelayLine *line, s16 *place, s32 buffer, s32 count, Acmd *commands);
Acmd *delayLineReadTap(DelayLine *line, DelayTap *tap, s32 buffer, s32 count, Acmd *commands);

/**
 * Render the effect for a block of samples.
 *
 * @param filter the delay line
 * @param output passed on to the source
 * @param count the samples to render
 * @param time the time of the block
 * @param commands the command list
 * @return the end of the command list
 */
Acmd *delayLinePull(void *filter, s16 *output, s32 count, s32 time, Acmd *commands) {
    Acmd *cursor = commands;
    DelayLine *line = (DelayLine *)filter;
    AudioSource *source = (AudioSource *)line->input;
    s16 i, first, second, in, out;
    s16 *inPlace, *outPlace, gain, *lastOut = 0;
    DelayTap *tap;
    DelayTap *other; /* the original frame holds one word more than the code reads */

    cursor = (*source->pull)(source, output, count, time, commands);

    in = AUX_LEFT;
    out = AUX_RIGHT;
    first = TEMP_IN;
    second = TEMP_OUT;

    aSetBuffer(cursor++, 0, 0, 0, count << 1);
    aMix(cursor++, 0, 0xDA83, AUX_LEFT, in);
    aMix(cursor++, 0, 0x5A82, AUX_RIGHT, in);
    cursor = delayLineSaveRing(line, line->cursor, in, count, cursor);
    aClearBuffer(cursor++, out, count << 1);

    for (i = 0; i < line->count; i++) {
        tap = &line->taps[i];
        inPlace = &line->cursor[-tap->input];
        outPlace = &line->cursor[-tap->output];

        if (inPlace == lastOut) {
            SWAP_BUFFERS(first, second);
        } else {
            cursor = delayLineLoadRing(line, inPlace, first, count, cursor);
        }
        cursor = delayLineReadTap(line, tap, second, count, cursor);

        if (tap->feedForward) {
            aMix(cursor++, 0, (u16)tap->feedForward, first, second);
            if (!tap->resampler && !tap->filter) {
                cursor = delayLineSaveRing(line, outPlace, second, count, cursor);
            }
        }

        if (tap->feedback) {
            aMix(cursor++, 0, (u16)tap->feedback, second, first);
            cursor = delayLineSaveRing(line, inPlace, first, count, cursor);
        }

        if (tap->filter) {
            cursor = audioLowPassBuildCommands(tap->filter, second, count, cursor);
        }

        if (!tap->resampler) {
            cursor = delayLineSaveRing(line, outPlace, second, count, cursor);
        }

        if (tap->gain) {
            aMix(cursor++, 0, (u16)tap->gain, second, out);
        }

        lastOut = &line->cursor[tap->output];
    }

    line->cursor += count;
    if (line->cursor > &line->start[line->length]) {
        line->cursor -= line->length;
    }

    aDMEMMove(cursor++, out, AUX_LEFT, count << 1);
    return cursor;
}

/** Give the effect its source. */
s32 filterSetInput(FilterState *filter, s32 parameter, void *value) {
    if (parameter == AL_FILTER_SET_SOURCE) {
        filter->input = value;
    }
    return 0;
}

/**
 * Change a setting of one tap.
 *
 * @param filter the delay line
 * @param parameter the tap and the setting: eight settings for each tap, from 2 on
 * @param value the new value
 * @return 0
 */
s32 delayLineSetParameter(void *filter, s32 parameter, void *value) {
    DelayLine *line = (DelayLine *)filter;
    s32 setting = (parameter - 2) % 8;
    s32 index = (parameter - 2) / 8;
    s32 number = *(s32 *)value;

    switch (setting) {
    case DELAY_INPUT:
        line->taps[index].input = (u32)number & 0xFFFFFFF8;
        break;
    case DELAY_OUTPUT:
        line->taps[index].output = (u32)number & 0xFFFFFFF8;
        break;
    case DELAY_FEED_FORWARD:
        line->taps[index].feedForward = (s16)number;
        break;
    case DELAY_FEEDBACK:
        line->taps[index].feedback = (s16)number;
        break;
    case DELAY_GAIN:
        line->taps[index].gain = (s16)number;
        break;
    case DELAY_RATE:
        line->taps[index].rate = ((((f32)number) / 1000) * WAVE_RANGE) / ((AlSynth *)audioSynthDriver)->outputRate;
        break;
    case DELAY_DEPTH:
        line->taps[index].depth = (((f32)number) / HUNDREDTH_CENTS) * (line->taps[index].output - line->taps[index].input);
        break;
    case DELAY_CUTOFF:
        if (line->taps[index].filter) {
            line->taps[index].filter->cutoff = (s16)number;
            audioSetFilterTaps(line->taps[index].filter);
        }
        break;
    }
    return 0;
}

/** Load what a tap plays, resampled when its pitch is bent. */
Acmd *delayLineReadTap(DelayLine *line, DelayTap *tap, s32 buffer, s32 count, Acmd *commands) {
    Acmd *cursor = commands;
    s32 ratio, samples, resample = TEMP_RESAMPLE;
    s16 *place;
    f32 exact, bend, delta;
    s32 align = 0, length;

    if (tap->resampler) {
        length = tap->output - tap->input;
        delta = audioLfoStep(tap, count);
        delta /= length;
        delta = (s32)(delta * UNITY_PITCH);
        delta = delta / UNITY_PITCH;
        bend = 1.0 - delta;

        exact = tap->resampler->phase + (bend * (f32)count);
        samples = (s32)exact;
        tap->resampler->phase = exact - (f32)samples;

        place = &line->cursor[-(tap->output - tap->offset)];
        align = ((s32)place & 7) >> 1;
        cursor = delayLineLoadRing(line, place - align, resample, samples + align, cursor);

        ratio = (s32)(bend * UNITY_PITCH);
        aSetBuffer(cursor++, 0, resample + (align << 1), buffer, count << 1);
        aResample(cursor++, tap->resampler->first, ratio, osVirtualToPhysical(tap->resampler->history));

        tap->resampler->first = 0;
        tap->offset += samples - count;
    } else {
        place = &line->cursor[-tap->output];
        cursor = delayLineLoadRing(line, place, buffer, count, cursor);
    }
    return cursor;
}

/** Load samples of the delay line, which goes round. */
Acmd *delayLineLoadRing(DelayLine *line, s16 *place, s32 buffer, s32 count, Acmd *commands) {
    Acmd *cursor = commands;
    s32 after, before;
    s16 *next, *end;

    end = &line->start[line->length];
    if (place < line->start) {
        place += line->length;
    }
    next = place + count;

    if (next > end) {
        after = next - end;
        before = end - place;
        aSetBuffer(cursor++, 0, buffer, 0, before << 1);
        aLoadBuffer(cursor++, osVirtualToPhysical(place));
        aSetBuffer(cursor++, 0, buffer + (before << 1), 0, after << 1);
        aLoadBuffer(cursor++, osVirtualToPhysical(line->start));
    } else {
        aSetBuffer(cursor++, 0, buffer, 0, count << 1);
        aLoadBuffer(cursor++, osVirtualToPhysical(place));
    }
    aSetBuffer(cursor++, 0, 0, 0, count << 1);
    return cursor;
}

/** Save samples to the delay line, which goes round. */
Acmd *delayLineSaveRing(DelayLine *line, s16 *place, s32 buffer, s32 count, Acmd *commands) {
    Acmd *cursor = commands;
    s32 after, before;
    s16 *next, *end;

    end = &line->start[line->length];
    if (place < line->start) {
        place += line->length;
    }
    next = place + count;

    if (next > end) {
        after = next - end;
        before = end - place;
        aSetBuffer(cursor++, 0, 0, buffer, before << 1);
        aSaveBuffer(cursor++, osVirtualToPhysical(place));
        aSetBuffer(cursor++, 0, 0, buffer + (before << 1), after << 1);
        aSaveBuffer(cursor++, osVirtualToPhysical(line->start));
        aSetBuffer(cursor++, 0, 0, 0, count << 1);
    } else {
        aSetBuffer(cursor++, 0, 0, buffer, count << 1);
        aSaveBuffer(cursor++, osVirtualToPhysical(place));
    }
    return cursor;
}

/** Run a buffer through the low pass filter of a tap. */
Acmd *audioLowPassBuildCommands(DelayFilter *filter, s32 buffer, s32 count, Acmd *commands) {
    Acmd *cursor = commands;

    aSetBuffer(cursor++, 0, buffer, buffer, count << 1);
    aLoadADPCM(cursor++, 32, osVirtualToPhysical(filter->vector.coefficients));
    aPoleFilter(cursor++, filter->flags, filter->gain, osVirtualToPhysical(filter->state));
    filter->flags = 0;
    return cursor;
}

/** Move the triangle wave of a tap on, and give how many samples its output is bent. */
f32 audioLfoStep(DelayTap *tap, s32 count) {
    f32 wave;

    tap->phase += tap->rate * count;
    tap->phase = (tap->phase > WAVE_RANGE) ? tap->phase - (WAVE_RANGE * 2) : tap->phase;
    wave = tap->phase;
    wave = (wave < 0) ? -wave : wave;
    wave -= WAVE_RANGE / 2;
    return tap->depth * wave;
}
