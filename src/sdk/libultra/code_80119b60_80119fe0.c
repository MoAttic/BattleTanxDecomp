#include "sdk/audio_calls.h"
#include "include_asm.h"

#ifdef NON_MATCHING
#include "ultra64.h"
#include "game/sys_80076000.h"
#include "game/mapped_calls.h"
#include "game/mapped_data.h"
#include "span_1000/code_800e9538.h"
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
    AlTempoEvent *tempo = &((AlEvent *)arg0)->msg.tempo;
    ALSeqPlayer *arg1Record = arg1;
    AlSeq *temp_a2;

    if ((tempo->status == 0xFF) && (tempo->type == 0x51)) {
        temp_a2 = arg1Record->target;
        if (temp_a2 != NULL) {
            arg1Record->uspt = (s32) ((f32) ((tempo->byte1 << 0x10) | (tempo->byte2 << 8) | tempo->byte3) * temp_a2->qnpt);
            return;
        }
        arg1Record->uspt = 0x1E8;
    }
}
#else
INCLUDE_ASM("span_1000", sequenceHandleTempoEvent);
#endif
