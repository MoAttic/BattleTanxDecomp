#include "sdk/audio_filters.h"

Acmd *audioSaveStereo(FilterState *filter, s16 *place, s32 samples, s32 time, Acmd *commands) {
    AudioSource *source = filter->input;

    commands = source->pull(source, place, samples, time, commands);
    aSetBuffer(commands++, 0, 0, 0, samples * 2);
    aInterleave(commands++, MIX_LEFT, MIX_RIGHT);
    aSetBuffer(commands++, 0, 0, 0, samples * 4);
    aSaveBuffer(commands++, filter->output);
    return commands;
}
