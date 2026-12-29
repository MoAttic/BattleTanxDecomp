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

#ifdef NON_MATCHING
#include "game/mapped_calls.h"
#include "game/mapped_data.h"
s32 soundPlayEffectSlot(s32 arg0, s32 arg1) {
    s16 *var_s2;
    s16 var_s0;
    s16 var_s3;
    s32 temp_s1;
    s32 var_v0;
    u16 var_a1;

    temp_s1 = arg0 * 4;
    var_s3 = soundAllocateSlot(D_80150380, (*(s32 *)((u8 *)((temp_s1 + D_auto_80150390)) + 0x10)));
    var_s0 = 0;
    if (var_s3 == -1) {
        var_s2 = D_801B4A58;
loop_2:
        if (*var_s2 == 0) {
            var_s0 += 1;
            goto block_9;
        }
        soundPlayerSelectSlot(D_80150380, var_s0);
        if (slotTableCurrentValue28(D_80150380) != 0) {
            var_s0 += 1;
block_9:
            var_s2 += 1;
            if (var_s0 < 0x20) {
                goto loop_2;
            }
        } else {
            slotReleaseIfIdle(D_80150380, var_s0);
            var_s3 = soundAllocateSlot(D_80150380, (*(s32 *)((u8 *)((temp_s1 + D_auto_80150390)) + 0x10)));
        }
        var_v0 = var_s3 << 0x10;
        if (var_s3 != -1) {
            goto block_11;
        }
    } else {
block_11:
        D_801B4A58[var_s3] = 0;
        soundPlayerSelectSlot(D_80150380, var_s3);
        slotTableSetValue(D_80150380, var_s3, (arg1 + 5) & 0xFF);
        var_a1 = D_80125774;
        if ((u32) arg0 >= 0x2BU) {
            var_a1 = (var_a1 * 6) / 5;
        }
        soundPostVolume(D_80150380, (s16) var_a1);
        soundPostType00IfIdle(D_80150380);
        var_v0 = var_s3 << 0x10;
    }
    return var_v0 >> 0x10;
}
#else
INCLUDE_ASM("span_1000", soundPlayEffectSlot);
#endif
