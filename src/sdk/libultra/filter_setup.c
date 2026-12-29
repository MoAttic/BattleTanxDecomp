/*
 * The setup of the filters of the synthesizer: each gets its functions, its buffers from the heap and its first settings. The
 * presets of the effect stand here too. The file is compiled as a whole (-O3).
 */
#include <ultra64.h>
#include "sdk/libultra.h"

#include "sdk/audio_calls.h"
#include "sdk/audio_setup.h"
#include "sdk/audio_utility.h"
#include "sdk/aux_bus.h"
#include "sdk/decoder.h"
#include "sdk/delay_line.h"
#include "sdk/resampler.h"

#define FILTER_UNITY 16384
#define WAVE_RANGE 2.0
#define HUNDREDTH_CENTS 173123.404906676
#define MS *40

/* What the setup of a filter names it. */
enum {
    FILTER_DECODER = 0,
    FILTER_RESAMPLER = 1,
    FILTER_SAVE = 3,
    FILTER_ENVELOPE = 4,
    FILTER_EFFECT = 5,
    FILTER_AUX_BUS = 6,
    FILTER_MAIN_BUS = 7
};

/*
 * The presets of the effect: the count of taps and the length of the line, then for each tap where it reads and writes, its
 * feedback, feed forward and gain, the rate and the depth of its chorus, and the cutoff of its filter.
 */
static s32 smallRoomPreset[26] = {
    3, 100 MS,
    0, 54 MS, 9830, -9830, 0, 0, 0, 0,
    19 MS, 38 MS, 3276, -3276, 0x3FFF, 0, 0, 0,
    0, 60 MS, 5000, 0, 0, 0, 0, 0x5000,
};

static s32 bigRoomPreset[34] = {
    4, 100 MS,
    0, 66 MS, 9830, -9830, 0, 0, 0, 0,
    22 MS, 54 MS, 3276, -3276, 0x3FFF, 0, 0, 0,
    66 MS, 91 MS, 3276, -3276, 0x3FFF, 0, 0, 0,
    0, 94 MS, 8000, 0, 0, 0, 0, 0x5000,
};

static s32 echoPreset[10] = {
    1, 200 MS,
    0, 179 MS, 12000, 0, 0x7FFF, 0, 0, 0,
};

static s32 chorusPreset[10] = {
    1, 20 MS,
    0, 5 MS, 0x4000, 0, 0x7FFF, 7600, 700, 0,
};

static s32 flangePreset[10] = {
    1, 20 MS,
    0, 5 MS, 0, 0x5FFF, 0x7FFF, 380, 500, 0,
};

static s32 noEffectPreset[10] = {
    0, 0,
    0, 0, 0, 0, 0, 0, 0, 0,
};

/**
 * Set up the effect: its delay line and the taps that its preset asks for.
 *
 * @param line the delay line to fill
 * @param config names the preset and the output rate
 * @param heap where the line and the taps go
 */
void filterDelayLineInit(DelayLine *line, AlSynConfig *config, AlHeap *heap) {
    u16 i, j, k;
    s32 *preset = 0;
    AudioFilter *filter = (AudioFilter *)line;
    DelayTap *tap;

    callbackRecordSetup(filter, 0, filterSetInput, FILTER_EFFECT);
    filter->pull = delayLinePull;
    line->setParameter = delayLineSetParameter;

    switch (config->fxType) {
    case AL_FX_SMALLROOM:
        preset = smallRoomPreset;
        break;
    case AL_FX_BIGROOM:
        preset = bigRoomPreset;
        break;
    case AL_FX_ECHO:
        preset = echoPreset;
        break;
    case AL_FX_CHORUS:
        preset = chorusPreset;
        break;
    case AL_FX_FLANGE:
        preset = flangePreset;
        break;
    case AL_FX_CUSTOM:
        preset = config->params;
        break;
    default:
        preset = noEffectPreset;
        break;
    }

    j = 0;
    line->count = preset[j++];
    line->length = preset[j++];
    line->taps = audioHeapAllocate(0, 0, heap, line->count, sizeof(DelayTap));
    line->start = audioHeapAllocate(0, 0, heap, line->length, sizeof(s16));
    line->cursor = line->start;
    for (k = 0; k < line->length; k++) {
        line->start[k] = 0;
    }

    for (i = 0; i < line->count; i++) {
        tap = &line->taps[i];
        tap->input = preset[j++];
        tap->output = preset[j++];
        tap->feedback = (s16)preset[j++];
        tap->feedForward = (s16)preset[j++];
        tap->gain = (s16)preset[j++];

        if (preset[j]) {
            tap->rate = ((((f32)preset[j++]) / 1000) * WAVE_RANGE) / config->outputRate;
            tap->depth = (((f32)preset[j++]) / HUNDREDTH_CENTS) * (tap->output - tap->input);
            tap->phase = 1.0;
            tap->offset = 0;
            tap->resampler = audioHeapAllocate(0, 0, heap, 1, sizeof(Resampler));
            tap->resampler->history = audioHeapAllocate(0, 0, heap, 1, sizeof(RESAMPLE_STATE));
            tap->resampler->phase = 0.0;
            tap->resampler->first = 1;
        } else {
            tap->resampler = 0;
            j++;
            j++;
        }

        if (preset[j]) {
            tap->filter = audioHeapAllocate(0, 0, heap, 1, sizeof(DelayFilter));
            tap->filter->state = audioHeapAllocate(0, 0, heap, 1, sizeof(POLEF_STATE));
            tap->filter->cutoff = preset[j++];
            audioSetFilterTaps(tap->filter);
        } else {
            tap->filter = 0;
            j++;
        }
    }
}

/** Make the coefficients of a low pass filter from its cutoff. */
void audioSetFilterTaps(DelayFilter *filter) {
    s32 scaled = filter->cutoff * FILTER_UNITY;
    s16 pole = scaled >> 15;
    s32 i;
    f64 ratio, power;

    filter->gain = FILTER_UNITY - pole;
    filter->flags = 1;
    for (i = 0; i < 8; i++) {
        filter->vector.coefficients[i] = 0;
    }
    filter->vector.coefficients[i++] = pole;
    ratio = pole / 16384.0;
    power = ratio;
    for (; i < 16; i++) {
        power *= ratio;
        filter->vector.coefficients[i] = (s32)(power * 16384.0);
    }
}

/** Set up the filter that gives a voice its volume and pan. */
void callbackSetupSource4(EnvelopeFilter *voice, AlHeap *heap) {
    callbackRecordSetup(&voice->filter, envelopePull, envelopeSetParameter, FILTER_ENVELOPE);
    voice->state = (s32)audioHeapAllocate(0, 0, heap, 1, sizeof(ENVMIX_STATE));
    voice->first = 1;
    voice->motion = 0;
    voice->volume = 1;
    voice->leftTarget = 1;
    voice->rightTarget = 1;
    voice->leftGain = 1;
    voice->rightGain = 1;
    voice->dryAmount = 0;
    voice->wetAmount = 0;
    voice->leftRate = 1;
    voice->leftRateLow = 0;
    voice->delta = 0;
    voice->segmentEnd = 0;
    voice->pan = 0;
    voice->updateHead = 0;
    voice->updateTail = 0;
    voice->sources = 0;
}

/** Set up the filter that loads the wave of a voice. */
void callbackSetupSource0(Decoder *decoder, ALDMANew dma, AlHeap *heap) {
    callbackRecordSetup((AudioFilter *)decoder, adpcmDecoderPull, adpcmDecoderSetParameter, FILTER_DECODER);
    decoder->state = audioHeapAllocate(0, 0, heap, 1, sizeof(ADPCM_STATE));
    decoder->history = audioHeapAllocate(0, 0, heap, 1, sizeof(ADPCM_STATE));
    decoder->dma = dma(&decoder->dmaState);
    decoder->partial = 0;
    decoder->first = 1;
    decoder->cursor = 0;
}

/** Set up the filter that changes the pitch of a voice. */
void callbackSetupResampler(Resampler *resampler, AlHeap *heap) {
    callbackRecordSetup((AudioFilter *)resampler, resamplerPull, resamplerSetParameter, FILTER_RESAMPLER);
    resampler->history = audioHeapAllocate(0, 0, heap, 1, sizeof(RESAMPLE_STATE));
    resampler->phase = 0.0f;
    resampler->first = 1;
    resampler->stopped = 0;
    resampler->ratio = 1.0f;
    resampler->unity = 0;
    resampler->updateHead = 0;
    resampler->updateTail = 0;
}

/** Set up the bus that the effect listens to. */
void callbackSetupAuxPull(AudioBufferList *bus, void **sources, s32 capacity) {
    callbackRecordSetup(&bus->filter, audioAuxPull, audioAuxAddSource, FILTER_AUX_BUS);
    bus->count = 0;
    bus->capacity = capacity;
    bus->buffers = sources;
}

/** Set up the bus that mixes everything. */
void callbackSetupMixSources(AudioBufferList *bus, void **sources, s32 capacity) {
    callbackRecordSetup(&bus->filter, audioMixSources, audioBufferListAppend, FILTER_MAIN_BUS);
    bus->count = 0;
    bus->capacity = capacity;
    bus->buffers = sources;
}

/** Set up the filter that saves the mixed samples. */
void audioCallbackRecordInit(SaveFilter *save) {
    callbackRecordSetup((AudioFilter *)save, audioSaveStereo, filterSetParameter, FILTER_SAVE);
    save->dramOut = 0;
    save->first = 1;
}
