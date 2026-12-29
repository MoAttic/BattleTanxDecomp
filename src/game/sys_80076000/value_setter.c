#include "game/unit_actions.h"
#include "include_asm.h"

#include "shared/bt_span_1000_code_800a27d0.h"
#include <ultra64.h>
#include "span_1000/code_800a27d0.h"
#include "shared/bt_player.h"




/* valueSetter800A42BC -- writes the word at 0x010.
 *
 * The write half of the pair whose read half is callbackWordValueGet, twelve bytes earlier. The store
 * sits in the return's delay slot, so the function is two words with no body ahead of it.
 */



void valueSetter800A42BC(struct PlayerRecord *self, int value) {
    self->state = value;
}

