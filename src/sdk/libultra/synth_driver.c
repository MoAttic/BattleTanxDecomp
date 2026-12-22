#include "sdk/audio_setup.h"
#include "sdk/voice_commands.h"
#include "include_asm.h"

#include "shared/bt_span_1000_code_8011dc00.h"

void noopStub8011DD40(void) {
}

#ifdef NON_MATCHING
#include "game/mapped_data.h"
#include "game/sys_80076000.h"
#include "sdk/libultra.h"
#include "sdk/audio_data.h"
#include "sdk/voice_lists.h"

typedef struct SynthClient {
    struct SynthClient *next;
    void *previous;
    s32 (*handler)(struct SynthClient *);
    void *data;
    s32 deadline;
} SynthClient;

typedef struct SynthDriver {
    SynthClient *clients;
    u8 reserved04[0x18];
    s32 deadline, current;
    s32 (*sourceInit)(void *);
    u8 reserved28[0x10];
    AudioSource *output;
    s32 voices, channels, rate, blockSize;
} SynthDriver;

u64 *synthDriverBuildFrame(u64 *commandList, s32 *commandCount, u32 outputBuffer, s16 samples) {
    SynthDriver *driver = (SynthDriver *)audioSynthDriver;
    SynthClient *client, *next;
    AudioSource *output;
    Acmd *cmd = (Acmd *)commandList;
    s32 remaining = samples;
    s32 delta, duration, count;
    s16 offset = 0;

    if (!driver->clients) {
        *commandCount = 0;
        return commandList;
    }
    for (;;) {
        delta = 0x7FFFFFFF;
        next = driver->clients;
        for (client = driver->clients; client; client = client->next) {
            if (client->deadline - driver->current < delta) {
                next = client;
                delta = client->deadline - driver->current;
            }
        }
        driver->deadline = next->deadline & ~15;
        if (delta >= remaining) {
            break;
        }
        duration = next->handler(next);
        next->deadline += (s32)(f32)(((f32)duration * driver->rate) / D_80075DA8 + 0.5);
    }
    while (remaining > 0) {
        count = remaining < driver->blockSize ? remaining : driver->blockSize;
        aSegment(cmd++, 0, 0);
        output = driver->output;
        output->setParameter(output, 6, (void *)outputBuffer);
        cmd = output->pull(output, (s32)&offset, count, driver->current, cmd);
        remaining -= count;
        outputBuffer += count * 4;
        driver->current += count;
    }
    *commandCount = (u64 *)cmd - commandList;
    audioReclaimLameList(driver);
    return (u64 *)cmd;
}

s32 *audioHeapAllocate(s32, s32, s32, s32, s32);
s32 callbackSetupMixSources(s32 *, s32 *, s32);
s32 callbackSetupAuxPull(s32 *, s32 *, s32);
s32 callbackSetupSource4(s32 *, s32);
s32 callbackSourceCommand(s32 *, s32, s32 *);
s32 adpcmDecoderSetParameter(s32 *, s32, s32);

/**
 * Set up the synth driver for a client configuration.
 *
 * @behavior Clear the driver lists, copy the voice count, rate and callbacks from the configuration, allocate the
 * mix and aux sources from the heap and build one source chain for each voice.
 */
void synthDriverInitClient(void *arg0, void *arg1) {
    void *sp48;
    s32 *sp5C;
    s32 *temp_v0;
    s32 *temp_v0_2;
    s32 *temp_v0_3;
    s32 *var_s0;
    s32 *var_s1;
    s32 *var_s2;
    s32 *var_s3;
    s32 *var_v1;
    s32 temp_s7;
    s32 var_s4;

    temp_s7 = (*(s32 *)((u8 *)(arg1) + 0x14));
    (*(s32 *)((u8 *)(arg0) + 0)) = 0;
    (*(s32 *)((u8 *)(arg0) + 0x20)) = 0;
    (*(s32 *)((u8 *)(arg0) + 0x1C)) = 0;
    (*(s32 *)((u8 *)(arg0) + 0x3C)) = (s32) (*(s32 *)((u8 *)(arg1) + 4));
    (*(s32 *)((u8 *)(arg0) + 0x48)) = 0xA0;
    (*(s32 *)((u8 *)(arg0) + 0x44)) = (s32) (*(s32 *)((u8 *)(arg1) + 0x18));
    (*(s32 *)((u8 *)(arg0) + 0x24)) = (s32) (*(s32 *)((u8 *)(arg1) + 0x10));
    temp_v0 = audioHeapAllocate(0, 0, temp_s7, 1, 0x1C);
    sp5C = temp_v0;
    audioCallbackRecordInit((void *)temp_v0);
    (*(s32 **)((u8 *)(arg0) + 0x38)) = sp5C;
    (*(s32 **)((u8 *)(arg0) + 0x34)) = audioHeapAllocate(0, 0, temp_s7, 1, 0x4C);
    (*(s32 *)((u8 *)(arg0) + 0x40)) = 1;
    callbackSetupAuxPull((*(s32 **)((u8 *)(arg0) + 0x34)), audioHeapAllocate(0, 0, temp_s7, (*(s32 *)((u8 *)(arg1) + 4)), 4), (*(s32 *)((u8 *)(arg1) + 4)));
    (*(s32 **)((u8 *)(arg0) + 0x30)) = audioHeapAllocate(0, 0, temp_s7, 1, 0x20);
    callbackSetupMixSources((*(s32 **)((u8 *)(arg0) + 0x30)), audioHeapAllocate(0, 0, temp_s7, (*(s32 *)((u8 *)(arg1) + 4)), 4), (*(s32 *)((u8 *)(arg1) + 4)));
    if ((*(u8 *)((u8 *)(arg1) + 0x1C)) != 0) {
        audioBusInitFilter(arg0, 0, arg1, temp_s7);
    } else {
        audioBufferListAppend((*(s32 **)((u8 *)(arg0) + 0x30)), 2, (*(s32 **)((u8 *)(arg0) + 0x34)));
    }
    (*(s32 *)((u8 *)(arg0) + 4)) = 0;
    (*(s32 *)((u8 *)(arg0) + 8)) = 0;
    (*(s32 *)((u8 *)(arg0) + 0x14)) = 0;
    (*(s32 *)((u8 *)(arg0) + 0x18)) = 0;
    (*(s32 *)((u8 *)(arg0) + 0xC)) = 0;
    (*(s32 *)((u8 *)(arg0) + 0x10)) = 0;
    temp_v0_2 = audioHeapAllocate(0, 0, temp_s7, (*(s32 *)((u8 *)(arg1) + 4)), 0xDC);
    var_s4 = 0;
    var_s0 = temp_v0_2;
    if ((*(s32 *)((u8 *)(arg1) + 4)) > 0) {
        var_s1 = temp_v0_2 + 0x8C / sizeof(s32);
        var_s2 = temp_v0_2 + 0x58 / sizeof(s32);
        var_s3 = temp_v0_2 + 0x10 / sizeof(s32);
        sp48 = arg0 + 4;
        do {
            audioLinkNode(var_s0, sp48);
            (*(s32 *)((u8 *)(var_s0) + 8)) = 0;
            callbackSetupSource0((void *)var_s3, ((SynthDriver *)arg0)->sourceInit, temp_s7);
            adpcmDecoderSetParameter(var_s3, 1, 0);
            callbackSetupResampler((void *)var_s2, temp_s7);
            resamplerSetParameter(var_s2, 1, var_s3);
            callbackSetupSource4(var_s1, temp_s7);
            callbackSourceCommand(var_s1, 1, var_s2);
            audioAuxAddSource((*(s32 **)((u8 *)(arg0) + 0x34)), 2, var_s1);
            (*(s32 **)((u8 *)(var_s0) + 0xC)) = (s32 *) (var_s0 + 0x8C / sizeof(s32));
            var_s4 += 1;
            var_s0 += 0xDC / sizeof(s32);
            var_s1 += 0xDC / sizeof(s32);
            var_s2 += 0xDC / sizeof(s32);
            var_s3 += 0xDC / sizeof(s32);
        } while (var_s4 < (*(s32 *)((u8 *)(arg1) + 4)));
        var_s4 = 0;
    }
    filterSetParameter(sp5C, 1, (*(s32 **)((u8 *)(arg0) + 0x30)));
    temp_v0_3 = audioHeapAllocate(0, 0, temp_s7, (*(s32 *)((u8 *)(arg1) + 8)), 0x1C);
    (*(s32 **)((u8 *)(arg0) + 0x2C)) = NULL;
    var_v1 = temp_v0_3;
    if ((*(s32 *)((u8 *)(arg1) + 8)) > 0) {
        do {
            var_s4 += 1;
            *var_v1 = (*(s32 **)((u8 *)(arg0) + 0x2C));
            (*(s32 **)((u8 *)(arg0) + 0x2C)) = var_v1;
            var_v1 += 0x1C / sizeof(s32);
        } while (var_s4 < (*(s32 *)((u8 *)(arg1) + 8)));
    }
    (*(s32 *)((u8 *)(arg0) + 0x28)) = temp_s7;
}
#else
INCLUDE_ASM("span_1000", synthDriverBuildFrame);
INCLUDE_ASM("span_1000", synthDriverInitClient);
#endif
