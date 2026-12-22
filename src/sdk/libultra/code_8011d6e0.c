#include "sdk/audio_calls.h"
#include "ultra64.h"
#include "game/sys_80076000.h"
#include "game/mapped_calls.h"
#include "game/mapped_data.h"
#include "span_1000/code_800e9538.h"

/* The filter of a driver voice reaches its update handler at word 2. */
typedef struct VoiceFilterHandler {
    u8 reserved00[8];
    void (*update)();
} VoiceFilterHandler;

/**
 * Release the driver voice of a voice.
 *
 * @behavior When the voice owns a driver voice, either queue a fade update on its filter or, for an idle driver
 * voice, move it to the retired list. Then clear the link from the voice to the driver voice.
 */
void audioVoiceRelease(void *arg0, void *arg1) {
    void *temp_a0;
    void *temp_a2;
    void *temp_v0;

    temp_a2 = (*(void **)((u8 *)(arg1) + 8));
    if (temp_a2 != NULL) {
        if ((*(s32 *)((u8 *)(temp_a2) + 0xD8)) != 0) {
            temp_v0 = audioAllocateUpdate();
            if (temp_v0 != NULL) {
                (*(s32 *)((u8 *)(temp_v0) + 4)) = (s32) ((*(s32 *)((u8 *)((*(void **)((u8 *)(arg1) + 8))) + 0xD8)) + (*(s32 *)((u8 *)(arg0) + 0x1C)));
                (*(s16 *)((u8 *)(temp_v0) + 8)) = 0;
                (*(void **)((u8 *)(temp_v0) + 0xC)) = (void *) (*(void **)((u8 *)(arg1) + 8));
                temp_a0 = (*(void **)((u8 *)((*(void **)((u8 *)(arg1) + 8))) + 0xC));
                ((VoiceFilterHandler *)temp_a0)->update(temp_a0, 3, temp_v0, arg1);
                goto block_5;
            }
        } else {
            audioVoiceMoveToLameList(arg0, temp_a2);
block_5:
            (*(void **)((u8 *)(arg1) + 8)) = NULL;
        }
    }
}
