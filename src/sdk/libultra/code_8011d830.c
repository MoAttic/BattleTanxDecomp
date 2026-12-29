#include "sdk/voice_commands.h"
#include "sdk/audio_filters.h"
#include "sdk/voice_lists.h"
#include "sdk/voice_pool.h"

void audioVoicePostType12(AlSynth *clock, AlVoice *voice, u8 value) {
    AudioUpdate *update;
    AudioSource *filter;

    if (!voice->pvoice) {
        return;
    }
    update = (AudioUpdate *)audioAllocateUpdate();
    if (update) {
        update->time = clock->paramSamples + voice->pvoice->offset;
        update->type = 12;
        update->data.value = value;
        update->next = NULL;
        filter = voice->pvoice->filter;
        filter->setParameter(filter, 3, update);
    }
}
