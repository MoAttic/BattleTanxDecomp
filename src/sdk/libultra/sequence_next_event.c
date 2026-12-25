#include "sdk/sequence_player_init.h"
#include "game/mapped_calls.h"
#include "game/sys_8011c210.h"
#include "shared/bt_callback_state.h"

void sequencePostNextEvent(ALSeqPlayer *player) {
    AlEvent event;
    s32 delta;
    AlSeq *sequence = player->target;

    if (player->state == 1 && sequence) {
        if (sequencePeekDelta(sequence, &delta)) {
            if (player->loopCount && sequenceGetTicks((s32)sequence) + delta >= player->loopEnd->curTicks) {
                sequenceRestorePosition(sequence, player->loopStart);
                if (player->loopCount != -1) {
                    player->loopCount--;
                }
            }
            event.type = 0;
            audioPostEvent((u8 *)&player->evtq, &event.type, player->uspt * delta);
        }
    }
}
