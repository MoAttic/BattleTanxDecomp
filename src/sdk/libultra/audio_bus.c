#include "sdk/audio_bus.h"
#include "sdk/voice_commands.h"
#include "sdk/filter_coefficients.h"

FilterState *audioBusInitFilter(AudioBusOwner *owner, s16 index, void *config, void *heap) {
    filterDelayLineInit(&owner->buses[index].filter, config, heap);
    filterSetInput(&owner->buses[index].filter, 1, &owner->buses[index]);
    audioBufferListAppend(owner->list, 2, &owner->buses[index].filter);
    return &owner->buses[index].filter;
}
