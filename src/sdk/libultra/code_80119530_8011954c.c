#include "include_asm.h"

#include "shared/bt_callback_state.h"
#include <ultra64.h>
#include <PR/abi.h>
#include "shared/bt_callback_state.h"
#include "sdk/libultra.h"








/* Copies three fields out of the source record into the destination: two
   words and one signed halfword. The lw/sw pair fixed the words as 32-bit
   and the lh/sh pair fixed the halfword as a signed short. */




void sequenceRestorePosition(AlSeq *dst, AlSeqMarker *src) {
    dst->curPtr = src->curPtr;
    dst->lastStatus = src->lastStatus;
    dst->lastTicks = src->lastTicks;
}

              /* size 0x0 */

s32 sequenceGetTicks(s32 arg0) {
    return ((CallbackValue *)arg0)->value;
}
