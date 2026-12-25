#include "sdk/voice_pool.h"
#include "sdk/voice_lists.h"
#include "sdk/voice_pool.h"

s32 audioAllocateVoice(AlSynth *synth, AlVoice *voice, ALVoiceConfig *config) {
    AudioVoice *physical = NULL;
    AudioSource *filter;
    AudioUpdate *update;
    s32 stolen;

    voice->priority = config->priority;
    voice->unityPitch = config->unityPitch;
    voice->table = NULL;
    voice->fxBus = config->fxBus;
    voice->state = 0;
    voice->pvoice = NULL;
    stolen = audioSelectVoice(synth, &physical, config->priority);
    if (physical) {
        filter = physical->filter;
        if (stolen) {
            physical->offset = 512;
            physical->owner->pvoice = NULL;
            update = (AudioUpdate *)audioAllocateUpdate();
            update->time = synth->paramSamples;
            update->type = 11;
            update->data.value = 0;
            update->duration = physical->offset - 64;
            filter->setParameter(filter, 3, update);
            update = (AudioUpdate *)audioAllocateUpdate();
            if (update) {
                update->time = synth->paramSamples + physical->offset;
                update->type = 15;
                update->next = NULL;
                filter->setParameter(filter, 3, update);
            }
        } else {
            physical->offset = 0;
        }
        physical->owner = voice;
        voice->pvoice = physical;
    }
    return physical != NULL;
}
