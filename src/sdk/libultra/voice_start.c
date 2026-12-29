#include "sdk/voice_start.h"
#include "sdk/voice_lists.h"
#include "sdk/voice_pool.h"
#include "game/mapped_calls.h"

void audioStartVoice(AlSynth *clock, AlVoice *voice, ALWaveTable *wave,
                   f32 pitch, s16 volume, u8 pan, u8 mix, s32 duration) {
    VoiceStart *update;
    AudioSource *filter;

    if (!voice->pvoice) {
        return;
    }
    update = (VoiceStart *)audioAllocateUpdate();
    if (update) {
        if ((s32)mix < 0) {
            mix = (u8)-mix;
        }
        update->time = clock->paramSamples + voice->pvoice->offset;
        update->next = NULL;
        update->type = 13;
        update->parameter = voice->unityPitch;
        update->pan = pan;
        update->volume = volume;
        update->mix = mix;
        update->pitch = pitch;
        update->duration = audioDurationToSamples(clock, duration);
        update->wave = wave;
        filter = voice->pvoice->filter;
        filter->setParameter(filter, 3, update);
    }
}
