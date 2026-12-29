#include "include_asm.h"

#include "game/object_calls.h"
#include <ultra64.h>
#include "shared/bt_span_1000_code_80091a60.h"
#include "shared/bt_unit.h"
#include "shared/bt_unit.h"

struct Unknown8009E39C;



/* memberGetter8009E39C -- the address of the member at 0x054.
 *
 * The same shape as playerGetCamera at a different offset in a different object: an addition on
 * the argument, returned, with nothing loaded.
 */



void *memberGetter8009E39C(CombatUnit *self) {
    return &self->matrix;
}

