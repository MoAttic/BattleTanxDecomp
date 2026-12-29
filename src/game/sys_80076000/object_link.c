#include "include_asm.h"

#include "shared/bt_span_1000_code_800e3bc0.h"
#include <ultra64.h>
#include "span_1000/code_800e21e4.h"

#include "shared/bt_unit.h"




/* objectSetLinkIfEmpty -- records a one-shot value on an object: it stores the argument at 0x34C and clears
 * the byte at 0x358, but only the first time, leaving an already-set 0x34C alone. The sw fixes 0x34C
 * as a word and the sb fixes 0x358 as a single byte. First landing from the cartridge's addu-move
 * region, so its 28 bytes move from not-ruled-out to shown reachable.
 */


void objectSetLinkIfEmpty(CombatUnit *obj, void *value) {
    void *cur;

    cur = obj->tracked;
    if (cur == 0) {
        obj->tracked = value;
        obj->tracking = 0;
    }
}

