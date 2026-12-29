#include "game/unit_actions.h"
#include "include_asm.h"

#include "game/object_calls.h"
#include <ultra64.h>
#include "shared/bt_span_1000_code_80091a60.h"
#include "shared/bt_unit.h"
#include "shared/bt_unit.h"





/* blockClear -- clears a 0x3C-byte record reached through the first argument by
 * storing $zero into all fifteen words from 0x0 to 0x38. Every store is `sw`, so
 * every field is a 32-bit word; the cartridge writes them in the order 0,4,8,
 * 0x14,0x18,0x20,0xC,0x10,0x1C,0x2C,0x30,0x24,0x28,0x34,0x38, which is the order
 * kept here.
 */


void blockClear(Kinematics *motion) {
    s32 *words = (s32 *)motion;

    words[0] = 0;
    words[1] = 0;
    words[2] = 0;
    words[5] = 0;
    words[6] = 0;
    words[8] = 0;
    words[3] = 0;
    words[4] = 0;
    words[7] = 0;
    words[11] = 0;
    words[12] = 0;
    words[9] = 0;
    words[10] = 0;
    words[13] = 0;
    words[14] = 0;
}

