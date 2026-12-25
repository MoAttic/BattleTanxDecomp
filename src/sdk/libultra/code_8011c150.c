#include "include_asm.h"

#include <ultra64.h>
#include "sdk/libultra.h"
#include "sdk/os_calls.h"

void audioSynthDriverDetach(s32 arg0) {
    if (audioSynthDriver != 0) {
        slotClearD6D0(arg0);
        audioSynthDriver = 0;
    }
}

void audioSynthDriverAttach(s32 arg0, s32 arg1) {
    if (audioSynthDriver == 0) {
        audioSynthDriver = arg0;
        synthDriverInitClient(arg0, arg1);
    }
}

