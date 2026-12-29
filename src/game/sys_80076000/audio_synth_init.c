#include <ultra64.h>
#include "sdk/sound_player.h"
#include "game/mapped_calls.h"
#include "game/mapped_data.h"
#include "game/sys_80076000.h"
#include "span_1000/code_8007963c.h"

#include "include_asm.h"

#include "shared/bt_span_1000_code_8007963c.h"
#include <ultra64.h>

#include "span_1000/code_8007963c.h"

 /* extern */
                  /* extern */

void audioInitSynthDriver(void) {
    AlSeqpConfig config;
    s32 temp_v0;

    config.maxVoices = 0x30;
    config.maxEvents = 0x40;
    config.maxChannels = 0x10;
    config.heap = (AlHeap *)&D_80150340;
    config.initOsc = 0;
    config.updateOsc = 0;
    config.stopOsc = 0;
    config.debugFlags = 0;
    temp_v0 = audioHeapAllocate(0, 0, &D_80150340, 1, 0x88);
    D_80150350 = temp_v0;
    seqPlayerInit(temp_v0, &config);
    D_80150354 = audioHeapAllocate(0, 0, &D_80150340, 1, 0x1C);
}

void audioInitSoundPlayer(void) {
    AlSndpConfig config;

    config.maxSounds = 32;
    config.maxEvents = 64;
    config.heap = (AlHeap *)&D_80150340;
    D_80150380 = audioHeapAllocate(0, 0, &D_80150340, 1, sizeof(ALSndPlayer));
    soundPlayerInit((void *)D_80150380, &config);
}
#include "span_1000/code_800e9538.h"
#include "game/cart_boot.h"

s32 audioLoadBanksAndSequenceBuffer(void) {
    s32 *ends, *starts;
    s32 track;
    u32 soundSize, musicSize;
    u32 maxSize, size;
    void *buffer;
    ALBankFile *soundBank, *musicBank;

    soundSize = (u32)audioBankEnd - (u32)&D_auto_B0215620;
    soundBank = (ALBankFile *)audioHeapAllocate(0, 0, &D_80150340, 1, soundSize);
    D_auto_80150388 = soundBank;
    cartDmaRead((s32)&D_auto_B0215620, (s32)soundBank, soundSize);
    bankFilePatch(D_auto_80150388, &D_auto_B0100000);
    D_auto_80150390 = (s32)((ALBankFile *)D_auto_80150388)->bankArray[0]->instArray[0];

    musicSize = (u32)&D_auto_B029A710 - (u32)&D_auto_B0298D60;
    musicBank = (ALBankFile *)audioHeapAllocate(0, 0, &D_80150340, 1, musicSize);
    D_auto_8015038C = musicBank;
    cartDmaRead((s32)&D_auto_B0298D60, (s32)musicBank, musicSize);
    bankFilePatch(D_auto_8015038C, &D_auto_B0217EC0);

    /* Each track ends at the next entry in the sequence table. */
    maxSize = 0;
    ends = D_auto_80125718;
    starts = (s32 *)((u32)D_auto_80125718 - sizeof(s32));
    for (track = 0; track < 19; track++) {
        size = ends[track] - starts[track];
        if (size < maxSize) {
            size = maxSize;
        }
        maxSize = size;
    }
    buffer = (void *)audioHeapAllocate(0, 0, &D_80150340, 1, maxSize);
    D_auto_80150384 = buffer;
    return (s32)buffer;
}

s32 audioInitBlockPool(void) {
    typedef struct AudioBlock {
        ListNode link;
        s32 address;
        u32 lastFrame;
        s32 buffer;
    } AudioBlock;
    s32 *head = &D_8015039C;
    AudioBlock *curr, *next;
    u32 i = 0;
    s32 result, size = 0xA00;
    s32 offset;

    /* The mapped head is the second word of the first block. */
    curr = (AudioBlock *)((u32)head - sizeof(s32));
    next = curr + 1;
    offset = 0;
    *head = 0;
    D_80150398 = 0;
    do {
        audioLinkNode(&next->link, &curr->link);
        *(s32 *)(D_801503A8 + offset) = audioHeapAllocate(0, 0, &D_80150340, 1, size);
        curr++;
        next++;
        offset += sizeof(AudioBlock);
        i++;
    } while (i < 79);
    result = audioHeapAllocate(0, 0, &D_80150340, 1, 0xA00);
    *(s32 *)(D_801503A8 + i * sizeof(AudioBlock)) = result;
    D_80152F80 = 0;
    return result;
}

void audioAllocateFrames(void) {
    AudioFrameInfo *frame;
    u32 i;

    for (i = 0; i < 2; i++) {
        D_80152EF0[i] = (u64 *)audioHeapAllocate(0, 0, &D_80150340, 1, 0x8000);
    }
    for (i = 0; i < 3; i++) {
        frame = (AudioFrameInfo *)audioHeapAllocate(0, 0, &D_80150340, 1, 0x50);
        D_801B4A48[i] = frame;
        frame->message.type = 2;
        D_801B4A48[i]->message.frame = D_801B4A48[i];
        D_801B4A48[i]->outputBuffer = (s16 *)audioHeapAllocate(0, 0, &D_80150340, 1, D_auto_80152EF8 * 4);
    }
}

void audioDrainQueues(void) {
    while (osRecvMesg((OSMesgQueue *)&D_801B4A28, NULL, OS_MESG_NOBLOCK) == 0) {
    }
    while (osRecvMesg((OSMesgQueue *)&D_80152F90, NULL, OS_MESG_NOBLOCK) == 0) {
    }
    while (osRecvMesg((OSMesgQueue *)&D_801529D8, NULL, OS_MESG_NOBLOCK) == 0) {
    }
}
