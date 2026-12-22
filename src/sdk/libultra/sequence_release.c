#include "sdk/sequence_release.h"
#include "sdk/voice_lists.h"
#include "sdk/libultra.h"
#include "sdk/sequence_find_voice.h"
#include "sdk/sequence_allocate_voice.h"
#include "sdk/sequence_stop_oscillator.h"
#include "sdk/sequence_gain.h"
#include "sdk/sequence_release_check.h"
#include "sdk/sequence_next_event.h"
#include "game/mapped_calls.h"
#include "game/sys_8011c210.h"

void sequenceReleaseVoice(ALSeqPlayer *player, AlVoice *voice, s32 delta) {
    AlEvent event;
    s32 reserved;
    AlVoiceState *state = voice->clientPrivate;
    AlEventListItem *item, *next;

    if (!state->envPhase) {
        for (item = (AlEventListItem *)player->evtq.allocList.next; item; item = next) {
            next = (AlEventListItem *)item->node.next;
            if (item->evt.type == 6 && item->evt.msg.vol.voice == voice) {
                if (next) {
                    next->delta += item->delta;
                }
                audioUnlinkNode((struct ListNode *)&item->node);
                audioLinkNode((struct ListNode *)&item->node, (struct ListNode *)&player->evtq.freeList);
            }
        }
    }
    state->velocity = 0;
    state->envPhase = 3;
    state->envGain = 0;
    state->envEndTime = player->curTime + delta;
    audioSetPriority(player->drvr, (AudioParameter *)voice, 0);
    audioScheduleVolume((struct AudioClock *)player->drvr, (struct AudioParameter *)voice, 0, delta);
    event.type = 5;
    event.msg.note.voice = voice;
    audioPostEvent((u8 *)&player->evtq, &event.type, delta);
}
