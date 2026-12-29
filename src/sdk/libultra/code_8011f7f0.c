#include "include_asm.h"

#include "shared/bt_span_1000_code_8011f7f0.h"
#include <ultra64.h>
#include "game/sys_8011c210.h"




/* callbackRecordSetup -- fills six fields of the record it is handed from three of its arguments and zero.
 * The store widths in the cartridge fix the types: four words at 0x0, 0x4, 0x8 and 0x10, and two
 * halfwords at 0xC and 0xE. The first word and both halfwords take $zero; the other three take the
 * second, third and fourth arguments in order.
 */


void callbackRecordSetup(AudioFilter *arg0, int (*arg1)(), int (*arg2)(), int arg3) {
    arg0->input = 0;
    arg0->pull = arg1;
    arg0->setParameter = arg2;
    arg0->inputOffset = 0;
    arg0->outputOffset = 0;
    arg0->type = arg3;
}

