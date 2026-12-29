#include "game/unit_actions.h"
#include "include_asm.h"

#include <PR/abi.h>
#include <ultra64.h>
#include "shared/bt_span_1000_code_800a27d0.h"
#include "span_1000/code_800a27d0.h"
#include "shared/bt_player.h"



              /* size 0x0 */

s32 countdownIsActive(struct PlayerRecord *arg0) {
    return arg0->unitsToSpawn != 0;
}




/* countdownTick -- the first function in this cartridge matched byte for byte.
 *
 * A saturating countdown on one field: decrement it, but never below zero. The field sits at
 * 0x208 in whatever the caller passes, and it is signed -- the cartridge tests it with `blez`,
 * which is the signed comparison.
 *
 * The struct is a placeholder. Only the one field at 0x208 is known, from this function alone;
 * everything ahead of it is padding until a caller gives it a shape. The name follows the same
 * rule: it is the address, because nothing yet says what this counter counts.
 *
 * Written to compile under the IDO described in docs/toolchain.md at -O2; see that file for the
 * byte check, and `tools/ido/verify-function.sh countdownTick` to rerun it.
 */



void countdownTick(struct PlayerRecord *self) {
    int remaining = self->unitsToSpawn;

    if (remaining > 0) {
        remaining--;
        self->unitsToSpawn = remaining;
    }
}

