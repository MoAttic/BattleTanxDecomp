#include "sdk/audio_filters.h"

/** The volume of the sequence player. */
s32 sequenceGetDivision(ALSeqPlayer *player) {
    return player->vol;
}
