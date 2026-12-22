#include "include_asm.h"

#include "shared/bt_span_1000_code_8011bd50.h"
#include "sdk/device_state.h"
#include "shared/audio_callbacks.h"
#include "shared/bt_span_1000_code_80091a60.h"
#include "shared/bt_common_types_d507c48987bb.h"
/* __osSiRelAccess -- a wrapper that takes no arguments and calls osSendMesg with
 * the address of D_803C75C8 and two zeros. The lui/addiu pair builds the address of
 * the global rather than loading from it, so the first argument is a pointer to that
 * object; $a1 and $a2 are cleared with `or $zero, $zero`, so the other two arguments
 * are integer zeros.
 */

void __osSiRelAccess(void) {
    osSendMesg(&D_803C75C8, NULL, OS_MESG_NOBLOCK);
}

