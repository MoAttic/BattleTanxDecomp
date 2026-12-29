#include <ultra64.h>

#include "sdk/audio_filters.h"

Acmd *audioAuxPull(AudioBufferList *context, s16 *place, s32 samples, s32 time, Acmd *output) {
    AudioBufferList *list = context;
    void **buffers = list->buffers;
    Acmd *commands;
    s32 i;

    aClearBuffer(output, AUX_LEFT, samples * 2);
    aClearBuffer(output + 1, AUX_RIGHT, samples * 2);
    commands = output + 2;
    for (i = 0; i < list->count; i++) {
        AudioSource *source = buffers[i];

        commands = source->pull(source, place, samples, time, commands);
    }
    return commands;
}
