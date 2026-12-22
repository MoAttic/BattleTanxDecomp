#include "sdk/sequence_stop_oscillator.h"
#include "sdk/sequence_find_voice.h"
#include "sdk/sequence_allocate_voice.h"
#include "sdk/sequence_gain.h"
#include "sdk/sequence_release.h"
#include "sdk/sequence_release_check.h"
#include "sdk/sequence_next_event.h"
#include "sdk/voice_lists.h"
#include "sdk/libultra.h"

void sequenceStopOscillator(ALSeqPlayer *player, AlVoiceState *voice) {
    AlEventListItem *item, *next;
    s16 type;

    for (item = (AlEventListItem *)player->evtq.allocList.next; item; item = next) {
        type = item->evt.type;
        next = (AlEventListItem *)item->node.next;
        if ((type == 0x16 || type == 0x17) && item->evt.msg.osc.vs == voice) {
            player->stopOsc(item->evt.msg.osc.oscState);
            audioUnlinkNode((struct ListNode *)item);
            if (next) {
                next->delta += item->delta;
            }
            audioLinkNode((struct ListNode *)item, (struct ListNode *)&player->evtq.freeList);
            if (type == 0x16) {
                voice->flags &= 0xFE;
            } else {
                voice->flags &= 0xFD;
            }
            if (!voice->flags) {
                break;
            }
        }
    }
}
