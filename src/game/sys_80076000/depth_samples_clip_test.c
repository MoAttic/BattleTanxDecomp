#include "include_asm.h"

#include <ultra64.h>
#include "game/sys_80076000.h"
s32 lookupAndResolveEntry(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 key)
{
    s32 startX;
    s32 startDepth;
    s32 endX;
    s32 endDepth;
    if (sceneClipEdgeToView(arg0, arg1, arg2, arg3, key, &startX, &startDepth, &endX, &endDepth) != 0) {
        return depthSamplesTestSpan(startX, startDepth, endX, endDepth, arg4, key);
    }
    return 0;
}

#ifdef NON_MATCHING
#include "shared/bt_span_1000_code_8008011c.h"

s32 depthSamplesClipRectTest(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5) {
    s32 sp28;
    s32 sp2C;
    s32 sp30;
    s32 sp34;
    s32 temp_f0;
    s32 temp_f4;
    s32 temp_v0_2;
    s32 var_a0;
    s32 var_a1;
    s32 var_a1_2;
    s32 var_a2;
    s32 var_a2_2;
    s32 var_a3;
    s32 var_v0;
    s32 var_v0_2;
    s32 var_v0_3;
    s32 var_v0_4;
    s32 var_v0_5;
    void *temp_v0;

    temp_v0 = &sceneGet()->views[arg5];
    temp_f4 = (s32) (*(f32 *)((u8 *)(temp_v0) + 0x24));
    temp_f0 = (s32) (*(f32 *)((u8 *)(temp_v0) + 0x20));
    if (temp_f4 < arg0) {
        if (temp_f0 < arg1) {
            var_v0_2 = 0;
            if (sceneClipEdgeToView(arg0, arg1, arg2, arg1, arg5, &sp28, &sp2C, &sp30, &sp34) != 0) {
                var_v0_2 = depthSamplesTestSpan(sp28, sp2C, sp30, sp34, arg4, arg5);
            }
            var_v0 = 1;
            if (var_v0_2 == 0) {
                var_a1 = arg1;
                var_a2 = arg0;
                goto block_6;
            }
            return var_v0;
        }
        var_a1_2 = arg1;
        if (arg3 < temp_f0) {
            var_v0_3 = 0;
            if (sceneClipEdgeToView(arg0, var_a1_2, arg0, arg3, arg5, &sp28, &sp2C, &sp30, &sp34) != 0) {
                var_v0_3 = depthSamplesTestSpan(sp28, sp2C, sp30, sp34, arg4, arg5);
            }
            var_v0 = 1;
            if (var_v0_3 == 0) {
                var_a0 = arg0;
                var_a1_2 = arg3;
                goto block_13;
            }
            return var_v0;
        }
        var_a0 = arg0;
        var_a2_2 = var_a0;
        var_a3 = arg3;
        goto block_15;
    }
    temp_v0_2 = temp_f0 < arg1;
    if (arg2 < temp_f4) {
        if (temp_v0_2 != 0) {
            var_v0_4 = 0;
            if (sceneClipEdgeToView(arg0, arg1, arg2, arg1, arg5, &sp28, &sp2C, &sp30, &sp34) != 0) {
                var_v0_4 = depthSamplesTestSpan(sp28, sp2C, sp30, sp34, arg4, arg5);
            }
            var_v0 = 1;
            if (var_v0_4 == 0) {
                var_a0 = arg2;
                var_a1_2 = arg1;
                var_a2_2 = var_a0;
                var_a3 = arg3;
                goto block_15;
            }
            return var_v0;
        }
        var_a0 = arg2;
        if (arg3 < temp_f0) {
            var_v0_5 = 0;
            if (sceneClipEdgeToView(var_a0, arg1, arg2, arg3, arg5, &sp28, &sp2C, &sp30, &sp34) != 0) {
                var_v0_5 = depthSamplesTestSpan(sp28, sp2C, sp30, sp34, arg4, arg5);
            }
            var_v0 = 1;
            if (var_v0_5 == 0) {
                var_a0 = arg2;
                var_a1_2 = arg3;
                var_a2_2 = arg0;
                goto block_14;
            }
            return var_v0;
        }
        var_a1_2 = arg1;
        var_a2_2 = var_a0;
        var_a3 = arg3;
        goto block_15;
    }
    var_a0 = arg0;
    if (temp_v0_2 != 0) {
        var_a1_2 = arg1;
block_13:
        var_a2_2 = arg2;
block_14:
        var_a3 = var_a1_2;
block_15:
        if (sceneClipEdgeToView(var_a0, var_a1_2, var_a2_2, var_a3, arg5, &sp28, &sp2C, &sp30, &sp34) == 0) {
            return 0;
        }
        goto block_7;
    }
    var_a1 = arg3;
    if (arg3 < temp_f0) {
        var_a2 = arg2;
block_6:
        var_v0 = 0;
        if (sceneClipEdgeToView(arg0, var_a1, var_a2, arg3, arg5, &sp28, &sp2C, &sp30, &sp34) != 0) {
block_7:
            return depthSamplesTestSpan(sp28, sp2C, sp30, sp34, arg4, arg5);
        }
        return var_v0;
    }
    var_v0 = 1;
    return var_v0;
}

#include "shared/bt_span_1000_code_8008011c.h"

s32 depthSamplesClipRectTestFlipped(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6, s32 arg7) {
    s32 sp28;
    s32 sp2C;
    s32 sp30;
    s32 sp34;
    s32 temp_f0;
    s32 temp_f4;
    s32 temp_v0_2;
    s32 temp_v0_3;
    s32 temp_v0_4;
    s32 temp_v0_5;
    s32 temp_v0_6;
    s32 temp_v1;
    s32 temp_v1_2;
    s32 temp_v1_3;
    s32 temp_v1_4;
    s32 var_a0;
    s32 var_a1;
    s32 var_a1_2;
    s32 var_a2;
    s32 var_a2_2;
    s32 var_a3;
    s32 var_v0;
    s32 var_v0_2;
    s32 var_v0_3;
    s32 var_v0_4;
    s32 var_v0_5;
    void *temp_v0;

    temp_v0 = &sceneGet()->views[arg5];
    temp_f4 = (s32) (*(f32 *)((u8 *)(temp_v0) + 0x24));
    temp_f0 = (s32) (*(f32 *)((u8 *)(temp_v0) + 0x20));
    if (temp_f4 < arg0) {
        temp_v0_2 = temp_f0 - arg1;
        if (temp_f0 < arg1) {
            temp_v1 = temp_f4 - arg0;
            var_v0 = 0;
            if (arg7 >= ((temp_v1 * temp_v1) + (temp_v0_2 * temp_v0_2))) {
                var_v0_2 = 0;
                if (sceneClipEdgeToView(arg0, arg1, arg2, arg1, arg5, &sp28, &sp2C, &sp30, &sp34) != 0) {
                    var_v0_2 = depthSamplesTestSpan(sp28, sp2C, sp30, sp34, arg4, arg5);
                }
                var_v0 = 1;
                if (var_v0_2 == 0) {
                    var_a1 = arg1;
                    var_a2 = arg0;
                    goto block_7;
                }
                return var_v0;
            }
            return var_v0;
        }
        temp_v0_3 = temp_f0 - arg3;
        if (arg3 < temp_f0) {
            temp_v1_2 = temp_f4 - arg0;
            var_v0 = 0;
            if (arg7 >= ((temp_v1_2 * temp_v1_2) + (temp_v0_3 * temp_v0_3))) {
                var_v0_3 = 0;
                if (sceneClipEdgeToView(arg0, arg1, arg0, arg3, arg5, &sp28, &sp2C, &sp30, &sp34) != 0) {
                    var_v0_3 = depthSamplesTestSpan(sp28, sp2C, sp30, sp34, arg4, arg5);
                }
                var_v0 = 1;
                if (var_v0_3 == 0) {
                    var_a0 = arg0;
                    var_a1_2 = arg3;
                    goto block_15;
                }
                return var_v0;
            }
            return var_v0;
        }
        var_v0 = 0;
        if (arg6 >= (arg0 - temp_f4)) {
            var_a0 = arg0;
            var_a1_2 = arg1;
            var_a2_2 = var_a0;
            var_a3 = arg3;
            goto block_17;
        }
        return var_v0;
    }
    temp_v0_4 = temp_f0 < arg1;
    if (arg2 < temp_f4) {
        temp_v0_5 = temp_f0 - arg1;
        if (temp_v0_4 != 0) {
            temp_v1_3 = temp_f4 - arg2;
            var_v0 = 0;
            if (arg7 >= ((temp_v1_3 * temp_v1_3) + (temp_v0_5 * temp_v0_5))) {
                var_v0_4 = 0;
                if (sceneClipEdgeToView(arg0, arg1, arg2, arg1, arg5, &sp28, &sp2C, &sp30, &sp34) != 0) {
                    var_v0_4 = depthSamplesTestSpan(sp28, sp2C, sp30, sp34, arg4, arg5);
                }
                var_v0 = 1;
                if (var_v0_4 == 0) {
                    var_a0 = arg2;
                    var_a1_2 = arg1;
                    var_a2_2 = var_a0;
                    var_a3 = arg3;
                    goto block_17;
                }
                return var_v0;
            }
            return var_v0;
        }
        temp_v0_6 = temp_f0 - arg3;
        if (arg3 < temp_f0) {
            temp_v1_4 = temp_f4 - arg2;
            var_v0 = 0;
            if (arg7 >= ((temp_v1_4 * temp_v1_4) + (temp_v0_6 * temp_v0_6))) {
                var_v0_5 = 0;
                if (sceneClipEdgeToView(arg2, arg1, arg2, arg3, arg5, &sp28, &sp2C, &sp30, &sp34) != 0) {
                    var_v0_5 = depthSamplesTestSpan(sp28, sp2C, sp30, sp34, arg4, arg5);
                }
                var_v0 = 1;
                if (var_v0_5 == 0) {
                    var_a0 = arg2;
                    var_a1_2 = arg3;
                    var_a2_2 = arg0;
                    goto block_16;
                }
                return var_v0;
            }
            return var_v0;
        }
        var_v0 = 0;
        if (arg6 >= (temp_f4 - arg2)) {
            var_a0 = arg2;
            var_a1_2 = arg1;
            var_a2_2 = var_a0;
            var_a3 = arg3;
            goto block_17;
        }
        return var_v0;
    }
    if (temp_v0_4 != 0) {
        var_v0 = 0;
        if (arg6 >= (arg1 - temp_f0)) {
            var_a0 = arg0;
            var_a1_2 = arg1;
block_15:
            var_a2_2 = arg2;
block_16:
            var_a3 = var_a1_2;
block_17:
            if (sceneClipEdgeToView(var_a0, var_a1_2, var_a2_2, var_a3, arg5, &sp28, &sp2C, &sp30, &sp34) == 0) {
                return 0;
            }
            goto block_8;
        }
        return var_v0;
    }
    if (arg3 < temp_f0) {
        var_v0 = 0;
        if (arg6 >= (temp_f0 - arg3)) {
            var_a1 = arg3;
            var_a2 = arg2;
block_7:
            var_v0 = 0;
            if (sceneClipEdgeToView(arg0, var_a1, var_a2, arg3, arg5, &sp28, &sp2C, &sp30, &sp34) != 0) {
block_8:
                return depthSamplesTestSpan(sp28, sp2C, sp30, sp34, arg4, arg5);
            }
            return var_v0;
        }
        return var_v0;
    }
    var_v0 = 1;
    return var_v0;
}
#else
INCLUDE_ASM("span_1000", depthSamplesClipRectTest);
INCLUDE_ASM("span_1000", depthSamplesClipRectTestFlipped);
#endif
