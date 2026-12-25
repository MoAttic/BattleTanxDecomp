#include "include_asm.h"

INCLUDE_DATA("span_1000", D_8011F80C);

#ifdef NON_MATCHING
#include "sdk/decoder.h"

void audioCopyBytes(void *, void *, s32);
Acmd *adpcmDecoderPull(AudioSource *, s32, s32, s32, Acmd *);
Acmd *adpcmDecodeBlockRun(AudioSource *, s32, s32, s32, Acmd *);

void adpcmDecoderSetParameter(Decoder *decoder, s32 parameter, ALWaveTable *wave) {
    ALADPCMBook *book;
    ALADPCMloop *loop;

    if (parameter == 5) {
        decoder->wave = wave;
        decoder->position = 0;
        decoder->cursor = wave->base;
        if (wave->type == 0) {
            decoder->source.pull = adpcmDecoderPull;
            wave->len = wave->len / 9 * 9;
            book = wave->waveInfo.adpcmWave.book;
            decoder->bookSize = book->order * 16 * book->npredictors;
        } else if (wave->type == 1) {
            decoder->source.pull = adpcmDecodeBlockRun;
        } else {
            return;
        }
        loop = wave->waveInfo.adpcmWave.loop;
        if (loop) {
            decoder->start = loop->start;
            decoder->end = loop->end;
            decoder->count = loop->count;
            if (wave->type == 0) {
                audioCopyBytes((u8 *)loop->state, decoder->history, 32);
            }
        } else {
            decoder->start = decoder->end = decoder->count = 0;
        }
    } else if (parameter == 4) {
        decoder->partial = decoder->position = 0;
        decoder->first = 1;
        wave = decoder->wave;
        if (wave) {
            decoder->cursor = wave->base;
            if (wave->type <= 1 && wave->waveInfo.adpcmWave.loop) {
                decoder->count = wave->waveInfo.adpcmWave.loop->count;
            }
        }
    }
}

#include "ultra64.h"

/**
 * Decode a run of ADPCM blocks into audio commands.
 *
 * @behavior Read the wave data of the run through the dma callback of the decoder in aligned chunks, then append the
 * ADPCM decode commands for the blocks to the command list and return its new end.
 */
Acmd *adpcmDecodeBlockRun(AudioSource *source, s32 offset, s32 arg2, s32 arg3, Acmd *commands) {
    void *arg0 = source;
    s16 *arg1 = (s16 *)offset;
    void *arg4 = commands;
    s32 sp2C;
    s32 sp48;
    void *sp4C;
    s16 var_t0;
    s32 temp_a0;
    s32 temp_a1;
    s32 temp_a1_2;
    s32 temp_a3;
    s32 temp_s1;
    s32 temp_t0;
    s32 temp_v0;
    s32 temp_v0_2;
    s32 temp_v0_3;
    s32 temp_v0_4;
    s32 temp_v0_6;
    s32 temp_v0_8;
    s32 temp_v1_2;
    s32 temp_v1_3;
    s32 var_a2;
    s32 var_a2_2;
    s32 var_a2_3;
    s32 var_a3;
    s32 var_s1;
    s32 var_s2;
    s32 var_s2_2;
    s32 var_s3;
    s32 var_v1;
    u32 temp_v0_5;
    u32 temp_v1;
    void *temp_t1;
    void *temp_t1_2;
    void *temp_t1_3;
    void *temp_v0_7;
    void *var_t1;

    var_a3 = arg3;
    var_s3 = arg2;
    var_t1 = arg4;
    if (arg2 == 0) {
        return arg4;
    }
    temp_v0 = (*(s32 *)((u8 *)(arg0) + 0x38));
    temp_v1 = (*(u32 *)((u8 *)(arg0) + 0x20));
    if ((temp_v1 < (u32) (temp_v0 + var_s3)) && (var_s2 = temp_v1 - temp_v0, ((*(s32 *)((u8 *)(arg0) + 0x24)) != 0))) {
        var_s1 = var_s2 * 2;
        if (var_s2 > 0) {
            temp_v0_2 = ((Decoder *)arg0)->dma((*(s32 *)((u8 *)(arg0) + 0x44)), var_s1, (*(s32 *)((u8 *)(arg0) + 0x34)));
            var_a2 = temp_v0_2 & 7;
            var_a3 = var_s1 + var_a2;
            temp_t1 = arg4 + 8;
            (*(s32 *)((u8 *)(arg4) + 4)) = (s32) (((var_a3 - (var_a3 & 7)) + 8) & 0xFFFF);
            (*(s32 *)((u8 *)(arg4) + 0)) = (s32) ((*arg1 & 0xFFFF) | 0x08000000);
            (*(s32 *)((u8 *)(temp_t1) + 4)) = (s32) (temp_v0_2 - var_a2);
            (*(s32 *)((u8 *)(arg4) + 8)) = 0x04000000;
            var_t1 = temp_t1 + 8;
        } else {
            var_a2 = 0;
        }
        *arg1 += var_a2;
        temp_v0_3 = (*(s32 *)((u8 *)(arg0) + 0x1C));
        (*(s32 *)((u8 *)(arg0) + 0x38)) = temp_v0_3;
        (*(s32 *)((u8 *)(arg0) + 0x44)) = (s32) ((*(s32 *)((u8 *)((*(void **)((u8 *)(arg0) + 0x28))) + 0)) + (temp_v0_3 * 2));
        var_t0 = *arg1;
        if (var_s2 < var_s3) {
            do {
                temp_v0_4 = (*(s32 *)((u8 *)(arg0) + 0x24));
                temp_t0 = var_t0 + var_s1;
                var_s3 -= var_s2;
                if ((temp_v0_4 != -1) && (temp_v0_4 != 0)) {
                    (*(s32 *)((u8 *)(arg0) + 0x24)) = (s32) (temp_v0_4 - 1);
                }
                temp_v0_5 = (*(u32 *)((u8 *)(arg0) + 0x20)) - (*(s32 *)((u8 *)(arg0) + 0x1C));
                var_s2 = (s32) temp_v0_5;
                if ((u32) var_s3 < temp_v0_5) {
                    var_s2 = var_s3;
                }
                sp4C = var_t1;
                sp2C = temp_t0;
                var_s1 = var_s2 * 2;
                temp_v0_6 = ((Decoder *)arg0)->dma((*(s32 *)((u8 *)(arg0) + 0x44)), var_s1, (*(s32 *)((u8 *)(arg0) + 0x34)), var_a3);
                var_t0 = (s16) temp_t0;
                temp_a1 = temp_v0_6 & 7;
                temp_v1_2 = var_t0 & 7;
                var_a3 = var_s1 + temp_a1;
                if (temp_v1_2 != 0) {
                    var_a2_2 = 8 - temp_v1_2;
                } else {
                    var_a2_2 = 0;
                }
                temp_t1_2 = var_t1 + 8;
                (*(s32 *)((u8 *)(var_t1) + 4)) = (s32) (((var_a3 - (var_a3 & 7)) + 8) & 0xFFFF);
                (*(s32 *)((u8 *)(var_t1) + 0)) = (s32) (((var_t0 + var_a2_2) & 0xFFFF) | 0x08000000);
                (*(s32 *)((u8 *)(var_t1) + 8)) = 0x04000000;
                (*(s32 *)((u8 *)(temp_t1_2) + 4)) = (s32) (temp_v0_6 - temp_a1);
                var_t1 = temp_t1_2 + 8;
                if ((temp_a1 != 0) || (var_a2_2 != 0)) {
                    (*(s32 *)((u8 *)(temp_t1_2) + 8)) = (s32) (((var_t0 + temp_a1 + var_a2_2) & 0xFFFFFF) | 0x0A000000);
                    (*(s32 *)((u8 *)(var_t1) + 4)) = (s32) ((var_t0 << 0x10) | (var_s1 & 0xFFFF));
                    var_t1 += 8;
                }
            } while (var_s2 < var_s3);
        }
        (*(s32 *)((u8 *)(arg0) + 0x38)) = (s32) ((*(s32 *)((u8 *)(arg0) + 0x38)) + var_s3);
        (*(s32 *)((u8 *)(arg0) + 0x44)) = (s32) ((*(s32 *)((u8 *)(arg0) + 0x44)) + (var_s3 * 2));
    } else {
        temp_v0_7 = (*(void **)((u8 *)(arg0) + 0x28));
        temp_a0 = (*(s32 *)((u8 *)(arg0) + 0x44));
        temp_s1 = var_s3 * 2;
        temp_v1_3 = temp_a0 + temp_s1;
        var_s2_2 = (temp_v1_3 - (*(s32 *)((u8 *)(temp_v0_7) + 0))) - (*(s32 *)((u8 *)(temp_v0_7) + 4));
        if (var_s2_2 < 0) {
            var_s2_2 = 0;
        }
        if (temp_s1 < var_s2_2) {
            var_s2_2 = temp_s1;
        }
        if (var_s2_2 < temp_s1) {
            var_a2_3 = 0;
            if (var_s3 > 0) {
                temp_a1_2 = temp_s1 - var_s2_2;
                sp48 = temp_a1_2;
                temp_v0_8 = ((Decoder *)arg0)->dma(temp_a0, temp_a1_2, (*(s32 *)((u8 *)(arg0) + 0x34)));
                var_a2_3 = temp_v0_8 & 7;
                temp_a3 = sp48 + var_a2_3;
                temp_t1_3 = arg4 + 8;
                (*(s32 *)((u8 *)(arg4) + 4)) = (s32) (((temp_a3 - (temp_a3 & 7)) + 8) & 0xFFFF);
                (*(s32 *)((u8 *)(arg4) + 0)) = (s32) ((*arg1 & 0xFFFF) | 0x08000000);
                (*(s32 *)((u8 *)(temp_t1_3) + 4)) = (s32) (temp_v0_8 - var_a2_3);
                (*(s32 *)((u8 *)(arg4) + 8)) = 0x04000000;
                var_t1 = temp_t1_3 + 8;
            }
            *arg1 += var_a2_3;
            (*(s32 *)((u8 *)(arg0) + 0x38)) = (s32) ((*(s32 *)((u8 *)(arg0) + 0x38)) + var_s3);
            (*(s32 *)((u8 *)(arg0) + 0x44)) = (s32) ((*(s32 *)((u8 *)(arg0) + 0x44)) + temp_s1);
        } else {
            (*(s32 *)((u8 *)(arg0) + 0x44)) = temp_v1_3;
        }
        var_v1 = temp_s1 - var_s2_2;
        if (var_s2_2 != 0) {
            if (var_v1 < 0) {
                var_v1 = 0;
            }
            (*(s32 *)((u8 *)(var_t1) + 0)) = (s32) (((*arg1 + var_v1) & 0xFFFFFF) | 0x02000000);
            (*(s32 *)((u8 *)(var_t1) + 4)) = var_s2_2;
            var_t1 += 8;
        }
    }
    return var_t1;
}
#else
INCLUDE_ASM("span_1000", adpcmDecoderSetParameter);
INCLUDE_ASM("span_1000", adpcmDecodeBlockRun);
#endif
