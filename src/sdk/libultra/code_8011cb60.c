#include "game/sys_8011c210.h"

void slotTableSetValue(ALSndPlayer *bank, s16 index, u8 value) {
    Slot *slots = bank->sndState;

    slots[index].priority = value;
}
void soundPlayerSelectSlot(ALSndPlayer *bank, s16 value) {
    bank->target = value;
}
