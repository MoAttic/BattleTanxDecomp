#ifndef SDK_AUDIO_FILTERS_H
#define SDK_AUDIO_FILTERS_H

#include <ultra64.h>
#include <PR/abi.h>
#include <PR/libaudio.h>

/* What a filter can be told: to take a source or a wave, to change a setting, or to start and stop. */
enum {
    AL_FILTER_FREE_VOICE,
    AL_FILTER_SET_SOURCE,
    AL_FILTER_ADD_SOURCE,
    AL_FILTER_ADD_UPDATE,
    AL_FILTER_RESET,
    AL_FILTER_SET_WAVETABLE,
    AL_FILTER_SET_DRAM,
    AL_FILTER_SET_PITCH,
    AL_FILTER_SET_UNITY_PITCH,
    AL_FILTER_START,
    AL_FILTER_SET_STATE,
    AL_FILTER_SET_VOLUME,
    AL_FILTER_SET_PAN,
    AL_FILTER_START_VOICE_ALT,
    AL_FILTER_START_VOICE,
    AL_FILTER_STOP_VOICE,
    AL_FILTER_SET_FXAMT
};

typedef struct AudioSource {
    void *input;
    Acmd *(*pull)(struct AudioSource *, s16 *, s32, s32, Acmd *);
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

/* An order for a filter that waits for its time. */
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
    u16 leftRateLow;
    s16 leftRate;
    s16 leftTarget;
    u16 rightRateLow;
    s16 rightRate;
    s16 rightTarget;
    s32 delta;
    s32 segmentEnd;
    s32 first;
    AudioUpdate *updateHead;
    AudioUpdate *updateTail;
    void **sources;
    s32 motion;
} EnvelopeFilter;


enum {
    MIX_LEFT = 0x440,
    MIX_RIGHT = 0x580,
    AUX_LEFT = 0x6C0,
    AUX_RIGHT = 0x800
};

typedef struct FilterState {
    void *input;
    s32 (*pull)();
    s32 (*setParameter)();
    s16 inputOffset, outputOffset;
    s32 type;
    void *output;
} FilterState;

typedef struct AudioBufferList {
    AudioFilter filter;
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

Acmd *envelopePull(void *filter, s16 *output, s32 count, s32 time, Acmd *commands);
int envelopeSetParameter(EnvelopeFilter *self, int cmd, void *arg);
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
