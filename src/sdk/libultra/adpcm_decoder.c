/*
 * The filter that loads a wave: it has the samples of a sound copied from the cartridge, decodes them when they are ADPCM and
 * follows the loop of the wave. The file is compiled as a whole (-O3).
 */
#include <ultra64.h>
#include "sdk/decoder.h"

#include "sdk/audio_utility.h"

#define FRAME_BYTES 9
#define FRAME_SAMPLES 16
#define FRAME_SHIFT 4
#define LOOP_FOREVER -1

static Acmd *adpcmDecodeBlock(Acmd *commands, Decoder *decoder, s32 samples, s32 bytes, s16 output, s16 input, u32 flags);

/**
 * Give the next samples of an ADPCM wave.
 *
 * @param filter the decoder
 * @param output the place of the samples in the buffer, moved on to the first of them
 * @param count the samples to give
 * @param time not read
 * @param commands the command list
 * @return the end of the command list
 */
Acmd *adpcmDecoderPull(void *filter, s16 *output, s32 count, s32 time, Acmd *commands) {
    Acmd *cursor = commands;
    s16 input;
    s32 fresh;
    s32 frames;
    s32 bytes;
    s32 past;
    s32 silence;
    s32 missing;
    s32 samples;
    s32 merge;
    s32 kept;
    s32 end;
    s32 decoded = 0;
    s32 looped = 0;
    Decoder *decoder = (Decoder *)filter;

    if (count == 0) {
        return cursor;
    }

    input = 0;
    aLoadADPCM(cursor++, decoder->bookSize, K0_TO_PHYS(decoder->wave->waveInfo.adpcmWave.book->book));

    looped = (count + decoder->position > decoder->end) && (decoder->count != 0);
    if (looped) {
        samples = decoder->end - decoder->position;
    } else {
        samples = count;
    }

    if (decoder->partial) {
        kept = FRAME_SAMPLES - decoder->partial;
    } else {
        kept = 0;
    }
    fresh = samples - kept;
    if (fresh < 0) {
        fresh = 0;
    }
    frames = (fresh + FRAME_SAMPLES - 1) >> FRAME_SHIFT;
    bytes = frames * FRAME_BYTES;

    if (looped) {
        cursor = adpcmDecodeBlock(cursor, decoder, fresh, bytes, *output, input, decoder->first);
        if (decoder->partial) {
            *output += decoder->partial << 1;
        } else {
            *output += FRAME_SAMPLES << 1;
        }

        decoder->partial = decoder->start & 0xF;
        decoder->cursor = (s32)decoder->wave->base + FRAME_BYTES * ((s32)(decoder->start >> FRAME_SHIFT) + 1);
        decoder->position = decoder->start;
        end = *output;
        while (count > samples) {
            count -= samples;
            merge = (end + ((frames + 1) << (FRAME_SHIFT + 1))) & ~0x1F;
            end += samples << 1;
            if (decoder->count != LOOP_FOREVER && decoder->count != 0) {
                decoder->count--;
            }
            samples = MIN(count, decoder->end - decoder->start);
            fresh = samples - FRAME_SAMPLES + decoder->partial;
            if (fresh < 0) {
                fresh = 0;
            }
            frames = (fresh + FRAME_SAMPLES - 1) >> FRAME_SHIFT;
            bytes = frames * FRAME_BYTES;
            cursor = adpcmDecodeBlock(cursor, decoder, fresh, bytes, merge, input, decoder->first | A_LOOP);
            aDMEMMove(cursor++, merge + (decoder->partial << 1), end, samples << 1);
        }

        decoder->partial = (count + decoder->partial) & 0xF;
        decoder->position += count;
        decoder->cursor += bytes;
        return cursor;
    }

    samples = frames << FRAME_SHIFT;
    past = decoder->cursor + bytes - ((s32)decoder->wave->base + decoder->wave->len);
    if (past < 0) {
        past = 0;
    }
    missing = (past / FRAME_BYTES) << FRAME_SHIFT;
    if (missing > samples + kept) {
        missing = samples + kept;
    }

    bytes -= past;
    if (missing - (missing & 0xF) < count) {
        decoded = 1;
        cursor = adpcmDecodeBlock(cursor, decoder, samples - missing, bytes, *output, input, decoder->first);
        if (decoder->partial) {
            *output += decoder->partial << 1;
        } else {
            *output += FRAME_SAMPLES << 1;
        }
        decoder->partial = (count + decoder->partial) & 0xF;
        decoder->position += count;
        decoder->cursor += frames * FRAME_BYTES;
    } else {
        decoder->partial = 0;
        decoder->cursor += frames * FRAME_BYTES;
    }

    if (missing) {
        decoder->partial = 0;
        if (decoded) {
            silence = (kept + samples - missing) << 1;
        } else {
            silence = 0;
        }
        aClearBuffer(cursor++, silence + *output, missing << 1);
    }
    return cursor;
}

/**
 * Give the next samples of a wave that is not compressed.
 *
 * @param filter the decoder
 * @param output the place of the samples in the buffer, moved on to the first of them
 * @param count the samples to give
 * @param time not read
 * @param commands the command list
 * @return the end of the command list
 */
Acmd *rawWavePull(void *filter, s16 *output, s32 count, s32 time, Acmd *commands) {
    Acmd *cursor = commands;
    s32 bytes;
    s32 source;
    s32 sourceOffset;
    s32 placeOffset;
    s32 past;
    s32 silence;
    s32 samples;
    s32 place;
    Decoder *decoder = (Decoder *)filter;

    if (count == 0) {
        return cursor;
    }

    if (count + decoder->position > decoder->end && decoder->count != 0) {
        samples = decoder->end - decoder->position;
        bytes = samples << 1;
        if (samples > 0) {
            source = decoder->dma(decoder->cursor, bytes, decoder->dmaState);
            sourceOffset = source & 7;
            bytes += sourceOffset;
            aSetBuffer(cursor++, 0, *output, 0, bytes + 8 - (bytes & 7));
            aLoadBuffer(cursor++, source - sourceOffset);
        } else {
            sourceOffset = 0;
        }
        *output += sourceOffset;

        decoder->cursor = (s32)decoder->wave->base + (decoder->start << 1);
        decoder->position = decoder->start;
        place = *output;
        while (count > samples) {
            place += samples << 1;
            count -= samples;
            if (decoder->count != LOOP_FOREVER && decoder->count != 0) {
                decoder->count--;
            }
            samples = MIN(count, decoder->end - decoder->start);
            bytes = samples << 1;
            source = decoder->dma(decoder->cursor, bytes, decoder->dmaState);
            sourceOffset = source & 7;
            bytes += sourceOffset;
            if (place & 7) {
                placeOffset = 8 - (place & 7);
            } else {
                placeOffset = 0;
            }
            aSetBuffer(cursor++, 0, place + placeOffset, 0, bytes + 8 - (bytes & 7));
            aLoadBuffer(cursor++, source - sourceOffset);
            if (sourceOffset || placeOffset) {
                aDMEMMove(cursor++, place + sourceOffset + placeOffset, place, samples << 1);
            }
        }

        decoder->position += count;
        decoder->cursor += count << 1;
        return cursor;
    }

    bytes = count << 1;
    past = decoder->cursor + bytes - ((s32)decoder->wave->base + decoder->wave->len);
    if (past < 0) {
        past = 0;
    }
    if (past > bytes) {
        past = bytes;
    }

    if (past < bytes) {
        if (count > 0) {
            bytes -= past;
            source = decoder->dma(decoder->cursor, bytes, decoder->dmaState);
            sourceOffset = source & 7;
            bytes += sourceOffset;
            aSetBuffer(cursor++, 0, *output, 0, bytes + 8 - (bytes & 7));
            aLoadBuffer(cursor++, source - sourceOffset);
        } else {
            sourceOffset = 0;
        }
        *output += sourceOffset;
        decoder->position += count;
        decoder->cursor += count << 1;
    } else {
        decoder->cursor += count << 1;
    }

    if (past) {
        silence = (count << 1) - past;
        if (silence < 0) {
            silence = 0;
        }
        aClearBuffer(cursor++, silence + *output, past);
    }
    return cursor;
}

/**
 * Give the decoder a wave, or set it back to the start of its wave.
 *
 * @param filter the decoder
 * @param parameter what to do
 * @param value the wave
 */
s32 adpcmDecoderSetParameter(void *filter, s32 parameter, void *value) {
    Decoder *decoder = (Decoder *)filter;
    AudioFilter *head = (AudioFilter *)filter;

    switch (parameter) {
    case AL_FILTER_SET_WAVETABLE:
        decoder->wave = (ALWaveTable *)value;
        decoder->cursor = (s32)decoder->wave->base;
        decoder->position = 0;
        switch (decoder->wave->type) {
        case AL_ADPCM_WAVE:
            head->pull = adpcmDecoderPull;
            decoder->wave->len = FRAME_BYTES * ((s32)(decoder->wave->len / FRAME_BYTES));
            decoder->bookSize = 2 * decoder->wave->waveInfo.adpcmWave.book->order *
                                decoder->wave->waveInfo.adpcmWave.book->npredictors * ADPCMVSIZE;
            if (decoder->wave->waveInfo.adpcmWave.loop) {
                decoder->start = decoder->wave->waveInfo.adpcmWave.loop->start;
                decoder->end = decoder->wave->waveInfo.adpcmWave.loop->end;
                decoder->count = decoder->wave->waveInfo.adpcmWave.loop->count;
                audioCopyBytes(decoder->wave->waveInfo.adpcmWave.loop->state, decoder->history, sizeof(ADPCM_STATE));
            } else {
                decoder->start = decoder->end = decoder->count = 0;
            }
            break;
        case AL_RAW16_WAVE:
            head->pull = rawWavePull;
            if (decoder->wave->waveInfo.rawWave.loop) {
                decoder->start = decoder->wave->waveInfo.rawWave.loop->start;
                decoder->end = decoder->wave->waveInfo.rawWave.loop->end;
                decoder->count = decoder->wave->waveInfo.rawWave.loop->count;
            } else {
                decoder->start = decoder->end = decoder->count = 0;
            }
            break;
        default:
            break;
        }
        break;
    case AL_FILTER_RESET:
        decoder->partial = 0;
        decoder->first = 1;
        decoder->position = 0;
        if (decoder->wave) {
            decoder->cursor = (s32)decoder->wave->base;
            if (decoder->wave->type == AL_ADPCM_WAVE) {
                if (decoder->wave->waveInfo.adpcmWave.loop) {
                    decoder->count = decoder->wave->waveInfo.adpcmWave.loop->count;
                }
            } else if (decoder->wave->type == AL_RAW16_WAVE) {
                if (decoder->wave->waveInfo.rawWave.loop) {
                    decoder->count = decoder->wave->waveInfo.rawWave.loop->count;
                }
            }
        }
        break;
    default:
        break;
    }
}

/** Load the bytes of some ADPCM frames and decode them. */
static Acmd *adpcmDecodeBlock(Acmd *commands, Decoder *decoder, s32 samples, s32 bytes, s16 output, s16 input, u32 flags) {
    s32 sourceOffset;
    s32 source;

    if (bytes > 0) {
        source = decoder->dma(decoder->cursor, bytes, decoder->dmaState);
        sourceOffset = source & 7;
        bytes += sourceOffset;
        aSetBuffer(commands++, 0, input, 0, bytes + 8 - (bytes & 7));
        aLoadBuffer(commands++, source - sourceOffset);
    } else {
        sourceOffset = 0;
    }

    if (flags & A_LOOP) {
        aSetLoop(commands++, K0_TO_PHYS(decoder->history));
    }

    aSetBuffer(commands++, 0, input + sourceOffset, output, samples << 1);
    aADPCMdec(commands++, flags, K0_TO_PHYS(decoder->state));
    decoder->first = 0;
    return commands;
}
