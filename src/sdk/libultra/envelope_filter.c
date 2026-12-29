#include <ultra64.h>
#include "sdk/audio_data.h"
#include "sdk/audio_filters.h"
#include "sdk/voice_lists.h"
#include "sdk/voice_start.h"

/* A quarter of a wave: the gain of one side for each place of the pan. */
static s16 equalPower[128] = {
    32767, 32764, 32757, 32744, 32727, 32704, 32677, 32644, 32607, 32564, 32517, 32464,
    32407, 32344, 32277, 32205, 32127, 32045, 31958, 31866, 31770, 31668, 31561, 31450,
    31334, 31213, 31087, 30957, 30822, 30682, 30537, 30388, 30234, 30075, 29912, 29744,
    29572, 29395, 29214, 29028, 28838, 28643, 28444, 28241, 28033, 27821, 27605, 27385,
    27160, 26931, 26698, 26461, 26220, 25975, 25726, 25473, 25216, 24956, 24691, 24423,
    24151, 23875, 23596, 23313, 23026, 22736, 22442, 22145, 21845, 21541, 21234, 20924,
    20610, 20294, 19974, 19651, 19325, 18997, 18665, 18331, 17993, 17653, 17310, 16965,
    16617, 16266, 15913, 15558, 15200, 14840, 14477, 14113, 13746, 13377, 13006, 12633,
    12258, 11881, 11503, 11122, 10740, 10357, 9971, 9584, 9196, 8806, 8415, 8023,
    7630, 7235, 6839, 6442, 6044, 5646, 5246, 4845, 4444, 4042, 3640, 3237,
    2833, 2429, 2025, 1620, 1216, 810, 405, 0,
};

static Acmd *envelopeRender(void *filter, s16 *input, s16 *output, s32 count, s32 time, Acmd *commands);
static f32 envelopeAdvanceGain(f32 gain, s32 samples, s16 whole, u16 fraction);
static s16 envelopeRampRate(f64 gain, f64 target, s32 count, u16 *fraction);
f64 scaleByPowerOfTwo(f64 value, s32 shift);
f64 floatSplitMantissa(f64 arg0, s32 *arg2);

/**
 * Render a voice for a block of samples, and take the orders that fall into the block at their time.
 * @param filter the filter
 * @param output not read
 * @param count the samples to render
 * @param time the time of the block
 * @param commands the command list
 * @return the end of the command list
 */
Acmd *envelopePull(void *filter, s16 *output, s32 count, s32 time, Acmd *commands) {
    Acmd *cursor = commands;
    EnvelopeFilter *voice = (EnvelopeFilter *)filter;
    s16 input;
    s32 last;
    s32 now = time;
    s32 samples;
    s16 place = 0;
    AudioUpdate *done;
    AlSynth *driver;

    input = 0;
    while (voice->updateHead != 0) {
        last = now;
        now = voice->updateHead->time;
        samples = now - last;
        if (samples > count) {
            break;
        }
        switch (voice->updateHead->type) {
        case AL_FILTER_START_VOICE_ALT: {
            VoiceStart *start = (VoiceStart *)voice->updateHead;
            AudioFilter *self = (AudioFilter *)voice;
            s32 volume;

            if (start->parameter) {
                (*voice->filter.setParameter)(&voice->filter, AL_FILTER_SET_UNITY_PITCH, 0);
            }
            (*voice->filter.setParameter)(&voice->filter, AL_FILTER_SET_WAVETABLE, start->wave);
            (*voice->filter.setParameter)(&voice->filter, AL_FILTER_START, 0);
            voice->first = 1;
            voice->delta = 0;
            voice->segmentEnd = start->duration;
            volume = ((s32)start->volume * (s32)start->volume) >> 15;
            voice->volume = (s16)volume;
            voice->pan = start->pan;
            voice->dryAmount = equalPower[start->mix];
            voice->wetAmount = equalPower[128 - start->mix - 1];
            if (start->duration) {
                voice->leftGain = 1;
                voice->rightGain = 1;
            } else {
                voice->leftGain = (voice->volume * equalPower[voice->pan]) >> 15;
                voice->rightGain = (voice->volume * equalPower[128 - voice->pan - 1]) >> 15;
            }
            if (self->input) {
                union {
                    f32 real;
                    s32 word;
                } data;

                data.real = start->pitch;
                (*((AudioFilter *)self->input)->setParameter)(self->input, AL_FILTER_SET_PITCH, (void *)data.word);
            }
            break;
        }
        case AL_FILTER_SET_FXAMT:
        case AL_FILTER_SET_PAN:
        case AL_FILTER_SET_VOLUME:
            cursor = envelopeRender(voice, &input, &place, samples, time, cursor);
            if (voice->delta >= voice->segmentEnd) {
                voice->leftTarget = (voice->volume * equalPower[voice->pan]) >> 15;
                voice->rightTarget = (voice->volume * equalPower[128 - voice->pan - 1]) >> 15;
                voice->delta = voice->segmentEnd;
                voice->leftGain = voice->leftTarget;
                voice->rightGain = voice->rightTarget;
            } else {
                voice->leftGain = (s16)envelopeAdvanceGain((f32)voice->leftGain, voice->delta, voice->leftRate, voice->leftRateLow);
                voice->rightGain = (s16)envelopeAdvanceGain((f32)voice->rightGain, voice->delta, voice->rightRate, voice->rightRateLow);
            }
            if (voice->leftGain == 0) {
                voice->leftGain = 1;
            }
            if (voice->rightGain == 0) {
                voice->rightGain = 1;
            }
            if (voice->updateHead->type == AL_FILTER_SET_PAN) {
                voice->pan = (s16)voice->updateHead->data.value;
            }
            if (voice->updateHead->type == AL_FILTER_SET_VOLUME) {
                s32 volume;

                voice->delta = 0;
                volume = voice->updateHead->data.value;
                volume = (volume * volume) >> 15;
                voice->volume = (s16)volume;
                voice->segmentEnd = voice->updateHead->duration;
            }
            if (voice->updateHead->type == AL_FILTER_SET_FXAMT) {
                voice->dryAmount = equalPower[voice->updateHead->data.value];
                voice->wetAmount = equalPower[128 - voice->updateHead->data.value - 1];
            }
            voice->first = 1;
            break;
        case AL_FILTER_START_VOICE: {
            AudioUpdate *start = voice->updateHead;

            if (start->parameter) {
                (*voice->filter.setParameter)(&voice->filter, AL_FILTER_SET_UNITY_PITCH, 0);
            }
            (*voice->filter.setParameter)(&voice->filter, AL_FILTER_SET_WAVETABLE, (void *)start->data.value);
            (*voice->filter.setParameter)(&voice->filter, AL_FILTER_START, 0);
            break;
        }
        case AL_FILTER_STOP_VOICE:
            cursor = envelopeRender(voice, &input, &place, samples, time, cursor);
            (*voice->filter.setParameter)(&voice->filter, AL_FILTER_RESET, 0);
            break;
        case AL_FILTER_FREE_VOICE: {
            AudioUpdate *order = voice->updateHead;

            driver = (AlSynth *)audioSynthDriver;
            *(s32 *)(order->data.value + 0xD8) = 0;
            audioVoiceMoveToLameList(driver, (struct ListNode *)order->data.value);
            break;
        }
        default:
            cursor = envelopeRender(voice, &input, &place, samples, time, cursor);
            (*voice->filter.setParameter)(&voice->filter, voice->updateHead->type, (void *)voice->updateHead->data.value);
            break;
        }
        place += (samples << 1);
        count -= samples;
        done = voice->updateHead;
        voice->updateHead = voice->updateHead->next;
        if (voice->updateHead == 0) {
            voice->updateTail = 0;
        }
        updatePoolFree(done);
    }
    cursor = envelopeRender(voice, &input, &place, count, time, cursor);
    if (voice->delta > voice->segmentEnd) {
        voice->delta = voice->segmentEnd;
    }
    return cursor;
}

/**
 * Render a part of a block: the source of the voice, then its volume ramps.
 * @param filter the filter
 * @param input where the buffer of the source goes
 * @param output the place in the output buffers
 * @param count the samples to render
 * @param time the time of the block
 * @param commands the command list
 * @return the end of the command list
 */
static Acmd *envelopeRender(void *filter, s16 *input, s16 *output, s32 count, s32 time, Acmd *commands) {
    Acmd *cursor = commands;
    EnvelopeFilter *voice = (EnvelopeFilter *)filter;
    AudioSource *source = (AudioSource *)voice->filter.input;

    if (voice->motion != 1 || !count) {
        return cursor;
    }
    cursor = (*source->pull)(source, input, count, time, commands);
    aSetBuffer(cursor++, A_MAIN, *input, MIX_LEFT + *output, count << 1);
    aSetBuffer(cursor++, A_AUX, MIX_RIGHT + *output, AUX_LEFT + *output, AUX_RIGHT + *output);
    if (voice->first) {
        voice->first = 0;
        voice->leftTarget = (voice->volume * equalPower[voice->pan]) >> 15;
        voice->leftRate = envelopeRampRate((f64)voice->leftGain, (f64)voice->leftTarget, voice->segmentEnd, &voice->leftRateLow);
        voice->rightTarget = (voice->volume * equalPower[128 - voice->pan - 1]) >> 15;
        voice->rightRate = envelopeRampRate((f64)voice->rightGain, (f64)voice->rightTarget, voice->segmentEnd, &voice->rightRateLow);
        aSetVolume(cursor++, A_LEFT | A_VOL, voice->leftGain, 0, 0);
        aSetVolume(cursor++, A_RIGHT | A_VOL, voice->rightGain, 0, 0);
        aSetVolume(cursor++, A_LEFT | A_RATE, voice->leftTarget, voice->leftRate, voice->leftRateLow);
        aSetVolume(cursor++, A_RIGHT | A_RATE, voice->rightTarget, voice->rightRate, voice->rightRateLow);
        aSetVolume(cursor++, A_AUX, voice->dryAmount, 0, voice->wetAmount);
        aEnvMixer(cursor++, A_INIT | A_AUX, osVirtualToPhysical((void *)voice->state));
    } else {
        aEnvMixer(cursor++, A_CONTINUE | A_AUX, osVirtualToPhysical((void *)voice->state));
    }
    *input += (count << 1);
    voice->delta += count;
    return cursor;
}

/**
 * Take an order for the filter: queue an update, start or reset, or pass the order on to its source.
 * @param self the filter
 * @param cmd the order
 * @param arg what comes with it
 * @return 0
 */
int envelopeSetParameter(EnvelopeFilter *self, int cmd, void *arg) {
    switch (cmd) {
    case AL_FILTER_ADD_UPDATE:
        if (self->updateTail != 0) {
            self->updateTail->next = (struct AudioUpdate *)arg;
        } else {
            self->updateHead = arg;
        }
        self->updateTail = arg;
        break;
    case AL_FILTER_RESET:
        self->first = 1;
        self->motion = 0;
        self->volume = 1;
        if (self->filter.input != 0) {
            ((AudioFilter *)self->filter.input)->setParameter(self->filter.input, AL_FILTER_RESET, arg);
        }
        break;
    case AL_FILTER_START:
        self->motion = 1;
        if (self->filter.input != 0) {
            ((AudioFilter *)self->filter.input)->setParameter(self->filter.input, AL_FILTER_START, arg);
        }
        break;
    case AL_FILTER_SET_SOURCE:
        self->filter.input = arg;
        break;
    default:
        if (self->filter.input != 0) {
            ((AudioFilter *)self->filter.input)->setParameter(self->filter.input, cmd, arg);
        }
        break;
    }
    return 0;
}

/**
 * Find how fast a gain has to change to reach its target.
 * @param gain the gain now
 * @param target the gain to reach
 * @param count the samples it may take
 * @param fraction where the part of the rate below one goes
 * @return the whole part of the rate
 */
static s16 envelopeRampRate(f64 gain, f64 target, s32 count, u16 *fraction) {
    s16 whole;
    f64 inverse = 1.0 / count, step, rate, power, mantissa;
    s32 steps, exponent, index;

    if (count == 0) {
        if (target >= gain) {
            *fraction = 0xFFFF;
            return 0x7FFF;
        } else {
            *fraction = 0;
            return 0;
        }
    }
    if (target < 1.0) {
        target = 1.0;
    }
    if (gain <= 0.0) {
        gain = 1;
    }
    {
        f64 logarithms[] = {-0.912537, -0.752072, -0.607683, -0.476438, -0.356144, -0.245112, -0.142019, -0.045804};
        f64 square;

        steps = (s32)scaleByPowerOfTwo(inverse, 30);
        mantissa = floatSplitMantissa(target / gain, &exponent);
        index = (s32)scaleByPowerOfTwo(mantissa, 4);
        step = (logarithms[index - 8] + exponent) * 0.69314718055994530942;
        step /= scaleByPowerOfTwo(1, 30);
        power = 1.0 + step;
        rate = 1.0;
        while (steps) {
            if (steps & 1) {
                rate = rate * power;
            }
            power *= power;
            steps >>= 1;
        }
        square = rate * rate;
        square = square * square;
        rate = square * square;
        whole = (s16)rate;
        *fraction = (s16)(0xFFFF * (rate - (f32)whole));
        return whole;
    }
}

/**
 * Move a gain on along its ramp.
 * @param gain the gain
 * @param samples how many samples passed
 * @param whole the whole part of the rate
 * @param fraction the rest of it
 * @return the new gain
 */
static f32 envelopeAdvanceGain(f32 gain, s32 samples, s16 whole, u16 fraction) {
    f32 total;
    f32 rate;
    s32 i;

    samples >>= 3;
    if (samples == 0) {
        return gain;
    }
    rate = ((f32)(whole << 16) + (f32)fraction) / 65536.0f;
    total = 1.0f;
    for (i = 0; i < 32; i++) {
        if (samples & 1) {
            total *= rate;
        }
        samples >>= 1;
        if (samples == 0) {
            break;
        }
        rate *= rate;
    }
    gain *= total;
    return gain;
}

/**
 * Split a number into a part from one half to one and a power of two.
 * @param arg0 the number
 * @param arg2 where the power goes
 * @return the part
 */
f64 floatSplitMantissa(f64 arg0, s32 *arg2) {
    f64 var_fv0;
    f64 var_fv1;

    *arg2 = 0;
    if (arg0 == 0.0) {
        return arg0;
    }
    if (arg0 > 0.0) {
        var_fv0 = arg0;
    } else {
        var_fv0 = -arg0;
    }
    if (var_fv0 >= 1.0) {
        do {
            var_fv0 *= 0.5;
            *arg2 += 1;
        } while (var_fv0 >= 1.0);
    }
    if (var_fv0 < 0.5) {
        do {
            var_fv0 *= 2.0;
            *arg2 -= 1;
        } while (var_fv0 < 0.5);
    }
    if (arg0 > 0.0) {
        var_fv1 = var_fv0;
    } else {
        var_fv1 = -var_fv0;
    }
    return var_fv1;
}

/**
 * Multiply a number by a power of two.
 * @param value the number
 * @param shift the power
 * @return the product
 */
f64 scaleByPowerOfTwo(f64 value, s32 shift) {
    s32 factor;

    if (shift) {
        factor = 1 << shift;
        value *= factor;
    }
    return value;
}
