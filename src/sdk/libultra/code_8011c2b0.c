#include "game/sys_8011c210.h"

void slotReleaseIfIdle(ALSndPlayer *bank, s16 index) {
    Slot *channels = bank->sndState;

    if (!(channels + index)->state) {
        channels[index].sound = NULL;
        if (bank->target == index) {
            bank->target = -1;
        }
    }
}
