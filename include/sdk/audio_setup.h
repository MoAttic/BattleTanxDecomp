#ifndef SDK_AUDIO_SETUP_H
#define SDK_AUDIO_SETUP_H

#include <ultra64.h>

struct AudioFilter;
struct SaveFilter;
struct Decoder;

void audioCallbackRecordInit(struct SaveFilter *obj);
void callbackSetupResampler(struct AudioFilter *obj, s32 heap);
void callbackSetupSource0(struct Decoder *obj, s32 (*callback)(void *), s32 heap);

#endif
