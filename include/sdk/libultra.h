#ifndef SDK_LIBULTRA_H
#define SDK_LIBULTRA_H
void audioSynthDriverDetach(int arg0);

#include <PR/abi.h>
#include "sdk/pak_directory.h"
#include "sdk/audio_filters.h"
#include <PR/libaudio.h>
#include "shared/bt_span_1000_code_80091a60.h"
#pragma once

#include "sdk/controller_io.h"

#pragma once

typedef struct Header Header;

struct Header {
    int repaired;
    int random;
    unsigned long long serialMiddle;
    unsigned long long serialLow;
    unsigned short deviceId;
    unsigned char banks;
    unsigned char version;
    unsigned short checksum;
    unsigned short invertedChecksum;
};

extern int pakChecksumId(Header *h, unsigned short *a, unsigned short *b);

#pragma once



#include "shared/bt_span_1000_code_8008b1f0.h"
#pragma once



struct ChainNode {
    struct ChainNode *next;
};

#pragma once

#pragma once

/* The filter that ends a bus: it saves the mixed samples to memory. */
typedef struct SaveFilter {
    AudioFilter filter;
    s32 dramOut;
    s32 first;
} SaveFilter;

#include "sdk/audio_filters.h"
Acmd *audioSaveStereo(FilterState *filter, s16 *place, s32 samples, s32 time, Acmd *commands);

extern s32 filterSetParameter(FilterState *, s32, void *);

extern void callbackRecordSetup(AudioFilter *arg0, int (*arg1)(), int (*arg2)(), int arg3);

Acmd *audioMixSources(AudioBufferList *list, s16 *place, s32 samples, s32 time, Acmd *commands);

#include <ultra64.h>
#pragma once

#include "sdk/voice_lists.h"

extern s32 audioSynthDriver;

void synthDriverInitClient(AlSynth *synth, AlSynConfig *config);

void resamplerPull();
int resamplerSetParameter();
#include "sdk/sound_player.h"

#endif
