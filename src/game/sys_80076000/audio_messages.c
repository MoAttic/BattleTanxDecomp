#include "include_asm.h"

#include "shared/audio_callbacks.h"
#include "shared/bt_span_1000_code_80091a60.h"
#include "shared/bt_common_types_d507c48987bb.h"
#include <ultra64.h>
#include "game/sys_80076000.h"

int audioSendStartMessage(void) {
    osSendMesg(&D_80152F90, 1, 0);
    return D_80125764;
}

int audioSendReplyMessage(void) {
    osSendMesg(&D_801B4A28, D_80152A10, 1);
    D_80125764 = 0;
}

