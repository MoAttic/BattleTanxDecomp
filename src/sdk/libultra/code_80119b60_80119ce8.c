#include "include_asm.h"

#include "shared/bt_span_1000_code_80119b60.h"
#include <ultra64.h>
#include "shared/bt_span_1000_code_8008b1f0.h"

              /* size 0x0 */

void effectHandlerEmptyA(void) {

}

s32 effectTimeRemaining(EffectKind15 *arg0, s32 arg1) {
    s32 temp_v1;
    temp_v1 = arg0->deadline - arg1;
    if (temp_v1 >= 0) {
        return temp_v1;
    }
    return 0x3E8;
}

