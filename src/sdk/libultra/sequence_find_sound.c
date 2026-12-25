#include "ultra64.h"
#include "sdk/sequence_player_init.h"

ALSound *sequenceFindSound(ALSeqPlayer *player, u8 key, u8 velocity, u8 channel) {
    ALInstrument *instrument = player->chanState[channel].instrument;
    s32 low = 1;
    s32 high = instrument->soundCount;
    s32 mid;
    ALKeyMap *range;

    while (low <= high) {
        mid = (low + high) / 2;
        range = instrument->soundArray[mid - 1]->keyMap;
        if (key >= range->keyMin && key <= range->keyMax &&
            velocity >= range->velocityMin && velocity <= range->velocityMax) {
            return instrument->soundArray[mid - 1];
        }
        if (key < range->keyMin || (velocity < range->velocityMin && key <= range->keyMax)) {
            high = mid - 1;
        } else {
            low = mid + 1;
        }
    }
    return 0;
}
