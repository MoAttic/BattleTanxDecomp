#include "include_asm.h"
#include "shared/bt_ai_team.h"

#include "shared/bt_span_1000_code_800e5328.h"
#include <ultra64.h>

/* aiOpCopyValue20ToPlayer -- stores the context's float at 0x20, as an unsigned integer, into its player's word at 0x14C, and returns -1. */
int aiOpCopyValue20ToPlayer(AiUnitContext *context) {
    context->player->playIndex = (u32) context->params[0];
    return -1;
}

