#include "sdk/audio_filters.h"

Acmd *audioMixSources(AudioBufferList *list, s16 *place, s32 samples, s32 time, Acmd *out) {
    void **buffers = list->buffers;
    s32 i;
    AudioBufferList *input = list;
    Acmd *commands;

    aClearBuffer(out, MIX_LEFT, samples * 2);
    aClearBuffer(out + 1, MIX_RIGHT, samples * 2);
    commands = out + 2;
    for (i = 0; i < input->count; i++) {
        AudioSource *source = buffers[i];

        commands = source->pull(source, place, samples, time, commands);
        aSetBuffer(commands++, 0, 0, 0, samples * 2);
        aMix(commands++, 0, 0x7FFF, AUX_LEFT, MIX_LEFT);
        aMix(commands++, 0, 0x7FFF, AUX_RIGHT, MIX_RIGHT);
    }
    return commands;
}
