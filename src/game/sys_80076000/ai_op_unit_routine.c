#include "include_asm.h"

#include "game/sys_80076000.h"
#include <ultra64.h>

s32 aiOpRunUnitRoutine(struct AiUnitContext *arg0) {
    aiUnitRunPathStep(arg0->unit);
    return -1;
}

