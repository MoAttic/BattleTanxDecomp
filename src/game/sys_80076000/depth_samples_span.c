#include "include_asm.h"

#include "game/sys_80076000.h"
#include "shared/bt_span_1000_code_800824e4.h"
#include "shared/bt_span_1000_code_8008011c.h"

/**
 * Write depth samples along the rectangle edges that face a view.
 *
 * @behavior Compare the view position with the rectangle, clip each facing edge to the view and write the clipped
 * span as depth samples.
 */
void sceneDrawRectEdgesForView(s32 x0, s32 z0, s32 x1, s32 z1, s32 arg4, s32 arg5, s32 key) {
    SceneCamera *zone;
    s32 cx;
    s32 cz;
    s32 clipX0;
    s32 clipZ0;
    s32 clipX1;
    s32 clipZ1;

    zone = &sceneGet()->views[key];
    cx = zone->x;
    cz = zone->z;
    if (cx < x0) {
        if (cz < z0) {
            if (sceneClipEdgeToView(x0, z0, x1, z0, key, &clipX0, &clipZ0, &clipX1, &clipZ1)) {
                depthSamplesWriteRect(clipX0, clipZ0, clipX1, clipZ1, arg4, arg5, key);
            }
            if (sceneClipEdgeToView(x0, z0, x0, z1, key, &clipX0, &clipZ0, &clipX1, &clipZ1)) {
                depthSamplesWriteRect(clipX0, clipZ0, clipX1, clipZ1, arg4, arg5, key);
            }
        } else if (z1 < cz) {
            if (sceneClipEdgeToView(x0, z0, x0, z1, key, &clipX0, &clipZ0, &clipX1, &clipZ1)) {
                depthSamplesWriteRect(clipX0, clipZ0, clipX1, clipZ1, arg4, arg5, key);
            }
            if (sceneClipEdgeToView(x0, z1, x1, z1, key, &clipX0, &clipZ0, &clipX1, &clipZ1)) {
                depthSamplesWriteRect(clipX0, clipZ0, clipX1, clipZ1, arg4, arg5, key);
            }
        } else {
            if (sceneClipEdgeToView(x0, z0, x0, z1, key, &clipX0, &clipZ0, &clipX1, &clipZ1)) {
                depthSamplesWriteRect(clipX0, clipZ0, clipX1, clipZ1, arg4, arg5, key);
            }
        }
    } else if (x1 < cx) {
        if (cz < z0) {
            if (sceneClipEdgeToView(x0, z0, x1, z0, key, &clipX0, &clipZ0, &clipX1, &clipZ1)) {
                depthSamplesWriteRect(clipX0, clipZ0, clipX1, clipZ1, arg4, arg5, key);
            }
            if (sceneClipEdgeToView(x1, z0, x1, z1, key, &clipX0, &clipZ0, &clipX1, &clipZ1)) {
                depthSamplesWriteRect(clipX0, clipZ0, clipX1, clipZ1, arg4, arg5, key);
            }
        } else if (z1 < cz) {
            if (sceneClipEdgeToView(x1, z0, x1, z1, key, &clipX0, &clipZ0, &clipX1, &clipZ1)) {
                depthSamplesWriteRect(clipX0, clipZ0, clipX1, clipZ1, arg4, arg5, key);
            }
            if (sceneClipEdgeToView(x1, z1, x0, z1, key, &clipX0, &clipZ0, &clipX1, &clipZ1)) {
                depthSamplesWriteRect(clipX0, clipZ0, clipX1, clipZ1, arg4, arg5, key);
            }
        } else {
            if (sceneClipEdgeToView(x1, z0, x1, z1, key, &clipX0, &clipZ0, &clipX1, &clipZ1)) {
                depthSamplesWriteRect(clipX0, clipZ0, clipX1, clipZ1, arg4, arg5, key);
            }
        }
    } else if (cz < z0) {
        if (sceneClipEdgeToView(x0, z0, x1, z0, key, &clipX0, &clipZ0, &clipX1, &clipZ1)) {
            depthSamplesWriteRect(clipX0, clipZ0, clipX1, clipZ1, arg4, arg5, key);
        }
    } else if (z1 < cz) {
        if (sceneClipEdgeToView(x0, z1, x1, z1, key, &clipX0, &clipZ0, &clipX1, &clipZ1)) {
            depthSamplesWriteRect(clipX0, clipZ0, clipX1, clipZ1, arg4, arg5, key);
        }
    }
}

#ifdef NON_MATCHING
#include "ultra64.h"

void depthSamplesClipRectWrite(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6, s32 arg7, s32 arg8) {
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
    s32 var_a2;
    s32 var_a3;
    void *temp_v0;

    temp_v0 = sceneGet() + ((arg6 * 0x2C) + 0x584);
    temp_f4 = (s32) (*(f32 *)((u8 *)(temp_v0) + 0x24));
    temp_f0 = (s32) (*(f32 *)((u8 *)(temp_v0) + 0x20));
    if (temp_f4 < arg0) {
        temp_v0_2 = temp_f0 - arg1;
        if (temp_f0 < arg1) {
            temp_v1 = temp_f4 - arg0;
            if (arg8 >= ((temp_v1 * temp_v1) + (temp_v0_2 * temp_v0_2))) {
                var_a0 = arg0;
                if (sceneClipEdgeToView(arg0, arg1, arg2, arg1, arg6, &sp28, &sp2C, &sp30, &sp34) != 0) {
                    depthSamplesWriteRect(sp28, sp2C, sp30, sp34, arg4, arg5, arg6);
                    var_a0 = arg0;
                }
                var_a1 = arg1;
                var_a2 = var_a0;
                var_a3 = arg3;
                goto block_34;
            }
        } else {
            temp_v0_3 = temp_f0 - arg3;
            if (arg3 < temp_f0) {
                temp_v1_2 = temp_f4 - arg0;
                if (arg8 >= ((temp_v1_2 * temp_v1_2) + (temp_v0_3 * temp_v0_3))) {
                    var_a0 = arg0;
                    if (sceneClipEdgeToView(arg0, arg1, arg0, arg3, arg6, &sp28, &sp2C, &sp30, &sp34) != 0) {
                        depthSamplesWriteRect(sp28, sp2C, sp30, sp34, arg4, arg5, arg6);
                        var_a0 = arg0;
                    }
                    var_a1 = arg3;
                    var_a2 = arg2;
                    var_a3 = var_a1;
                    goto block_34;
                }
            } else {
                var_a0 = arg0;
                if (arg7 >= (arg0 - temp_f4)) {
                    var_a1 = arg1;
                    var_a2 = var_a0;
                    var_a3 = arg3;
                    goto block_33;
                }
            }
        }
    } else {
        temp_v0_4 = temp_f0 < arg1;
        if (arg2 < temp_f4) {
            temp_v0_5 = temp_f0 - arg1;
            if (temp_v0_4 != 0) {
                temp_v1_3 = temp_f4 - arg2;
                if (arg8 >= ((temp_v1_3 * temp_v1_3) + (temp_v0_5 * temp_v0_5))) {
                    var_a0 = arg2;
                    if (sceneClipEdgeToView(arg0, arg1, arg2, arg1, arg6, &sp28, &sp2C, &sp30, &sp34) != 0) {
                        depthSamplesWriteRect(sp28, sp2C, sp30, sp34, arg4, arg5, arg6);
                        var_a0 = arg2;
                    }
                    var_a1 = arg1;
                    var_a2 = var_a0;
                    var_a3 = arg3;
                    goto block_34;
                }
            } else {
                temp_v0_6 = temp_f0 - arg3;
                if (arg3 < temp_f0) {
                    temp_v1_4 = temp_f4 - arg2;
                    if (arg8 >= ((temp_v1_4 * temp_v1_4) + (temp_v0_6 * temp_v0_6))) {
                        var_a0 = arg2;
                        if (sceneClipEdgeToView(arg2, arg1, arg2, arg3, arg6, &sp28, &sp2C, &sp30, &sp34) != 0) {
                            depthSamplesWriteRect(sp28, sp2C, sp30, sp34, arg4, arg5, arg6);
                            var_a0 = arg2;
                        }
                        var_a1 = arg3;
                        var_a2 = arg0;
                        var_a3 = var_a1;
                        goto block_34;
                    }
                } else {
                    var_a0 = arg2;
                    if (arg7 >= (temp_f4 - arg2)) {
                        var_a1 = arg1;
                        var_a2 = var_a0;
                        var_a3 = arg3;
                        goto block_33;
                    }
                }
            }
        } else if (temp_v0_4 != 0) {
            var_a0 = arg0;
            if (arg7 >= (arg1 - temp_f0)) {
                var_a1 = arg1;
                goto block_32;
            }
        } else if (arg3 < temp_f0) {
            var_a0 = arg0;
            if (arg7 >= (temp_f0 - arg3)) {
                var_a1 = arg3;
block_32:
                var_a2 = arg2;
                var_a3 = var_a1;
block_33:
block_34:
                if (sceneClipEdgeToView(var_a0, var_a1, var_a2, var_a3, arg6, &sp28, &sp2C, &sp30, &sp34) != 0) {
                    depthSamplesWriteRect(sp28, sp2C, sp30, sp34, arg4, arg5, arg6);
                }
            }
        }
    }
}
#else
INCLUDE_ASM("span_1000", depthSamplesClipRectWrite);
#endif

s32 sceneCollectUniqueIds(s32 *ids, s32 view) {
    s32 count = 0;
    s32 group;
    s32 slot;
    s32 i;
    s32 owner;

    for (group = 0; group < 3; group++) {
        for (slot = 0; slot < 100; slot++) {
            if (D_802D5BC0[view][group][slot].depth == 0x8FFF) {
                continue;
            }
            owner = D_802D5BC0[view][group][slot].owner;
            for (i = 0; i < count; i++) {
                if (ids[i] == owner) {
                    goto next_slot;
                }
            }
            ids[count++] = owner;
next_slot:;
        }
    }
    return count;
}

#ifdef NON_MATCHING
s32 depthSamplesTestSpan(s32 x0, s32 y0, s32 x1, s32 y1, s32 group, s32 view) {
    DepthSample *entries = D_802D5BC0[view][group - 1];
    s32 width = x1 - x0;
    s32 x;

    if (!width) {
        return y0 < entries[x0].depth;
    }
    if (y0 < entries[x0].depth || y1 < entries[x1].depth) {
        return 1;
    }
    if (entries[x0].owner == entries[x1].owner) {
        return 0;
    }
    if (width < 10) {
        return (y0 + y1) / 2 < entries[x0 + width / 2].depth;
    }
    for (x = x0 + 1; x < x1; x++) {
        if (y0 + (x - x0) * (y1 - y0) / width < entries[x].depth) {
            return 1;
        }
    }
    return 0;
}
#else
INCLUDE_ASM("span_1000", depthSamplesTestSpan);
#endif
