#ifndef SDK_AUX_BUS_H
#define SDK_AUX_BUS_H

#include "sdk/audio_filters.h"

s32 audioAuxAddSource(AudioBufferList *list, s32 parameter, void *buffer);
Acmd *audioAuxPull(AudioBufferList *list, s16 *place, s32 samples, s32 time, Acmd *commands);

#endif
