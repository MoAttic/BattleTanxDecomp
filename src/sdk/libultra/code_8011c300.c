#include "include_asm.h"

#include <ultra64.h>
#include "game/sys_8011c210.h"

int slotTableCurrentValue28(ALSndPlayer *owner) {
    Slot *slots;

    slots = owner->sndState;
    return (owner->target + slots)->state;
}

