#include "sdk/audio_setup.h"
#include "sdk/voice_commands.h"
#include "ultra64.h"
#include "game/sys_80076000.h"
#include "game/mapped_calls.h"
#include "game/mapped_data.h"
#include "include_asm.h"
#include "sdk/sequence_player_init.h"

#ifdef NON_MATCHING
#include "sdk/sequence_player_init.h"

f32 floatPowInt(s16);
s32 audioAllocateVoice(s32, void *, s16 *);
s32 audioStartVoice(s32, void *, s32, f32, s32, s32, s32, s32);

void sequenceNoteOn(void *arg0, void *player) {
    AlEvent event;
    ALVoiceConfig config;
    void *sp34;
    s32 sp84;
    f32 sp8C[4];
    f32 temp_f0;
    f32 temp_f20;
    s16 *temp_v0_12;
    s16 temp_a2_3;
    s16 temp_a2_4;
    s16 temp_a2_5;
    s32 (*temp_v0_4)(s32 *, f32 *, u8, u8, s32, s32);
    s32 (*temp_v0_6)(s32 *, f32 *, u8, u8, s32, s32);
    s32 temp_a0;
    s32 temp_a0_2;
    s32 temp_a0_3;
    s32 temp_fp;
    s32 temp_fp_2;
    s32 temp_s4_2;
    s32 temp_v0_5;
    s32 temp_v0_7;
    s32 temp_v1;
    s32 var_v0;
    s32 var_v0_2;
    s32 var_v0_3;
    u8 temp_a2;
    u8 temp_a2_2;
    u8 temp_s2_2;
    u8 temp_s3;
    u8 temp_s4;
    u8 temp_s6;
    u8 temp_t6;
    u8 temp_v0_11;
    void *temp_a1;
    void *temp_s2;
    void *temp_s5;
    void *temp_v0;
    void *temp_v0_10;
    void *temp_v0_2;
    void *temp_v0_3;
    void *temp_v0_8;
    void *temp_v0_9;
    void *var_s0;
    void *var_s0_2;
    void *var_s0_3;
    void *var_s0_4;
    void *var_s0_5;
    void *var_s0_6;

    temp_s6 = (*(u8 *)((u8 *)(arg0) + 8));
    temp_s3 = (*(u8 *)((u8 *)(arg0) + 9));
    temp_s4 = (*(u8 *)((u8 *)(arg0) + 0xA));
    temp_v1 = temp_s6 & 0xF0;
    temp_t6 = temp_s6 & 0xF;
    if ((u32) (temp_v1 - 0x80) < 0x61U) {
        switch (temp_v1) {
        case 0x90:
            if (temp_s4 != 0) {
                if ((*(s32 *)((u8 *)(player) + 0x2C)) == 1) {
                    temp_v0 = sequenceFindSound(player, temp_s3 & 0xFF, temp_s4 & 0xFF, temp_t6 & 0xFF);
                    if (temp_v0 != NULL) {
                        temp_fp = temp_t6 * 0x10;
                        config.fxBus = 0;
                        config.unityPitch = 0;
                        config.priority = (s16) (*(u8 *)((u8 *)(((*(s32 *)((u8 *)(player) + 0x60)) + temp_fp)) + 8));
                        temp_v0_2 = sequenceAllocateVoice(player, temp_s3 & 0xFF, temp_s4 & 0xFF, temp_t6 & 0xFF);
                        if (temp_v0_2 != NULL) {
                            temp_a1 = temp_v0_2 + 4;
                            sp34 = temp_a1;
                            audioAllocateVoice((*(s32 *)((u8 *)(player) + 0x14)), temp_a1, &config);
                            (*(void **)((u8 *)(temp_v0_2) + 0x20)) = temp_v0;
                            (*(s8 *)((u8 *)(temp_v0_2) + 0x34)) = 0;
                            if ((s32) (*(u8 *)((u8 *)(((*(s32 *)((u8 *)(player) + 0x60)) + temp_fp)) + 0xB)) >= 0x40) {
                                (*(s8 *)((u8 *)(temp_v0_2) + 0x35)) = 2;
                            } else {
                                (*(s8 *)((u8 *)(temp_v0_2) + 0x35)) = 0;
                            }
                            temp_v0_3 = (*(void **)((u8 *)(temp_v0) + 4));
                            (*(f32 *)((u8 *)(temp_v0_2) + 0x28)) = floatPowInt((s16) (((temp_s3 - (*(u8 *)((u8 *)(temp_v0_3) + 4))) * 0x64) + (*(s8 *)((u8 *)(temp_v0_3) + 5))));
                            (*(u8 *)((u8 *)(temp_v0_2) + 0x30)) = (u8) (*(u8 *)((u8 *)((*(void **)((u8 *)(temp_v0) + 0))) + 0xC));
                            (*(u8 *)((u8 *)(temp_v0_2) + 0x37)) = 0U;
                            (*(s32 *)((u8 *)(temp_v0_2) + 0x24)) = (s32) ((*(s32 *)((u8 *)(player) + 0x1C)) + (*(s32 *)((u8 *)((*(void **)((u8 *)(temp_v0) + 0))) + 0)));
                            temp_s2 = *(u8 *)((*(s32 *)((u8 *)(player) + 0x60)) + temp_fp);
                            sp8C[0] = 127.0f;
                            temp_a2 = (*(u8 *)((u8 *)(temp_s2) + 4));
                            if (temp_a2 != 0) {
                                temp_v0_4 = (*(s32 (**)(s32 *, f32 *, u8, u8, s32, s32))((u8 *)(player) + 0x70));
                                if (temp_v0_4 != NULL) {
                                    temp_v0_5 = temp_v0_4(&sp84, &sp8C[0], temp_a2, (*(u8 *)((u8 *)(temp_s2) + 5)), (s32) (*(u8 *)((u8 *)(temp_s2) + 6)), (s32) (*(u8 *)((u8 *)(temp_s2) + 7)));
                                    if (temp_v0_5 != 0) {
                                        event.type = 0x16;
                                        event.msg.osc.vs = temp_v0_2;
                                        *(s32 *)&event.msg.osc.oscState = sp84;
                                        audioPostEvent(player + 0x48, &event, temp_v0_5);
                                        (*(u8 *)((u8 *)(temp_v0_2) + 0x37)) = (u8) ((*(u8 *)((u8 *)(temp_v0_2) + 0x37)) | 1);
                                    }
                                }
                            }
                            (*(s8 *)((u8 *)(temp_v0_2) + 0x36)) = (s8) (u32) sp8C[0];
                            sp8C[0] = 1.0f;
                            temp_a2_2 = (*(u8 *)((u8 *)(temp_s2) + 8));
                            temp_s5 = player + 0x48;
                            if (temp_a2_2 != 0) {
                                temp_v0_6 = (*(s32 (**)(s32 *, f32 *, u8, u8, s32, s32))((u8 *)(player) + 0x70));
                                if (temp_v0_6 != NULL) {
                                    temp_v0_7 = temp_v0_6(&sp84, &sp8C[0], temp_a2_2, (*(u8 *)((u8 *)(temp_s2) + 9)), (s32) (*(u8 *)((u8 *)(temp_s2) + 0xA)), (s32) (*(u8 *)((u8 *)(temp_s2) + 0xB)));
                                    if (temp_v0_7 != 0) {
                                        event.type = 0x17;
                                        event.msg.osc.vs = temp_v0_2;
                                        event.msg.osc.chan = temp_t6;
                                        *(s32 *)&event.msg.osc.oscState = sp84;
                                        audioPostEvent(temp_s5, &event, temp_v0_7);
                                        (*(u8 *)((u8 *)(temp_v0_2) + 0x37)) = (u8) ((*(u8 *)((u8 *)(temp_v0_2) + 0x37)) | 2);
                                    }
                                }
                            }
                            (*(f32 *)((u8 *)(temp_v0_2) + 0x2C)) = sp8C[0];
                            temp_v0_8 = (*(s32 *)((u8 *)(player) + 0x60)) + temp_fp;
                            temp_s2_2 = (*(u8 *)((u8 *)(temp_v0_8) + 0xA));
                            temp_f20 = (*(f32 *)((u8 *)(temp_v0_8) + 0xC)) * (*(f32 *)((u8 *)(temp_v0_2) + 0x28)) * (*(f32 *)((u8 *)(temp_v0_2) + 0x2C));
                            temp_s4_2 = voiceLevelClamped((void *)temp_v0_2, (void *)player) & 0xFF;
                            audioStartVoice((*(s32 *)((u8 *)(player) + 0x14)), sp34, (*(s32 *)((u8 *)(temp_v0) + 8)), temp_f20, sequenceVoiceGain(temp_v0_2, player), temp_s4_2, (s32) temp_s2_2, (*(s32 *)((u8 *)((*(void **)((u8 *)(temp_v0) + 0))) + 0)));
                            event.type = 6;
                            event.msg.osc.vs = sp34;
                            event.msg.osc.chan = (*(u8 *)((u8 *)((*(void **)((u8 *)(temp_v0) + 0))) + 0xD));
                            *(s32 *)&event.msg.osc.oscState = (*(s32 *)((u8 *)((*(void **)((u8 *)(temp_v0) + 0))) + 4));
                            audioPostEvent(temp_s5, &event, (*(s32 *)((u8 *)((*(void **)((u8 *)(temp_v0) + 0))) + 0)));
                            return;
                        }
                    }
                }
            } else {
            case 0x80:
                temp_v0_9 = sequenceFindVoice(player, temp_s3 & 0xFF, temp_t6 & 0xFF);
                if (temp_v0_9 != NULL) {
                    if ((*(u8 *)((u8 *)(temp_v0_9) + 0x35)) == 2) {
                        (*(u8 *)((u8 *)(temp_v0_9) + 0x35)) = 4U;
                        return;
                    }
                    (*(u8 *)((u8 *)(temp_v0_9) + 0x35)) = 3U;
                    sequenceReleaseVoice(player, temp_v0_9 + 4, (*(s32 *)((u8 *)(*(*(void ***)((u8 *)(temp_v0_9) + 0x20))) + 8)));
                    return;
                }
            }
            break;
        case 0xA0:
            temp_v0_10 = sequenceFindVoice(player, temp_s3 & 0xFF, temp_t6 & 0xFF);
            if (temp_v0_10 != NULL) {
                (*(u8 *)((u8 *)(temp_v0_10) + 0x33)) = temp_s4;
                temp_a0 = (*(s32 *)((u8 *)(temp_v0_10) + 0x24)) - (*(s32 *)((u8 *)(player) + 0x1C));
                temp_a2_3 = sequenceVoiceGain(temp_v0_10, player);
                if (temp_a0 >= 0) {
                    var_v0 = temp_a0;
                } else {
                    var_v0 = 0x3E8;
                }
                audioScheduleVolume((*(s32 *)((u8 *)(player) + 0x14)), temp_v0_10 + 4, temp_a2_3, var_v0);
                return;
            }
            break;
        case 0xD0:
            var_s0 = (*(void **)((u8 *)(player) + 0x64));
            if (var_s0 != NULL) {
                do {
                    if (temp_t6 == (*(u8 *)((u8 *)(var_s0) + 0x31))) {
                        (*(u8 *)((u8 *)(var_s0) + 0x33)) = temp_s3;
                        temp_a0_2 = (*(s32 *)((u8 *)(var_s0) + 0x24)) - (*(s32 *)((u8 *)(player) + 0x1C));
                        temp_a2_4 = sequenceVoiceGain(var_s0, player);
                        if (temp_a0_2 >= 0) {
                            var_v0_2 = temp_a0_2;
                        } else {
                            var_v0_2 = 0x3E8;
                        }
                        audioScheduleVolume((*(s32 *)((u8 *)(player) + 0x14)), var_s0 + 4, temp_a2_4, var_v0_2);
                    }
                    var_s0 = (*(void **)((u8 *)(var_s0) + 0));
                } while (var_s0 != NULL);
                return;
            }
            break;
        case 0xB0:
            switch ((s32) temp_s3) {
            case 0xE4:
            case 0xA:
                (*(u8 *)((u8 *)(((*(s32 *)((u8 *)(player) + 0x60)) + (temp_t6 * 0x10))) + 7)) = temp_s4;
                var_s0_2 = (*(void **)((u8 *)(player) + 0x64));
                if (var_s0_2 != NULL) {
                    do {
                        if (temp_t6 == (*(u8 *)((u8 *)(var_s0_2) + 0x31))) {
                            audioVoicePostType12((*(s32 *)((u8 *)(player) + 0x14)), var_s0_2 + 4, voiceLevelClamped(var_s0_2, player) & 0xFF);
                        }
                        var_s0_2 = (*(void **)((u8 *)(var_s0_2) + 0));
                    } while (var_s0_2 != NULL);
                    return;
                }
                break;
            case 0xE1:
            case 0x7:
                (*(u8 *)((u8 *)(((*(s32 *)((u8 *)(player) + 0x60)) + (temp_t6 * 0x10))) + 9)) = temp_s4;
                var_s0_3 = (*(void **)((u8 *)(player) + 0x64));
                if (var_s0_3 != NULL) {
                    do {
                        if ((temp_t6 == (*(u8 *)((u8 *)(var_s0_3) + 0x31))) && ((*(u8 *)((u8 *)(var_s0_3) + 0x34)) != 3)) {
                            temp_a0_3 = (*(s32 *)((u8 *)(var_s0_3) + 0x24)) - (*(s32 *)((u8 *)(player) + 0x1C));
                            temp_a2_5 = sequenceVoiceGain(var_s0_3, player);
                            if (temp_a0_3 >= 0) {
                                var_v0_3 = temp_a0_3;
                            } else {
                                var_v0_3 = 0x3E8;
                            }
                            audioScheduleVolume((*(s32 *)((u8 *)(player) + 0x14)), var_s0_3 + 4, temp_a2_5, var_v0_3);
                        }
                        var_s0_3 = (*(void **)((u8 *)(var_s0_3) + 0));
                    } while (var_s0_3 != NULL);
                    return;
                }
                break;
            case 0xEA:
            case 0x10:
                (*(u8 *)((u8 *)(((*(s32 *)((u8 *)(player) + 0x60)) + (temp_t6 * 0x10))) + 8)) = temp_s4;
                return;
            case 0x40:
                (*(u8 *)((u8 *)(((*(s32 *)((u8 *)(player) + 0x60)) + (temp_t6 * 0x10))) + 0xB)) = temp_s4;
                var_s0_4 = (*(void **)((u8 *)(player) + 0x64));
                if (var_s0_4 != NULL) {
                    do {
                        if (temp_t6 == (*(u8 *)((u8 *)(var_s0_4) + 0x31))) {
                            temp_v0_11 = (*(u8 *)((u8 *)(var_s0_4) + 0x35));
                            if (temp_v0_11 != 3) {
                                if ((s32) temp_s4 >= 0x40) {
                                    if (temp_v0_11 == 0) {
                                        (*(u8 *)((u8 *)(var_s0_4) + 0x35)) = 2U;
                                    }
                                } else if (temp_v0_11 == 2) {
                                    (*(u8 *)((u8 *)(var_s0_4) + 0x35)) = 0U;
                                } else if (temp_v0_11 == 4) {
                                    (*(u8 *)((u8 *)(var_s0_4) + 0x35)) = 3U;
                                    sequenceReleaseVoice(player, var_s0_4 + 4, (*(s32 *)((u8 *)(*(*(void ***)((u8 *)(var_s0_4) + 0x20))) + 8)));
                                }
                            }
                        }
                        var_s0_4 = (*(void **)((u8 *)(var_s0_4) + 0));
                    } while (var_s0_4 != NULL);
                    return;
                }
                break;
            case 0x5B:
                (*(u8 *)((u8 *)(((*(s32 *)((u8 *)(player) + 0x60)) + (temp_t6 * 0x10))) + 0xA)) = temp_s4;
                var_s0_5 = (*(void **)((u8 *)(player) + 0x64));
                if (var_s0_5 != NULL) {
                    do {
                        if (temp_t6 == (*(u8 *)((u8 *)(var_s0_5) + 0x31))) {
                            audioVoicePostType16((*(s32 *)((u8 *)(player) + 0x14)), var_s0_5 + 4, temp_s4 & 0xFF);
                        }
                        var_s0_5 = (*(void **)((u8 *)(var_s0_5) + 0));
                    } while (var_s0_5 != NULL);
                    return;
                }
                break;
            }
            break;
        case 0xC0:
            temp_v0_12 = (*(s16 **)((u8 *)(player) + 0x20));
            if ((s32) temp_s3 < *temp_v0_12) {
                voiceNodeInit(player, (*(s32 *)((u8 *)((temp_v0_12 + (temp_s3 * 4))) + 0xC)), temp_t6);
                return;
            }
            break;
        case 0xE0:
            temp_fp_2 = temp_t6 * 0x10;
            temp_f0 = floatPowInt((s16) ((s32) ((*(s16 *)((u8 *)(((*(s32 *)((u8 *)(player) + 0x60)) + temp_fp_2)) + 4)) * (((temp_s4 << 7) + temp_s3) - 0x2000)) / 8192));
            (*(f32 *)((u8 *)(((*(s32 *)((u8 *)(player) + 0x60)) + temp_fp_2)) + 0xC)) = temp_f0;
            var_s0_6 = (*(void **)((u8 *)(player) + 0x64));
            if (var_s0_6 != NULL) {
                do {
                    if (temp_t6 == (*(u8 *)((u8 *)(var_s0_6) + 0x31))) {
                        audioVoicePostPitch((*(s32 *)((u8 *)(player) + 0x14)), var_s0_6 + 4, (*(f32 *)((u8 *)(var_s0_6) + 0x28)) * temp_f0 * (*(f32 *)((u8 *)(var_s0_6) + 0x2C)));
                    }
                    var_s0_6 = (*(void **)((u8 *)(var_s0_6) + 0));
                } while (var_s0_6 != NULL);
            }
            break;
        }
    }
}
#else
INCLUDE_ASM("span_1000", sequenceNoteOn);
#endif
#include "shared/bt_span_1000_code_80119b60.h"

              /* size 0x0 */

void audioHandlerEmptyA(void) {

}

#ifdef NON_MATCHING
s32 sequenceHandleTempoEvent(s16 *, void *);
s32 eventListRemoveMatching(s32, s32);
s32 audioPostEvent(s32, s16 *, s32);
s32 audioVoiceRelease(s32, s32 *);
#include "sdk/audio_data.h"

/**
 * Run the events of a sequence player that are due.
 *
 * @behavior Take each queued event whose delta has run out, handle it by type (note, volume, oscillator, tempo and
 * the others), call the oscillator update routine of the player for oscillator events, and return the time to the
 * next event.
 */
ALMicroTime sequencePlayerUpdate(void *arg0) {
    AlEvent event;
    s32 sp4C;
    s16 *sp50;
    s16 sp88[16];
    f32 spA8[5];
    s32 *temp_a0;
    s32 *temp_a1;
    s32 *temp_a1_2;
    s32 *temp_a1_3;
    s32 *temp_s0;
    s32 *temp_s0_2;
    s32 *temp_s0_4;
    s32 *temp_s1;
    s32 *temp_s1_2;
    s32 *temp_s1_3;
    s32 *temp_s1_4;
    s32 *var_s1;
    s32 *var_s1_2;
    s16 temp_a2;
    s16 temp_a2_2;
    s32 temp_a0_2;
    s32 temp_a0_3;
    s32 temp_s0_5;
    s32 temp_s3;
    s32 temp_s3_2;
    s32 temp_s4;
    s32 temp_s4_2;
    s32 temp_v0;
    s32 temp_v0_2;
    s32 var_s5;
    s32 var_v0;
    s32 var_v0_2;
    u16 temp_t7;
    u8 temp_s0_3;

    sp50 = arg0 + 0x38;
    var_s5 = arg0 + 0x48;
    do {
        temp_t7 = (*(u16 *)((u8 *)(arg0) + 0x38));
        switch (temp_t7) {
        case 0:
            temp_a0 = (*(s32 **)((u8 *)(arg0) + 0x18));
            if (temp_a0 != NULL) {
                sequenceReadEvent(temp_a0, &sp88[0]);
                switch (sp88[0]) {
                case 1:
                    sp4C = var_s5;
                    sequenceNoteOn(&sp88[0], arg0);
                    var_s5 = sp4C;
                    sequencePostNextEvent(arg0);
                    break;
                case 3:
                    sequenceHandleTempoEvent(&sp88[0], arg0);
                    sequencePostNextEvent(arg0);
                    break;
                case 4:
                    (*(s32 *)((u8 *)(arg0) + 0x2C)) = 2;
                    sp88[0] = 0x10;
                    audioPostEvent(var_s5, &sp88[0], 0x7FFFFFFF);
                    break;
                }
            }
            break;
        case 9:
            event.type = 9;
            audioPostEvent(var_s5, &event, (*(s32 *)((u8 *)(arg0) + 0x5C)));
            break;
        case 5:
            temp_s0 = (*(s32 **)((u8 *)(arg0) + 0x3C));
            audioVoicePostType15((*(s32 *)((u8 *)(arg0) + 0x14)), temp_s0);
            audioVoiceRelease((*(s32 *)((u8 *)(arg0) + 0x14)), temp_s0);
            temp_s1 = (*(s32 **)((u8 *)(temp_s0) + 0x10));
            if ((*(u8 *)((u8 *)(temp_s1) + 0x37)) != 0) {
                sequenceStopOscillator(arg0, temp_s1);
            }
            heapBlockFree(arg0, temp_s0);
            break;
        case 6:
            temp_s0_2 = (*(s32 **)((u8 *)(arg0) + 0x3C));
            temp_s1_2 = (*(s32 **)((u8 *)(temp_s0_2) + 0x10));
            if ((*(u8 *)((u8 *)(temp_s1_2) + 0x34)) == 0) {
                (*(u8 *)((u8 *)(temp_s1_2) + 0x34)) = 1U;
            }
            temp_s3 = (*(s32 *)((u8 *)(arg0) + 0x40));
            (*(u8 *)((u8 *)(temp_s1_2) + 0x30)) = (u8) (*(u8 *)((u8 *)(arg0) + 0x44));
            (*(s32 *)((u8 *)(temp_s1_2) + 0x24)) = (s32) ((*(s32 *)((u8 *)(arg0) + 0x1C)) + temp_s3);
            audioScheduleVolume((*(s32 *)((u8 *)(arg0) + 0x14)), temp_s0_2, sequenceVoiceGain(temp_s1_2, arg0), temp_s3);
            break;
        case 22:
            temp_s4 = (*(s32 *)((u8 *)(arg0) + 0x40));
            temp_s1_3 = (*(s32 **)((u8 *)(arg0) + 0x3C));
            temp_s3_2 = ((ALSeqPlayer *)arg0)->updateOsc((void *)temp_s4, &spA8[0]);
            (*(s8 *)((u8 *)(temp_s1_3) + 0x36)) = (s8) (u32) spA8[0];
            temp_a0_2 = (*(s32 *)((u8 *)(temp_s1_3) + 0x24)) - (*(s32 *)((u8 *)(arg0) + 0x1C));
            temp_a2 = sequenceVoiceGain(temp_s1_3, arg0);
            if (temp_a0_2 >= 0) {
                var_v0 = temp_a0_2;
            } else {
                var_v0 = 0x3E8;
            }
            audioScheduleVolume((*(s32 *)((u8 *)(arg0) + 0x14)), temp_s1_3 + 4, temp_a2, var_v0);
            event.type = 0x16;
            event.msg.osc.vs = temp_s1_3;
            *(s32 *)&event.msg.osc.oscState = temp_s4;
            audioPostEvent(var_s5, &event, temp_s3_2);
            break;
        case 23:
            temp_s4_2 = (*(s32 *)((u8 *)(arg0) + 0x40));
            temp_s1_4 = (*(s32 **)((u8 *)(arg0) + 0x3C));
            temp_s0_3 = (*(u8 *)((u8 *)(arg0) + 0x44));
            temp_v0_2 = ((ALSeqPlayer *)arg0)->updateOsc((void *)temp_s4_2, &spA8[0]);
            (*(f32 *)((u8 *)(temp_s1_4) + 0x2C)) = spA8[0];
            audioVoicePostPitch((*(s32 *)((u8 *)(arg0) + 0x14)), temp_s1_4 + 4, (*(f32 *)((u8 *)(((*(s32 *)((u8 *)(arg0) + 0x60)) + (temp_s0_3 * 0x10))) + 0xC)) * ((*(f32 *)((u8 *)(temp_s1_4) + 0x28)) * (*(f32 *)((u8 *)(temp_s1_4) + 0x2C))));
            event.type = 0x17;
            event.msg.osc.vs = temp_s1_4;
            *(s32 *)&event.msg.osc.oscState = temp_s4_2;
            event.msg.osc.chan = temp_s0_3;
            audioPostEvent(var_s5, &event, temp_v0_2);
            break;
        case 2:
            sp4C = var_s5;
            sequenceNoteOn(sp50, arg0);
            break;
        case 7:
            sequenceHandleTempoEvent(sp50, arg0);
            break;
        case 15:
            if ((*(s32 *)((u8 *)(arg0) + 0x2C)) != 1) {
                (*(s32 *)((u8 *)(arg0) + 0x2C)) = 1;
                sequencePostNextEvent(arg0);
            }
            break;
        case 16:
            if ((*(s32 *)((u8 *)(arg0) + 0x2C)) == 2) {
                if ((*(s32 **)((u8 *)(arg0) + 0x64)) != NULL) {
                    do {
                        temp_s0_4 = (*(s32 **)((u8 *)(arg0) + 0x64)) + 4;
                        audioVoicePostType15((*(s32 *)((u8 *)(arg0) + 0x14)), temp_s0_4);
                        audioVoiceRelease((*(s32 *)((u8 *)(arg0) + 0x14)), temp_s0_4);
                        if ((*(u8 *)((u8 *)((*(s32 **)((u8 *)(arg0) + 0x64))) + 0x37)) != 0) {
                            sequenceStopOscillator(arg0, (*(s32 **)((u8 *)(arg0) + 0x64)));
                        }
                        heapBlockFree(arg0, temp_s0_4);
                    } while ((*(s32 **)((u8 *)(arg0) + 0x64)) != NULL);
                }
                (*(s32 *)((u8 *)(arg0) + 0x1C)) = 0;
                (*(s32 *)((u8 *)(arg0) + 0x2C)) = 0;
            }
            break;
        case 17:
            if ((*(s32 *)((u8 *)(arg0) + 0x2C)) == 1) {
                eventListRemoveMatching(var_s5, 0);
                eventListRemoveMatching(var_s5, 2);
                var_s1 = (*(s32 **)((u8 *)(arg0) + 0x64));
                if (var_s1 != NULL) {
                    do {
                        temp_s0_5 = var_s1 + 4;
                        if (sequenceCheckRelease(arg0, temp_s0_5, 0xC350) != 0) {
                            sequenceReleaseVoice(arg0, temp_s0_5, 0xC350);
                        }
                        var_s1 = *var_s1;
                    } while (var_s1 != NULL);
                }
                (*(s32 *)((u8 *)(arg0) + 0x2C)) = 2;
                event.type = 0x10;
                audioPostEvent(var_s5, &event, 0x7FFFFFFF);
            }
            break;
        case 10:
            var_s1_2 = (*(s32 **)((u8 *)(arg0) + 0x64));
            (*(s16 *)((u8 *)(arg0) + 0x32)) = (s16) (*(s32 **)((u8 *)(arg0) + 0x3C));
            if (var_s1_2 != NULL) {
                do {
                    temp_a0_3 = (*(s32 *)((u8 *)(var_s1_2) + 0x24)) - (*(s32 *)((u8 *)(arg0) + 0x1C));
                    temp_a2_2 = sequenceVoiceGain(var_s1_2, arg0);
                    if (temp_a0_3 >= 0) {
                        var_v0_2 = temp_a0_3;
                    } else {
                        var_v0_2 = 0x3E8;
                    }
                    audioScheduleVolume((*(s32 *)((u8 *)(arg0) + 0x14)), var_s1_2 + 4, temp_a2_2, var_v0_2);
                    var_s1_2 = (*(s32 **)((u8 *)(var_s1_2) + 0));
                } while (var_s1_2 != NULL);
            }
            break;
        case 11:
            (*(s32 **)((u8 *)(arg0) + 0x7C)) = (s32 *) (*(s32 **)((u8 *)(arg0) + 0x3C));
            (*(s32 *)((u8 *)(arg0) + 0x80)) = (s32) (*(s32 *)((u8 *)(arg0) + 0x40));
            (*(s32 *)((u8 *)(arg0) + 0x84)) = (s32) (*(u8 *)((u8 *)(arg0) + 0x44));
            break;
        case 12:
            (*(u8 *)((u8 *)(((*(s32 *)((u8 *)(arg0) + 0x60)) + ((u8) (*(s32 **)((u8 *)(arg0) + 0x3C)) * 0x10))) + 8)) = (u8) (*(u8 *)((u8 *)(arg0) + 0x3D));
            break;
        case 13:
            temp_a1 = (*(s32 **)((u8 *)(arg0) + 0x3C));
            (*(s32 **)((u8 *)(arg0) + 0x18)) = temp_a1;
            if (temp_a1 != NULL) {
                (*(s32 *)((u8 *)(arg0) + 0x24)) = (s32) (D_80075C78 * (*(f32 *)((u8 *)(temp_a1) + 0x14)));
            } else {
                (*(s32 *)((u8 *)(arg0) + 0x24)) = 0x1E8;
            }
            temp_a1_2 = (*(s32 **)((u8 *)(arg0) + 0x20));
            if (temp_a1_2 != NULL) {
                seqPlayerInitChannels(arg0, temp_a1_2);
            }
            break;
        case 14:
            temp_a1_3 = (*(s32 **)((u8 *)(arg0) + 0x3C));
            (*(s32 **)((u8 *)(arg0) + 0x20)) = temp_a1_3;
            seqPlayerInitChannels(arg0, temp_a1_3);
            break;
        }
        temp_v0 = eventListNext(var_s5, sp50);
        (*(s32 *)((u8 *)(arg0) + 0x28)) = temp_v0;
    } while (temp_v0 == 0);
    (*(s32 *)((u8 *)(arg0) + 0x1C)) = (s32) ((*(s32 *)((u8 *)(arg0) + 0x1C)) + temp_v0);
    return temp_v0;
}
#else
INCLUDE_ASM("span_1000", sequencePlayerUpdate);
#endif
