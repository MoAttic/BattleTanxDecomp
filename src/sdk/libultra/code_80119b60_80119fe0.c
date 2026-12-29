#include "sdk/audio_calls.h"
#include "include_asm.h"

#ifdef NON_MATCHING
#include "ultra64.h"
#include "game/sys_80076000.h"
#include "game/mapped_calls.h"
#include "game/mapped_data.h"
#include "shared/bt_callback_state.h"
#include "game/sys_8011c210.h"
#include <ultra64.h>

/**
 * Apply a tempo meta event to a sequence player.
 *
 * @behavior When the event is a tempo meta event (0xFF 0x51), read its three tempo bytes and set the microseconds per
 * tick from them and the tick scale of the player. Without a scale, set the default of 0x1E8.
 */
void sequenceHandleTempoEvent(void *arg0, void *arg1) {
    AlEvent *event = arg0;
    ALSeqPlayer *player = arg1;
    AlTempoEvent *change = &event->msg.tempo;
    s32 tempo;
    f32 rate;

    if (event->msg.tempo.status == 0xFF && event->msg.tempo.type == 0x51) {
        tempo = (change->byte1 << 16) | (change->byte2 << 8) | (change->byte3 << 0);
        rate = (f32)tempo;
        if (player->target) {
            player->uspt = (s32)(rate * player->target->qnpt);
        } else {
            player->uspt = 488;
        }
    }
}
#else
INCLUDE_ASM("span_1000", sequenceHandleTempoEvent);
#endif
