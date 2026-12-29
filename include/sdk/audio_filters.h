#ifndef SDK_AUDIO_FILTERS_H
#define SDK_AUDIO_FILTERS_H

#include <ultra64.h>
#include <PR/abi.h>
#include <PR/libaudio.h>

typedef struct AudioSource {
    void *input;
    Acmd *(*pull)(struct AudioSource *, s32, s32, s32, Acmd *);
    s32 (*setParameter)(struct AudioSource *, s32, void *);
} AudioSource;

/* What every filter of a voice starts with: its input, how it renders and takes parameters, and its buffer offsets. */
typedef struct AudioFilter {
    void *input;
    s32 (*pull)();
    s32 (*setParameter)();
    s16 inputOffset;
    s16 outputOffset;
    s32 type;
} AudioFilter;

/* The filter that decodes a wave table. The names are those of the decoder state it hands to the RSP. */
typedef struct LoadFilter {
    AudioFilter filter;
    s32 state;
    s32 loopState;
    ALADPCMloop *loop;
    u32 loopStart, loopEnd;
    void *table;
    s32 bookSize;
    s32 dma;
    void *dmaState;
    s32 sample;
    s32 lastSample;
    s32 first;
    s32 memoryIn;
} LoadFilter;

/* The filter that applies volume and pan: the gains now, the rates they move by and the targets they reach. */
typedef struct EnvelopeFilter {
    AudioFilter filter;
    s32 state;
    s16 pan;
    s16 volume;
    s16 leftGain;
    s16 rightGain;
    s16 dryAmount;
    s16 wetAmount;
    s16 leftRateLow;
    s16 leftRate;
    s16 leftTarget;
    s16 rightRateLow;
    s16 rightRate;
    s16 rightTarget;
    s32 delta;
    s32 segmentEnd;
    s32 first;
    struct ChainNode *updateHead;
    struct ChainNode *updateTail;
    void **sources;
    s32 motion;
} EnvelopeFilter;

typedef struct AudioVoice {
    AlLink node;
    AlVoice *owner;
    AudioSource *filter;
    u8 reserved10[0xC8];
    s32 offset;
} AudioVoice;

typedef struct AudioUpdate {
    struct AudioUpdate *next;
    s32 time;
    s16 type;
    s16 parameter;
    union {
        s32 value;
        f32 pitch;
    } data;
    s32 duration;
} AudioUpdate;

typedef struct AudioClock {
    u8 reserved00[0x1C];
    s32 time;
} AudioClock;

enum {
    MIX_LEFT = 0x440,
    MIX_RIGHT = 0x580,
    AUX_LEFT = 0x6C0,
    AUX_RIGHT = 0x800
};

typedef struct AudioParameter {
    u8 reserved[8];
    AudioVoice *voice;
    u8 reserved0C[10];
    s16 value;
    u8 reserved18[2];
    s16 parameter;
} AudioParameter;

typedef struct FilterState {
    void *input;
    u8 reserved[16];
    void *output;
} FilterState;

typedef struct AudioBufferList {
    u8 reserved[20];
    s32 count;
    u32 capacity;
    void **buffers;
} AudioBufferList;

typedef struct SequenceCursor {
    u8 *start;
    u8 *track;
    u8 *cursor;
    s32 ticks;
    u32 length;
    f32 quartersPerTick;
    s16 ticksPerQuarter;
    s16 status;
    u8 reserved1C[22];
    s16 division;
} SequenceCursor;

typedef struct SequenceMark {
    u8 *cursor;
    s32 ticks;
    u32 nextTicks;
    s16 status;
} SequenceMark;

typedef struct AudioHeap {
    u8 *base;
    u8 *cursor;
    s32 size;
    s32 count;
} AudioHeap;

void filterDelayLineInit(FilterState *filter, void *config, void *heap);
s32 audioBufferListAppend(AudioBufferList *list, s32 parameter, void *buffer);
s32 filterSetInput(FilterState *filter, s32 parameter, void *value);

extern f64 D_auto_80075E90;

typedef struct {
    s16 type;
    u32 delta;
    u8 data[6];
} SequenceEvent;

void sequenceReadEvent(SequenceCursor *sequence, SequenceEvent *event);
void sequenceInitMidi(SequenceCursor *sequence, u8 *data, u32 length);
void sequenceMarkAtTick(SequenceCursor *sequence, SequenceMark *mark, u32 target);

#endif
