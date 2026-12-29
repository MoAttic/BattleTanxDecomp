#include "sdk/voice_volume.h"
#include "sdk/voice_lists.h"
#include "sdk/voice_pool.h"
#include "game/mapped_calls.h"

void audioSetPriority(void *context, AlVoice *voice, u16 value) {
    voice->priority = value;
}

void audioScheduleVolume(AlSynth *clock, AlVoice *voice, s16 value, s32 duration) {
    AudioUpdate *update;
    AudioSource *filter;

    if (!voice->pvoice) {
        return;
    }
    update = (AudioUpdate *)audioAllocateUpdate();
    if (update) {
        update->time = clock->paramSamples + voice->pvoice->offset;
        update->type = 11;
        update->data.value = value;
        update->duration = audioDurationToSamples(clock, duration);
        update->next = NULL;
        filter = voice->pvoice->filter;
        filter->setParameter(filter, 3, update);
    }
}
