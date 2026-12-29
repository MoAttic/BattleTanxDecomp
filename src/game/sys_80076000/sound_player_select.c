#include "include_asm.h"

#include <ultra64.h>
#include "game/sys_80076000.h"
#include "game/sys_8011c210.h"
#include "span_1000/code_8007963c.h"
s32 soundPlayerSelectAndCheck(s16 value)
{
    soundPlayerSelectSlot(D_80150380, value);
    return slotTableCurrentValue28(D_80150380) != 0;
}

#include "game/mapped_calls.h"
#include "game/mapped_data.h"

/**
 * Play a sound effect. When all slots are taken, the first idle one is freed for it.
 * @param arg0 the number of the sound
 * @param arg1 the priority
 * @return the slot that plays it, or -1
 */
s32 soundPlayEffectSlot(s32 arg0, s32 arg1) {
    s16 slot;
    s32 i;
    u16 volume;

    slot = soundAllocateSlot(D_80150380, *(s32 *)(arg0 * 4 + D_auto_80150390 + 0x10));
    if (slot == -1) {
        for (i = 0; i < 32; i++) {
            if (D_801B4A58[i] != 0) {
                soundPlayerSelectSlot(D_80150380, (s16)i);
                if (slotTableCurrentValue28(D_80150380) == 0) {
                    slotReleaseIfIdle(D_80150380, (s16)i);
                    slot = soundAllocateSlot(D_80150380, *(s32 *)(arg0 * 4 + D_auto_80150390 + 0x10));
                    break;
                }
            }
        }
    }
    if (slot != -1) {
        D_801B4A58[slot] = 0;
        soundPlayerSelectSlot(D_80150380, slot);
        slotTableSetValue(D_80150380, slot, (u8)(arg1 + 5));
        volume = D_80125774;
        if ((u32)arg0 >= 43) {
            volume = (u32)(volume * 6) / 5;
        }
        soundPostVolume(D_80150380, volume);
        soundPostType00IfIdle(D_80150380);
    }
    return slot;
}
