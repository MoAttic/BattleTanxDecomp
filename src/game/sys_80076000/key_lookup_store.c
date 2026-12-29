#include "include_asm.h"

#include <ultra64.h>
#include "game/sys_80076000.h"
void keyLookupThenStore(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 key)
{
    s32 startX;
    s32 startDepth;
    s32 endX;
    s32 endDepth;
    if (sceneClipEdgeToView(arg0, arg1, arg2, arg3, key, &startX, &startDepth, &endX, &endDepth) != 0) {
        depthSamplesWriteRect(startX, startDepth, endX, endDepth, arg4, arg5, key);
    }
}

