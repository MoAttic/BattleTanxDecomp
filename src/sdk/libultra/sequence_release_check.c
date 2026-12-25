#include "sdk/sequence_player_init.h"
#include "sdk/voice_lists.h"
#include "sdk/libultra.h"
#include "sdk/sequence_player_init.h"

s32 sequenceCheckRelease(ALSeqPlayer *player, AlVoice *voice, s32 delta) {
    AlEventListItem *item, *next;
    s32 deltaTime;
    s32 time = 0;
    u8 release = 1;

    for (item = (AlEventListItem *)player->evtq.allocList.next; item; item = next) {
        next = (AlEventListItem *)item->node.next;
        deltaTime = item->delta;
        time += deltaTime;
        if (item->evt.type == 5 && item->evt.msg.note.voice == voice) {
            if (delta < time) {
                if (next) {
                    next->delta += deltaTime;
                }
                audioUnlinkNode((struct ListNode *)&item->node);
                audioLinkNode((struct ListNode *)&item->node, (struct ListNode *)&player->evtq.freeList);
            } else {
                release = 0;
            }
            break;
        }
    }
    return release;
}
