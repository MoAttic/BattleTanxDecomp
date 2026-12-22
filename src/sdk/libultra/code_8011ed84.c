#include "include_asm.h"

#ifdef NON_MATCHING
#include "sdk/mixer_data.h"
#include <ultra64.h>

/* The mixer supplies the target in f14, current level in f16 and output in s1. */
s16 audioVolumeRampRate(s32 samples, f64 target, f64 current, u16 *fraction) {
    s32 exponent;
    s32 count;
    s32 index;
    f64 scale = 1073741824.0;
    f64 gain = 1.0;
    f64 step;
    s32 integer;

    if (samples == 0) {
        if (current <= target) {
            *fraction = 0xFFFF;
            return 0x7FFF;
        }
        *fraction = 0;
        return 0;
    }
    if (target < 1.0) {
        target = 1.0;
    }
    if (current <= 0.0) {
        current = 1.0;
    }
    count = (s32)((1.0 / samples) * scale);
    index = (s32)(floatSplitMantissa(target / current, &exponent) * 16.0);
    step = 1.0 + (D_auto_801460B0[index - 8] + exponent) * D_80075DD0 / scale;
    while (count != 0) {
        if (count & 1) {
            gain *= step;
        }
        step *= step;
        count >>= 1;
    }
    gain *= gain;
    gain *= gain;
    gain *= gain;
    integer = (s32)gain;
    *fraction = (s32)((gain - (s16)integer) * D_auto_80075DD8);
    return integer;
}

#include "sdk/audio_data.h"

typedef struct {
    void *input;
    u8 filter[16];
    void *memory;
    s16 pan, volume;
    s16 left, right;
    s16 dry, wet;
    u16 leftFraction;
    s16 leftRate, leftTarget;
    u16 rightFraction;
    s16 rightRate, rightTarget;
    s32 elapsed, duration, dirty;
    u8 reserved[12];
    s32 active;
} MixerVoice;

/* The source a mixer voice pulls from: its own input and the pull callback at word 1. */
typedef struct MixerInput {
    void *input;
    u32 *(*pull)(void *, s16 *, s32, s32, s32);
} MixerInput;

/* A voice filter reaches its command handler at word 2. */
typedef struct VoiceCommandTable {
    u8 reserved00[8];
    s32 (*command)();
} VoiceCommandTable;

/* A queued voice event holds the driver voice node at 0xC. */
typedef struct VoiceEventNode {
    u8 reserved00[0xC];
    struct ListNode *voice;
} VoiceEventNode;

/**
 * Apply the volume ramp of a mixer voice to the command list.
 *
 * @behavior Pull the input commands of the voice, add the volume ramp load and mix commands for the offset and
 * samples, advance the left and right ramps by the elapsed time and return the new command cursor. The pull callback
 * takes the command cursor as its fifth argument.
 */
s32 audioVolumeRampApply(MixerVoice *voice, s16 *offset, s16 *input, s32 samples,
                  s32 time, s32 cursor) {
    u32 *(*pull)(void *, s16 *, s32, s32, s32);
    s16 *audioPan = (s16 *)&D_auto_80145FB0;
    u32 *cmd;
    s32 bytes = samples * 2;
    u32 start = *offset;

    if (voice->active != 1 || samples == 0) {
        return cursor;
    }
    pull = ((MixerInput *)voice->input)->pull;
    cmd = pull(voice->input, input, samples, time, cursor);
    *cmd++ = 0x08000000 | (u16)*input;
    *cmd++ = ((start + 0x440) << 16) | (u16)bytes;
    *cmd++ = 0x08080000 | (u16)(start + 0x580);
    *cmd++ = ((start + 0x6C0) << 16) | (u16)(start + 0x800);
    if (voice->dirty) {
        voice->dirty = 0;
        voice->leftTarget = (audioPan[voice->pan] * voice->volume) >> 15;
        voice->leftRate = audioVolumeRampRate(voice->duration, voice->leftTarget, voice->left,
                                       &voice->leftFraction);
        voice->rightTarget = (audioPan[127 - voice->pan] * voice->volume) >> 15;
        voice->rightRate = audioVolumeRampRate(voice->duration, voice->rightTarget, voice->right,
                                        &voice->rightFraction);
        *cmd++ = 0x09060000 | (u16)voice->left;
        *cmd++ = 0;
        *cmd++ = 0x09040000 | (u16)voice->right;
        *cmd++ = 0;
        *cmd++ = 0x09020000 | (u16)voice->leftTarget;
        *cmd++ = ((u32)voice->leftRate << 16) | voice->leftFraction;
        *cmd++ = 0x09000000 | (u16)voice->rightTarget;
        *cmd++ = ((u32)voice->rightRate << 16) | voice->rightFraction;
        *cmd++ = 0x09080000 | (u16)voice->dry;
        *cmd++ = (u16)voice->wet;
        *cmd++ = 0x03090000;
    } else {
        *cmd++ = 0x03080000;
    }
    *cmd++ = osVirtualToPhysical(voice->memory);
    *input += bytes;
    voice->elapsed += samples;
    return (s32)cmd;
}

#include <ultra64.h>

f32 audioAdvanceVolume(f32 volume, s32 samples, s16 integer, u16 fraction) {
    f32 factor;
    f32 gain = 1.0f;
    int i;

    samples >>= 3;
    if (!samples) {
        return volume;
    }
    factor = ((f32)integer * 65536.0f + fraction) / 65536.0f;
    for (i = 0; i < 32; i++) {
        if (samples & 1) {
            gain *= factor;
        }
        samples >>= 1;
        if (!samples) {
            break;
        }
        factor *= factor;
    }
    return volume * gain;
}

#include "sdk/voice_lists.h"
#include "sdk/audio_data.h"

/**
 * Run the pending envelope updates of a voice for a block of samples.
 *
 * @behavior Take each queued update that falls inside the block, apply it by type (start, volume, pan, stop and the
 * ramp updates), free the update record, then apply the volume ramp for the rest of the block and return the command
 * cursor.
 */
s32 audioVoiceUpdateEnvelope(void *arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4) {
    s32 spA4;
    void *spA0;
    s16 sp9E;
    s32 sp94;
    s16 sp8E;
    s32 sp74;
    s32 sp60;
    s16 temp_v1_2;
    s16 temp_v1_3;
    s16 temp_v1_4;
    s32 temp_a0_2;
    s32 temp_a0_4;
    s32 temp_a3;
    s32 temp_t7;
    s32 temp_t8;
    s32 temp_t9;
    s32 temp_t9_3;
    s32 temp_v0;
    u16 temp_t9_2;
    void *temp_a0;
    void *temp_a0_3;
    void *temp_t9_4;
    void *temp_v1;
    void *temp_v1_5;
    void *temp_v1_6;

    spA0 = arg0;
    sp94 = arg3;
    sp8E = 0;
    sp9E = 0;
    spA4 = arg4;
    if ((*(void **)((u8 *)(arg0) + 0x3C)) != NULL) {
loop_1:
        temp_v1 = (*(void **)((u8 *)(arg0) + 0x3C));
        temp_t9 = (*(s32 *)((u8 *)(temp_v1) + 4));
        temp_t7 = temp_t9 - sp94;
        sp60 = temp_t7;
        sp94 = temp_t9;
        if (arg2 >= temp_t7) {
            temp_t9_2 = (*(u16 *)((u8 *)(temp_v1) + 8));
            switch (temp_t9_2) {
            case 13:
                if ((*(s16 *)((u8 *)(temp_v1) + 0xA)) != 0) {
                    ((VoiceCommandTable *)arg0)->command(arg0, 8, 0);
                }
                ((VoiceCommandTable *)arg0)->command(arg0, 5, (*(s32 *)((u8 *)(temp_v1) + 0x18)));
                ((VoiceCommandTable *)arg0)->command(arg0, 9, 0);
                (*(s32 *)((u8 *)(arg0) + 0x38)) = 1;
                (*(s32 *)((u8 *)(arg0) + 0x30)) = 0;
                (*(s32 *)((u8 *)(arg0) + 0x34)) = (s32) (*(s32 *)((u8 *)(temp_v1) + 0x14));
                temp_v1_2 = (*(s16 *)((u8 *)(temp_v1) + 0x10));
                (*(s16 *)((u8 *)(arg0) + 0x1A)) = (s16) ((s32) (temp_v1_2 * temp_v1_2) >> 0xF);
                (*(s16 *)((u8 *)(arg0) + 0x18)) = (s16) (*(u8 *)((u8 *)(temp_v1) + 0x12));
                (*(s16 *)((u8 *)(arg0) + 0x20)) = (s16) *(&D_auto_80145FB0 + ((*(u8 *)((u8 *)(temp_v1) + 0x13)) * 2));
                (*(s16 *)((u8 *)(arg0) + 0x22)) = (s16) *(&D_auto_801460AE + -((*(u8 *)((u8 *)(temp_v1) + 0x13)) * 2));
                if ((*(s32 *)((u8 *)(temp_v1) + 0x14)) != 0) {
                    (*(s16 *)((u8 *)(arg0) + 0x1C)) = 1;
                    (*(s16 *)((u8 *)(arg0) + 0x1E)) = 1;
                } else {
                    temp_v1_3 = (*(s16 *)((u8 *)(arg0) + 0x1A));
                    temp_t9_3 = (*(s16 *)((u8 *)(arg0) + 0x18)) * 2;
                    (*(s16 *)((u8 *)(arg0) + 0x1C)) = (s16) ((s32) (*(&D_auto_80145FB0 + temp_t9_3) * temp_v1_3) >> 0xF);
                    (*(s16 *)((u8 *)(arg0) + 0x1E)) = (s16) ((s32) (*(&D_auto_801460AE + -temp_t9_3) * temp_v1_3) >> 0xF);
                }
                if ((*(void **)((u8 *)(arg0) + 0)) != NULL) {
                    sp74 = (*(s32 *)((u8 *)(temp_v1) + 0xC));
                    temp_a0 = (*(void **)((u8 *)(arg0) + 0));
                    ((VoiceCommandTable *)temp_a0)->command(temp_a0, 7, sp74);
                }
                break;
            case 11:
            case 12:
            case 16:
                spA4 = audioVolumeRampApply(arg0, &sp8E, &sp9E, sp60, arg3, spA4);
                temp_a0_2 = (*(s32 *)((u8 *)(arg0) + 0x34));
                temp_a3 = (*(s32 *)((u8 *)(arg0) + 0x30));
                if (temp_a3 >= temp_a0_2) {
                    temp_v1_4 = (*(s16 *)((u8 *)(arg0) + 0x1A));
                    temp_t8 = (*(s16 *)((u8 *)(arg0) + 0x18)) * 2;
                    (*(s16 *)((u8 *)(arg0) + 0x28)) = (s16) ((s32) (*(&D_auto_80145FB0 + temp_t8) * temp_v1_4) >> 0xF);
                    (*(s32 *)((u8 *)(arg0) + 0x30)) = temp_a0_2;
                    (*(s16 *)((u8 *)(arg0) + 0x1C)) = (s16) (*(s16 *)((u8 *)(arg0) + 0x28));
                    (*(s16 *)((u8 *)(arg0) + 0x2E)) = (s16) ((s32) (*(&D_auto_801460AE + -temp_t8) * temp_v1_4) >> 0xF);
                    (*(s16 *)((u8 *)(arg0) + 0x1E)) = (s16) (*(s16 *)((u8 *)(arg0) + 0x2E));
                } else {
                    (*(s16 *)((u8 *)(arg0) + 0x1C)) = (s16) (s32) audioAdvanceVolume((f32) (*(s16 *)((u8 *)(arg0) + 0x1C)), temp_a3, (*(s16 *)((u8 *)(arg0) + 0x26)), (*(u16 *)((u8 *)(arg0) + 0x24)));
                    (*(s16 *)((u8 *)(arg0) + 0x1E)) = (s16) (s32) audioAdvanceVolume((f32) (*(s16 *)((u8 *)(arg0) + 0x1E)), (*(s32 *)((u8 *)(arg0) + 0x30)), (*(s16 *)((u8 *)(arg0) + 0x2C)), (*(u16 *)((u8 *)(arg0) + 0x2A)));
                }
                if ((*(s16 *)((u8 *)(arg0) + 0x1C)) == 0) {
                    (*(s16 *)((u8 *)(arg0) + 0x1C)) = 1;
                }
                if ((*(s16 *)((u8 *)(arg0) + 0x1E)) == 0) {
                    (*(s16 *)((u8 *)(arg0) + 0x1E)) = 1;
                }
                temp_v1_5 = (*(void **)((u8 *)(arg0) + 0x3C));
                if ((s16) (*(u16 *)((u8 *)(temp_v1_5) + 8)) == 0xC) {
                    (*(s16 *)((u8 *)(arg0) + 0x18)) = (s16) (*(s32 *)((u8 *)(temp_v1_5) + 0xC));
                }
                if ((s16) (*(u16 *)((u8 *)(temp_v1_5) + 8)) == 0xB) {
                    (*(s32 *)((u8 *)(arg0) + 0x30)) = 0;
                    temp_v0 = (*(s32 *)((u8 *)(temp_v1_5) + 0xC));
                    (*(s16 *)((u8 *)(arg0) + 0x1A)) = (s16) ((s32) (temp_v0 * temp_v0) >> 0xF);
                    (*(s32 *)((u8 *)(arg0) + 0x34)) = (s32) (*(s16 *)((u8 *)(temp_v1_5) + 0x10));
                }
                if ((s16) (*(u16 *)((u8 *)(temp_v1_5) + 8)) == 0x10) {
                    (*(s16 *)((u8 *)(arg0) + 0x20)) = (s16) *(&D_auto_80145FB0 + ((*(s32 *)((u8 *)(temp_v1_5) + 0xC)) * 2));
                    (*(s16 *)((u8 *)(arg0) + 0x22)) = (s16) *(&D_auto_801460AE + -((*(s32 *)((u8 *)(temp_v1_5) + 0xC)) * 2));
                }
                (*(s32 *)((u8 *)(arg0) + 0x38)) = 1;
                break;
            case 14:
                if ((*(s16 *)((u8 *)(temp_v1) + 0xA)) != 0) {
                    ((VoiceCommandTable *)arg0)->command(arg0, 8, 0);
                }
                ((VoiceCommandTable *)arg0)->command(arg0, 5, (*(s32 *)((u8 *)(temp_v1) + 0xC)));
                ((VoiceCommandTable *)arg0)->command(arg0, 9, 0);
                break;
            case 15:
                spA4 = audioVolumeRampApply(arg0, &sp8E, &sp9E, sp60, arg3, spA4);
                ((VoiceCommandTable *)arg0)->command(arg0, 4, 0);
                break;
            case 0:
                (*(s32 *)((u8 *)((*(s32 *)((u8 *)(temp_v1) + 0xC))) + 0xD8)) = 0;
                audioVoiceMoveToLameList(audioSynthDriver, ((VoiceEventNode *)temp_v1)->voice);
                break;
            default:
                spA4 = audioVolumeRampApply(arg0, &sp8E, &sp9E, sp60, arg3, spA4);
                temp_v1_6 = (*(void **)((u8 *)(arg0) + 0x3C));
                ((VoiceCommandTable *)arg0)->command(arg0, (s16) (*(u16 *)((u8 *)(temp_v1_6) + 8)), (*(s32 *)((u8 *)(temp_v1_6) + 0xC)));
                break;
            }
            sp8E += sp60 * 2;
            arg2 -= sp60;
            temp_a0_3 = (*(void **)((u8 *)(arg0) + 0x3C));
            temp_t9_4 = (*(void **)((u8 *)(temp_a0_3) + 0));
            (*(void **)((u8 *)(arg0) + 0x3C)) = temp_t9_4;
            if (temp_t9_4 == NULL) {
                (*(s32 *)((u8 *)(arg0) + 0x40)) = 0;
            }
            updatePoolFree(temp_a0_3);
            if ((*(s32 *)((u8 *)(spA0) + 0x3C)) != 0) {
                goto loop_1;
            }
        }
    }
    spA4 = audioVolumeRampApply(arg0, &sp8E, &sp9E, arg2, arg3, spA4);
    temp_a0_4 = (*(s32 *)((u8 *)(arg0) + 0x34));
    if (temp_a0_4 < (*(s32 *)((u8 *)(arg0) + 0x30))) {
        (*(s32 *)((u8 *)(arg0) + 0x30)) = temp_a0_4;
    }
    return spA4;
}
#else
INCLUDE_ASM("span_1000", audioVolumeRampRate);
INCLUDE_ASM("span_1000", audioVolumeRampApply);
INCLUDE_ASM("span_1000", audioAdvanceVolume);
INCLUDE_ASM("span_1000", audioVoiceUpdateEnvelope);
#endif
