#include "sdk/voice_commands.h"
#include "include_asm.h"

#ifdef NON_MATCHING
#include "ultra64.h"
#include "game/sys_80076000.h"
#include "game/mapped_calls.h"
#include "game/mapped_data.h"
#include "span_1000/code_800e9538.h"
#include "span_1000/code_8007963c.h"
#include "game/sys_8011c210.h"
typedef struct SoundEvent {
    ListNode link;
    s32 delta;
    s32 type;
    void *sound;
} SoundEvent;

/* The caller passes the queue in s2 and the sound in s3. */
void audioRemoveSoundEvents(ListNode *queue, void *sound) {
    OSIntMask mask = osSetIntMask(1);
    SoundEvent *event = (SoundEvent *)queue[1].prev;
    SoundEvent *next;

    while (event != NULL) {
        next = (SoundEvent *)event->link.prev;
        if (event->sound == sound) {
            if (next != NULL) {
                next->delta += event->delta;
            }
            audioUnlinkNode(&event->link);
            audioLinkNode(&event->link, queue);
        }
        event = next;
    }
    osSetIntMask(mask);
}
#else
INCLUDE_ASM("span_1000", audioRemoveSoundEvents);
#endif
#include "shared/bt_span_1000_code_8011c2b0.h"

              /* size 0x0 */

void slotHandlerEmptyA(void) {

}

              /* size 0x0 */

void slotHandlerEmptyB(void) {

}

#ifdef NON_MATCHING
#include "sdk/audio_calls.h"
#include "sdk/audio_data.h"

/**
 * Process the events of a sound player that are due.
 *
 * @behavior Take each due event of the sound player, start, stop, retune or release the voice of its slot by the
 * event type with the envelope and pitch of the sound, and repost the repeating events.
 */
void audioProcessSoundEvents(void *arg0) {
    struct {
        u8 reserved48[4];
        void *sp4C;
        u8 reserved50[106];
        s16 spBA;
        u8 reservedBC[4];
        s16 spC0;
        u8 reservedC2[2];
        void *spC4;
        u8 reservedC8[8];
        f32 spD0;
        u8 reservedD4[3];
        u8 spD7;
        u8 reservedD8[23];
        s16 spF4;
        u8 tail[32];
    } local;
    ALVoiceConfig config;
    f32 temp_f0_3;
    f64 temp_f0;
    f64 temp_f0_2;
    f64 temp_f0_4;
    f64 temp_f20;
    s16 temp_v0_2;
    s16 var_v1;
    s16 var_v1_2;
    s32 temp_s0;
    s32 temp_s7;
    s32 temp_v0;
    s32 temp_v1;
    s32 var_a2;
    s32 var_a3;
    s32 var_a3_2;
    s32 var_t0_2;
    u8 temp_t6;
    u8 temp_t9;
    u8 var_t0;
    ALEnvelope *attack;
    ALEnvelope *decay;
    ALSound *sound;
    void *temp_s5;
    void *var_s4;

    temp_f20 = D_80075D60;
    var_s4 = arg0 + 0x28;
    temp_s7 = arg0 + 0x14;
    do {
        temp_v0_2 = (*(s16 *)((u8 *)(arg0) + 0x28));
        if (temp_v0_2 == 5) {
            local.spF4 = 5;
            audioPostEvent(temp_s7, &local.spF4, (*(s32 *)((u8 *)(arg0) + 0x48)));
        } else {
            temp_s5 = (*(void **)((u8 *)(arg0) + 0x2C));
            sound = ((Slot *)temp_s5)->sound;
            switch (temp_v0_2) {
            case 0:
                if (((*(s32 *)((u8 *)(temp_s5) + 0x28)) == 0) && (sound != NULL)) {
                    config.fxBus = 0;
                    config.unityPitch = 0;
                    config.priority = (*(s16 *)((u8 *)(temp_s5) + 0x20));
                    audioAllocateVoice(((ALSndPlayer *)arg0)->drvr, temp_s5, &config);
                    attack = sound->envelope;
                    var_t0 = 0x7F;
                    local.spBA = (s16) ((s32) (attack->attackVolume * (*(s16 *)((u8 *)(temp_s5) + 0x2C))) / 127);
                    var_v1 = ((*(u8 *)((u8 *)(temp_s5) + 0x2E)) + sound->samplePan) - 0x40;
                    if (var_v1 <= 0) {
                        var_v1 = 0;
                    }
                    if (var_v1 < 0x7F) {
                        var_t0 = var_v1 & 0xFF;
                    }
                    local.spD0 = (*(f32 *)((u8 *)(temp_s5) + 0x24));
                    temp_s0 = attack->attackTime;
                    local.spD7 = var_t0;
                    audioVoicePostType14(((ALSndPlayer *)arg0)->drvr, temp_s5, (s32)sound->wavetable);
                    (*(s32 *)((u8 *)(temp_s5) + 0x28)) = 1;
                    audioVoicePostType12(((ALSndPlayer *)arg0)->drvr, temp_s5, local.spD7);
                    audioScheduleVolume(((ALSndPlayer *)arg0)->drvr, temp_s5, local.spBA, temp_s0);
                    audioVoicePostPitch(((ALSndPlayer *)arg0)->drvr, temp_s5, local.spD0);
                    audioVoicePostType16(((ALSndPlayer *)arg0)->drvr, temp_s5, (*(u8 *)((u8 *)(temp_s5) + 0x2F)));
                    local.spC0 = 6;
                    local.spC4 = temp_s5;
                    temp_f0 = (f64) ((f32) sound->envelope->attackTime / (*(f32 *)((u8 *)(temp_s5) + 0x24)));
                    if (temp_f20 < temp_f0) {
                        var_a2 = 0x7FFFFFFF;
                    } else {
                        var_a2 = (s32) temp_f0;
                    }
                    audioPostEvent(temp_s7, &local.spC0, var_a2);
                }
                break;
            case 1:
                if (((*(s32 *)((u8 *)(temp_s5) + 0x28)) == 1) && (sound != NULL)) {
                    temp_f0_2 = (f64) ((f32) sound->envelope->releaseTime / (*(f32 *)((u8 *)(temp_s5) + 0x24)));
                    if (temp_f20 < temp_f0_2) {
                        var_a3 = 0x7FFFFFFF;
                    } else {
                        var_a3 = (s32) temp_f0_2;
                    }
                    audioScheduleVolume(((ALSndPlayer *)arg0)->drvr, temp_s5, 0, var_a3);
                    if (var_a3 != 0) {
                        local.spC0 = 7;
                        local.spC4 = temp_s5;
                        audioPostEvent(temp_s7, &local.spC0, var_a3);
                        (*(s32 *)((u8 *)(temp_s5) + 0x28)) = 2;
                    } else {
                        audioVoicePostType15(((ALSndPlayer *)arg0)->drvr, temp_s5);
                        audioVoiceRelease(((ALSndPlayer *)arg0)->drvr, temp_s5);
                        local.sp4C = var_s4;
                        audioRemoveSoundEvents((ListNode *)temp_s7, temp_s5);
block_45:
                        (*(s32 *)((u8 *)(temp_s5) + 0x28)) = 0;
                    }
                }
                break;
            case 2:
                temp_t6 = (*(u8 *)((u8 *)(var_s4) + 8));
                (*(u8 *)((u8 *)(temp_s5) + 0x2E)) = temp_t6;
                if (((*(s32 *)((u8 *)(temp_s5) + 0x28)) == 1) && (sound != NULL)) {
                    var_t0_2 = 0x7F;
                    var_v1_2 = ((temp_t6 & 0xFF) + sound->samplePan) - 0x40;
                    if (var_v1_2 <= 0) {
                        var_v1_2 = 0;
                    }
                    if (var_v1_2 < 0x7F) {
                        var_t0_2 = var_v1_2 & 0xFF;
                    }
                    audioVoicePostType12(((ALSndPlayer *)arg0)->drvr, temp_s5, var_t0_2 & 0xFF);
                }
                break;
            case 4:
                temp_f0_3 = (*(f32 *)((u8 *)(var_s4) + 8));
                (*(f32 *)((u8 *)(temp_s5) + 0x24)) = temp_f0_3;
                if ((f64) temp_f0_3 < D_80075D90) {
                    (*(f32 *)((u8 *)(temp_s5) + 0x24)) = (f32) D_auto_80075D98;
                }
                if ((*(s32 *)((u8 *)(temp_s5) + 0x28)) == 1) {
                    audioVoicePostPitch(((ALSndPlayer *)arg0)->drvr, temp_s5, (*(f32 *)((u8 *)(temp_s5) + 0x24)));
                }
                break;
            case 8:
                temp_t9 = (*(u8 *)((u8 *)(var_s4) + 8));
                (*(u8 *)((u8 *)(temp_s5) + 0x2F)) = temp_t9;
                if ((*(s32 *)((u8 *)(temp_s5) + 0x28)) == 1) {
                    audioVoicePostType16(((ALSndPlayer *)arg0)->drvr, temp_s5, temp_t9 & 0xFF);
                }
                break;
            case 3:
                (*(s16 *)((u8 *)(temp_s5) + 0x2C)) = (s16) (*(u8 *)((u8 *)(var_s4) + 8));
                if (((*(s32 *)((u8 *)(temp_s5) + 0x28)) == 1) && (sound != NULL)) {
                    audioScheduleVolume(((ALSndPlayer *)arg0)->drvr, temp_s5, (s16) ((s32) (sound->envelope->decayVolume * (*(s16 *)((u8 *)(temp_s5) + 0x2C))) / 127), 0x3E8);
                }
                break;
            case 6:
                decay = sound->envelope;
                temp_v1 = decay->decayTime;
                if (temp_v1 != -1) {
                    temp_f0_4 = (f64) ((f32) temp_v1 / (*(f32 *)((u8 *)(temp_s5) + 0x24)));
                    if (temp_f20 < temp_f0_4) {
                        var_a3_2 = 0x7FFFFFFF;
                    } else {
                        var_a3_2 = (s32) temp_f0_4;
                    }
                    audioScheduleVolume(((ALSndPlayer *)arg0)->drvr, temp_s5, (s16) ((s32) (decay->decayVolume * (*(s16 *)((u8 *)(temp_s5) + 0x2C))) / 127), var_a3_2);
                    local.spC0 = 1;
                    local.spC4 = temp_s5;
                    audioPostEvent(temp_s7, &local.spC0, var_a3_2);
                }
                break;
            case 7:
                audioVoicePostType15(((ALSndPlayer *)arg0)->drvr, temp_s5);
                audioVoiceRelease(((ALSndPlayer *)arg0)->drvr, temp_s5);
                local.sp4C = var_s4;
                audioRemoveSoundEvents((ListNode *)temp_s7, temp_s5);
                goto block_45;
            }
        }
        temp_v0 = eventListNext(temp_s7, var_s4);
        (*(s32 *)((u8 *)(arg0) + 0x4C)) = temp_v0;
    } while (temp_v0 == 0);
    (*(s32 *)((u8 *)(arg0) + 0x50)) = (s32) ((*(s32 *)((u8 *)(arg0) + 0x50)) + temp_v0);
}
#else
INCLUDE_ASM("span_1000", audioProcessSoundEvents);
#endif
