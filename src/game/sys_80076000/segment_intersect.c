#include "include_asm.h"

#include "shared/bt_span_1000_code_80091a60.h"
#include <ultra64.h>
#include "game/sys_80076000.h"
static inline s32 intersectSegments2d(struct PolygonPoint a, struct PolygonPoint b, struct PolygonPoint c, struct PolygonPoint d, struct PolygonPoint *out) {
    f64 bay = b.x - a.x;
    f64 bax = b.y - a.y;
    f64 dcy = d.x - c.x;
    f64 acy = a.x - c.x;
    f64 dcx = d.y - c.y;
    f64 acx = a.y - c.y;
    f64 denominator = dcy * bax - dcx * bay;
    f64 ua;
    f64 ub;
    s32 result;
    if (denominator == 0.0) {
        if (acy * bax - acx * bay != 0.0) {
            return 0;
        }
        return 2;
    }
    ua = (acy * bax - acx * bay) / denominator;
    ub = (acy * dcx - acx * dcy) / denominator;
    if (((ua >= 0.0) & (ua <= 1.0)) && ((ub >= 0.0) & (ub <= 1.0))) {
        result = 1;
    } else {
        result = 0;
    }
    out->x = c.x + ua * (d.x - c.x);
    out->y = c.y + ua * (d.y - c.y);
    return result;
}
s32 segmentIntersectDelta(struct PolygonPoint a, struct PolygonPoint b, struct PolygonPoint c, struct PolygonPoint d, struct PolygonPoint *delta, struct PolygonPoint *hit) {
    struct PolygonPoint point;
    if (intersectSegments2d(a, b, c, d, &point) == 1) {
        delta->x = d.x - point.x;
        delta->y = d.y - point.y;
        hit->x = point.x;
        hit->y = point.y;
        return 1;
    }
    return 0;
}

INCLUDE_RODATA("span_1000", D_800754C0);
#ifdef NON_MATCHING
#include "game/intersection_data.h"
static struct PolygonPoint pointPair(f32 y, f32 x) {
    struct PolygonPoint point;
    point.y = y;
    point.x = x;
    return point;
}

s32 spatialSegmentRectIntersect(void *arg0, void *arg1, void *arg2, void *arg3, void *arg4) {
    struct {
        f32 sp28;
        f32 sp2C;
        f32 sp30;
        f32 sp34;
        struct PolygonPoint sp38;
        u8 tail[32];
    } local;
    s32 var_f0;
    s32 var_f0_2;
    s32 var_f2_2;
    s32 var_f2_3;
    s32 var_f4;
    f32 temp_f0;
    f32 temp_f0_2;
    f32 temp_f0_3;
    f32 temp_f0_4;
    f32 temp_f10;
    f32 temp_f10_2;
    f32 temp_f14;
    f32 temp_f14_2;
    f32 temp_f2;
    f32 temp_f2_3;
    f32 temp_f2_5;
    f32 temp_f2_7;
    f32 temp_f4_8;
    f32 var_f2;
    f64 temp_f10_3;
    f64 temp_f10_4;
    f64 temp_f10_5;
    f64 temp_f10_6;
    f64 temp_f12;
    f64 temp_f2_2;
    f64 temp_f2_4;
    f64 temp_f2_6;
    f64 temp_f2_8;
    f64 temp_f4;
    f64 temp_f4_2;
    f64 temp_f4_3;
    f64 temp_f4_4;
    f64 temp_f4_5;
    f64 temp_f4_6;
    f64 temp_f4_7;
    f64 temp_f4_9;
    f64 temp_f6;
    f64 temp_f6_2;
    f64 temp_f6_3;
    f64 temp_f6_4;
    f64 temp_f8;
    f64 var_f0_3;
    s32 var_v0;

    temp_f10 = (*(f32 *)((u8 *)(arg1) + 0x14));
    temp_f8 = (*(f64 *)((u8 *)(arg0) + 0));
    temp_f4 = (f64) temp_f10;
    if (temp_f4 < temp_f8) {
        temp_f2 = (*(f32 *)((u8 *)(arg2) + 4));
        temp_f6 = (f64) temp_f2;
        var_v0 = 0;
        if (!(temp_f6 <= 0.0) && !((f64) (temp_f10 + temp_f2) < temp_f8)) {
            temp_f2_2 = (temp_f8 - temp_f4) * (f64) (*(f32 *)((u8 *)(arg2) + 0));
            temp_f4_2 = (f64) (*(f32 *)((u8 *)(arg1) + 0x10));
            if (!((((*(f64 *)((u8 *)(arg0) + 0x10)) - temp_f4_2) * temp_f6) < temp_f2_2)) {
                if (!(temp_f2_2 < (((*(f64 *)((u8 *)(arg0) + 0x18)) - temp_f4_2) * temp_f6))) {
                    (*(f32 *)((u8 *)(arg2) + 0)) = (f32) (temp_f2_2 / temp_f6);
                    (*(f32 *)((u8 *)(arg2) + 4)) = (f32) ((*(f64 *)((u8 *)(arg0) + 0)) - (f64) (*(f32 *)((u8 *)(arg1) + 0x14)));
                    (*(f32 *)((u8 *)(arg3) + 4)) = (f32) (*(f64 *)((u8 *)(arg0) + 0));
                    var_f2 = (*(f32 *)((u8 *)(arg1) + 0x10)) + (*(f32 *)((u8 *)(arg2) + 0));
                    var_f0 = D_auto_800754CC;
                    goto block_22;
                }
                goto block_7;
            }
block_7:
            local.sp2C = (f32) (temp_f8 - temp_f6);
            local.sp28 = (f32) ((*(f64 *)((u8 *)(arg0) + 0x10)) - (f64) (*(f32 *)((u8 *)(arg2) + 0)));
            local.sp34 = (f32) (*(f64 *)((u8 *)(arg0) + 0));
            local.sp30 = (f32) (*(f64 *)((u8 *)(arg0) + 0x10));
            if (segmentIntersectPoint(pointPair((*(f32 *)((u8 *)(arg1) + 0x18)), (*(f32 *)((u8 *)(arg1) + 0x1C))), pointPair((*(f32 *)((u8 *)(arg1) + 0x10)), (*(f32 *)((u8 *)(arg1) + 0x14))), pointPair(local.sp28, local.sp2C), pointPair(local.sp30, local.sp34), &local.sp38) == 1) {
                (*(f32 *)((u8 *)(arg2) + 4)) = (f32) (local.sp34 - local.sp38.x);
                var_f4 = D_800754C0;
                var_f2_2 = D_auto_800754C4;
                (*(f32 *)((u8 *)(arg2) + 0)) = (f32) (local.sp30 - (*(f32 *)&local.sp38));
                goto block_59;
            }
            local.sp28 = (f32) ((*(f64 *)((u8 *)(arg0) + 0x18)) - (f64) (*(f32 *)((u8 *)(arg2) + 0)));
            local.sp30 = (f32) (*(f64 *)((u8 *)(arg0) + 0x18));
            var_v0 = 0;
            if (segmentIntersectPoint(pointPair((*(f32 *)((u8 *)(arg1) + 0x10)), (*(f32 *)((u8 *)(arg1) + 0x14))), pointPair((*(f32 *)((u8 *)(arg1) + 8)), (*(f32 *)((u8 *)(arg1) + 0xC))), pointPair(local.sp28, local.sp2C), pointPair(local.sp30, local.sp34), &local.sp38) == 1) {
                (*(f32 *)((u8 *)(arg2) + 4)) = (f32) (local.sp34 - local.sp38.x);
                (*(f32 *)((u8 *)(arg2) + 0)) = (f32) (local.sp30 - (*(f32 *)&local.sp38));
                (*(f32 *)((u8 *)(arg3) + 4)) = local.sp38.x;
                var_f0_2 = D_auto_800754C8;
                goto block_55;
            }

            return var_v0;
        }

        return var_v0;
    }
    temp_f10_2 = (*(f32 *)((u8 *)(arg1) + 4));
    temp_f12 = (*(f64 *)((u8 *)(arg0) + 8));
    temp_f4_3 = (f64) temp_f10_2;
    if (temp_f12 < temp_f4_3) {
        temp_f2_3 = (*(f32 *)((u8 *)(arg2) + 4));
        temp_f6_2 = (f64) temp_f2_3;
        var_v0 = 0;
        if (!(temp_f6_2 >= 0.0) && !(temp_f12 < (f64) (temp_f10_2 + temp_f2_3))) {
            temp_f2_4 = (temp_f12 - temp_f4_3) * (f64) (*(f32 *)((u8 *)(arg2) + 0));
            temp_f4_4 = (f64) (*(f32 *)((u8 *)(arg1) + 0));
            if (!(temp_f2_4 < (((*(f64 *)((u8 *)(arg0) + 0x10)) - temp_f4_4) * temp_f6_2))) {
                if (!((((*(f64 *)((u8 *)(arg0) + 0x18)) - temp_f4_4) * temp_f6_2) < temp_f2_4)) {
                    (*(f32 *)((u8 *)(arg2) + 0)) = (f32) (temp_f2_4 / temp_f6_2);
                    (*(f32 *)((u8 *)(arg2) + 4)) = (f32) ((*(f64 *)((u8 *)(arg0) + 8)) - (f64) (*(f32 *)((u8 *)(arg1) + 4)));
                    (*(f32 *)((u8 *)(arg3) + 4)) = (f32) (*(f64 *)((u8 *)(arg0) + 8));
                    var_f2 = (*(f32 *)((u8 *)(arg1) + 0)) + (*(f32 *)((u8 *)(arg2) + 0));
                    var_f0 = D_auto_800754D0;
block_22:
                    (*(f32 *)((u8 *)(arg3) + 0)) = var_f2;
                    (*(s32 *)((u8 *)(arg4) + 4)) = var_f0;
                    (*(s32 *)((u8 *)(arg4) + 0)) = 0;
                    return 2;
                }
                goto block_19;
            }
block_19:
            local.sp2C = (f32) (temp_f12 - temp_f6_2);
            local.sp28 = (f32) ((*(f64 *)((u8 *)(arg0) + 0x10)) - (f64) (*(f32 *)((u8 *)(arg2) + 0)));
            local.sp34 = (f32) (*(f64 *)((u8 *)(arg0) + 8));
            local.sp30 = (f32) (*(f64 *)((u8 *)(arg0) + 0x10));
            if (segmentIntersectPoint(pointPair((*(f32 *)((u8 *)(arg1) + 0)), (*(f32 *)((u8 *)(arg1) + 4))), pointPair((*(f32 *)((u8 *)(arg1) + 0x18)), (*(f32 *)((u8 *)(arg1) + 0x1C))), pointPair(local.sp28, local.sp2C), pointPair(local.sp30, local.sp34), &local.sp38) != 1) {
                local.sp28 = (f32) ((*(f64 *)((u8 *)(arg0) + 0x18)) - (f64) (*(f32 *)((u8 *)(arg2) + 0)));
                local.sp30 = (f32) (*(f64 *)((u8 *)(arg0) + 0x18));
                goto block_57;
            }
            goto block_54;
        }

        return var_v0;
    }
    temp_f14 = (*(f32 *)((u8 *)(arg1) + 0x18));
    temp_f4_5 = (*(f64 *)((u8 *)(arg0) + 0x10));
    temp_f10_3 = (f64) temp_f14;
    if (temp_f4_5 < temp_f10_3) {
        temp_f2_5 = (*(f32 *)((u8 *)(arg2) + 0));
        temp_f6_3 = (f64) temp_f2_5;
        var_v0 = 0;
        if (!(temp_f6_3 >= 0.0) && !(temp_f4_5 < (f64) (temp_f14 + temp_f2_5))) {
            temp_f10_4 = (f64) (*(f32 *)((u8 *)(arg2) + 4));
            temp_f4_6 = (temp_f4_5 - temp_f10_3) * temp_f10_4;
            temp_f2_6 = (f64) (*(f32 *)((u8 *)(arg1) + 0x1C));
            if (!(((temp_f8 - temp_f2_6) * temp_f6_3) < temp_f4_6)) {
                if (!(temp_f4_6 < ((temp_f12 - temp_f2_6) * temp_f6_3))) {
                    (*(f32 *)((u8 *)(arg2) + 4)) = (f32) (temp_f4_6 / temp_f6_3);
                    (*(f32 *)((u8 *)(arg2) + 0)) = (f32) ((*(f64 *)((u8 *)(arg0) + 0x10)) - (f64) (*(f32 *)((u8 *)(arg1) + 0x18)));
                    (*(f32 *)((u8 *)(arg3) + 4)) = (f32) ((*(f32 *)((u8 *)(arg1) + 0x1C)) + (*(f32 *)((u8 *)(arg2) + 4)));
                    var_f0_3 = (*(f64 *)((u8 *)(arg0) + 0x10));
                    var_f2_3 = D_auto_800754DC;
                    goto block_48;
                }
                goto block_30;
            }
block_30:
            local.sp2C = (f32) (temp_f8 - temp_f10_4);
            local.sp28 = (f32) ((*(f64 *)((u8 *)(arg0) + 0x10)) - (f64) (*(f32 *)((u8 *)(arg2) + 0)));
            local.sp34 = (f32) (*(f64 *)((u8 *)(arg0) + 0));
            local.sp30 = (f32) (*(f64 *)((u8 *)(arg0) + 0x10));
            if (segmentIntersectPoint(pointPair((*(f32 *)((u8 *)(arg1) + 0x18)), (*(f32 *)((u8 *)(arg1) + 0x1C))), pointPair((*(f32 *)((u8 *)(arg1) + 0x10)), (*(f32 *)((u8 *)(arg1) + 0x14))), pointPair(local.sp28, local.sp2C), pointPair(local.sp30, local.sp34), &local.sp38) == 1) {
                (*(f32 *)((u8 *)(arg2) + 4)) = (f32) (local.sp34 - local.sp38.x);
                var_f4 = D_auto_800754D4;
                var_f2_2 = D_auto_800754D8;
                (*(f32 *)((u8 *)(arg2) + 0)) = (f32) (local.sp30 - (*(f32 *)&local.sp38));
                goto block_59;
            }
            local.sp2C = (f32) ((*(f64 *)((u8 *)(arg0) + 8)) - (f64) (*(f32 *)((u8 *)(arg2) + 4)));
            local.sp34 = (f32) (*(f64 *)((u8 *)(arg0) + 8));
            if (segmentIntersectPoint(pointPair((*(f32 *)((u8 *)(arg1) + 0)), (*(f32 *)((u8 *)(arg1) + 4))), pointPair((*(f32 *)((u8 *)(arg1) + 0x18)), (*(f32 *)((u8 *)(arg1) + 0x1C))), pointPair(local.sp28, local.sp2C), pointPair(local.sp30, local.sp34), &local.sp38) != 1) {
                return 0;
            }
            goto block_54;
        }

        return var_v0;
    }
    temp_f14_2 = (*(f32 *)((u8 *)(arg1) + 8));
    temp_f4_7 = (*(f64 *)((u8 *)(arg0) + 0x18));
    temp_f10_5 = (f64) temp_f14_2;
    if (!(temp_f10_5 < temp_f4_7)) {
        temp_f4_8 = (f32) temp_f8;
        local.sp34 = temp_f4_8;
        temp_f0 = (f32) (*(f64 *)((u8 *)(arg0) + 0x18));
        local.sp30 = temp_f0;
        local.sp2C = temp_f4_8 - (*(f32 *)((u8 *)(arg2) + 4));
        local.sp28 = temp_f0 - (*(f32 *)((u8 *)(arg2) + 0));
        if (segmentIntersectPoint(pointPair((*(f32 *)((u8 *)(arg1) + 0x10)), (*(f32 *)((u8 *)(arg1) + 0x14))), pointPair((*(f32 *)((u8 *)(arg1) + 8)), (*(f32 *)((u8 *)(arg1) + 0xC))), pointPair(local.sp28, local.sp2C), pointPair(local.sp30, local.sp34), &local.sp38) == 1) {
            (*(f32 *)((u8 *)(arg2) + 4)) = (f32) (local.sp34 - local.sp38.x);
            (*(f32 *)((u8 *)(arg2) + 0)) = (f32) (local.sp30 - (*(f32 *)&local.sp38));
            (*(f32 *)((u8 *)(arg3) + 4)) = local.sp38.x;
            var_f0_2 = D_auto_800754E8;
            goto block_55;
        }
        temp_f0_2 = (f32) (*(f64 *)((u8 *)(arg0) + 0x10));
        local.sp30 = temp_f0_2;
        local.sp28 = temp_f0_2 - (*(f32 *)((u8 *)(arg2) + 0));
        if (segmentIntersectPoint(pointPair((*(f32 *)((u8 *)(arg1) + 0x18)), (*(f32 *)((u8 *)(arg1) + 0x1C))), pointPair((*(f32 *)((u8 *)(arg1) + 0x10)), (*(f32 *)((u8 *)(arg1) + 0x14))), pointPair(local.sp28, local.sp2C), pointPair(local.sp30, local.sp34), &local.sp38) == 1) {
            (*(f32 *)((u8 *)(arg2) + 4)) = (f32) (local.sp34 - local.sp38.x);
            var_f4 = D_auto_800754EC;
            var_f2_2 = D_auto_800754F0;
            (*(f32 *)((u8 *)(arg2) + 0)) = (f32) (local.sp30 - (*(f32 *)&local.sp38));
            goto block_59;
        }
        temp_f0_3 = (f32) (*(f64 *)((u8 *)(arg0) + 8));
        local.sp34 = temp_f0_3;
        local.sp2C = temp_f0_3 - (*(f32 *)((u8 *)(arg2) + 4));
        if (segmentIntersectPoint(pointPair((*(f32 *)((u8 *)(arg1) + 0)), (*(f32 *)((u8 *)(arg1) + 4))), pointPair((*(f32 *)((u8 *)(arg1) + 0x18)), (*(f32 *)((u8 *)(arg1) + 0x1C))), pointPair(local.sp28, local.sp2C), pointPair(local.sp30, local.sp34), &local.sp38) == 1) {
block_54:
            (*(f32 *)((u8 *)(arg2) + 4)) = (f32) (local.sp34 - local.sp38.x);
            (*(f32 *)((u8 *)(arg2) + 0)) = (f32) (local.sp30 - (*(f32 *)&local.sp38));
            (*(f32 *)((u8 *)(arg3) + 4)) = local.sp38.x;
            var_f0_2 = D_auto_800754F4;
            goto block_55;
        }
        temp_f0_4 = (f32) (*(f64 *)((u8 *)(arg0) + 0x18));
        local.sp30 = temp_f0_4;
        local.sp28 = temp_f0_4 - (*(f32 *)((u8 *)(arg2) + 0));
        goto block_57;
    }
    temp_f2_7 = (*(f32 *)((u8 *)(arg2) + 0));
    temp_f6_4 = (f64) temp_f2_7;
    var_v0 = 0;
    if (!(temp_f6_4 <= 0.0) && !((f64) (temp_f14_2 + temp_f2_7) < temp_f4_7)) {
        temp_f10_6 = (f64) (*(f32 *)((u8 *)(arg2) + 4));
        temp_f4_9 = (temp_f4_7 - temp_f10_5) * temp_f10_6;
        temp_f2_8 = (f64) (*(f32 *)((u8 *)(arg1) + 0xC));
        if (!(temp_f4_9 < ((temp_f8 - temp_f2_8) * temp_f6_4))) {
            if (!(((temp_f12 - temp_f2_8) * temp_f6_4) < temp_f4_9)) {
                (*(f32 *)((u8 *)(arg2) + 4)) = (f32) (temp_f4_9 / temp_f6_4);
                (*(f32 *)((u8 *)(arg2) + 0)) = (f32) ((*(f64 *)((u8 *)(arg0) + 0x18)) - (f64) (*(f32 *)((u8 *)(arg1) + 8)));
                (*(f32 *)((u8 *)(arg3) + 4)) = (f32) ((*(f32 *)((u8 *)(arg1) + 0xC)) + (*(f32 *)((u8 *)(arg2) + 4)));
                var_f0_3 = (*(f64 *)((u8 *)(arg0) + 0x18));
                var_f2_3 = D_auto_800754E4;
block_48:
                (*(f32 *)((u8 *)(arg3) + 0)) = (f32) var_f0_3;
                (*(s32 *)((u8 *)(arg4) + 4)) = 0;
                (*(s32 *)((u8 *)(arg4) + 0)) = var_f2_3;
                return 2;
            }
            goto block_44;
        }
block_44:
        local.sp2C = (f32) (temp_f8 - temp_f10_6);
        local.sp28 = (f32) ((*(f64 *)((u8 *)(arg0) + 0x18)) - (f64) (*(f32 *)((u8 *)(arg2) + 0)));
        local.sp34 = (f32) (*(f64 *)((u8 *)(arg0) + 0));
        local.sp30 = (f32) (*(f64 *)((u8 *)(arg0) + 0x18));
        if (segmentIntersectPoint(pointPair((*(f32 *)((u8 *)(arg1) + 0x10)), (*(f32 *)((u8 *)(arg1) + 0x14))), pointPair((*(f32 *)((u8 *)(arg1) + 8)), (*(f32 *)((u8 *)(arg1) + 0xC))), pointPair(local.sp28, local.sp2C), pointPair(local.sp30, local.sp34), &local.sp38) == 1) {
            (*(f32 *)((u8 *)(arg2) + 4)) = (f32) (local.sp34 - local.sp38.x);
            (*(f32 *)((u8 *)(arg2) + 0)) = (f32) (local.sp30 - (*(f32 *)&local.sp38));
            (*(f32 *)((u8 *)(arg3) + 4)) = local.sp38.x;
            var_f0_2 = D_auto_800754E0;
block_55:
            (*(f32 *)((u8 *)(arg3) + 0)) = (*(f32 *)&local.sp38);
            (*(s32 *)((u8 *)(arg4) + 4)) = var_f0_2;
            (*(s32 *)((u8 *)(arg4) + 0)) = var_f0_2;
            return 1;
        }
        local.sp2C = (f32) ((*(f64 *)((u8 *)(arg0) + 8)) - (f64) (*(f32 *)((u8 *)(arg2) + 4)));
        local.sp34 = (f32) (*(f64 *)((u8 *)(arg0) + 8));
block_57:
        var_v0 = 0;
        if (segmentIntersectPoint(pointPair((*(f32 *)((u8 *)(arg1) + 8)), (*(f32 *)((u8 *)(arg1) + 0xC))), pointPair((*(f32 *)((u8 *)(arg1) + 0)), (*(f32 *)((u8 *)(arg1) + 4))), pointPair(local.sp28, local.sp2C), pointPair(local.sp30, local.sp34), &local.sp38) == 1) {
            (*(f32 *)((u8 *)(arg2) + 4)) = (f32) (local.sp34 - local.sp38.x);
            var_f4 = D_auto_800754F8;
            var_f2_2 = D_auto_800754FC;
            (*(f32 *)((u8 *)(arg2) + 0)) = (f32) (local.sp30 - (*(f32 *)&local.sp38));
block_59:
            (*(f32 *)((u8 *)(arg3) + 4)) = local.sp38.x;
            var_v0 = 1;
            (*(f32 *)((u8 *)(arg3) + 0)) = (*(f32 *)&local.sp38);
            (*(s32 *)((u8 *)(arg4) + 4)) = var_f2_2;
            (*(s32 *)((u8 *)(arg4) + 0)) = var_f4;
        }

        return var_v0;
    }
    return var_v0;
}
#else
INCLUDE_ASM("span_1000", spatialSegmentRectIntersect);
#endif
#include "shared/bt_span_1000_code_800f29f0.h"
#include "shared/bt_records.h"
#include "shared/bt_externs.h"

void rectGetSortedCorners(QueryBox *rect, PointZX *out) {
    PointZX corners[4];
    f32 s;
    f32 c;
    s32 first;
    s32 i;

    s = -angleSin((u16)rect->heading);
    c = angleCos((u16)rect->heading);
    corners[0].x = c * rect->minX - s * rect->minZ + rect->x;
    corners[0].z = s * rect->minX + c * rect->minZ + rect->z;
    corners[1].x = c * rect->minX - s * rect->maxZ + rect->x;
    corners[1].z = s * rect->minX + c * rect->maxZ + rect->z;
    corners[2].x = c * rect->maxX - s * rect->maxZ + rect->x;
    corners[2].z = s * rect->maxX + c * rect->maxZ + rect->z;
    corners[3].x = c * rect->maxX - s * rect->minZ + rect->x;
    corners[3].z = s * rect->maxX + c * rect->minZ + rect->z;
    first = 0;
    for (i = 1; i < 4; i++) {
        if (corners[i].x < corners[first].x) {
            first = i;
        }
    }
    for (i = 0; i < 4; i++) {
        out[i].x = corners[(i + first) & 3].x;
        out[i].z = corners[(i + first) & 3].z;
    }
}
/**
 * Turn a ground point by a heading given as sine and cosine.
 * @param in the point
 * @param sine the sine
 * @param cosine the cosine |
 * @param out where the result goes
 */
static inline void rotatePoint(PointZX *in, f32 sine, f32 cosine, PointZX *out) {
    out->x = cosine * in->x + sine * in->z;
    out->z = -sine * in->x + cosine * in->z;
}

/**
 * Sweep a turned box along an offset against another turned box, in the frame of the other one.
 * @param body the moving box
 * @param delta the offset, cut at the contact
 * @param other the standing box
 * @param arg3 where the contact goes
 * @param arg4 where the normal goes
 * @return 1 when they touch
 */
u8 spatialRayCastRectSweep(QueryBox *body, f32 *delta, QueryBox *other, s32 arg3, s32 arg4) {
    QueryBox rect;
    f64 bounds[4];
    PointZX local, normal;
    PointZX corners[4];
    PointZX *out = (PointZX *)arg4;
    f32 x, z, cosine, sine, turnCosine, turnSine;

    bounds[0] = other->minX;
    bounds[1] = other->maxX;
    bounds[3] = other->minZ;
    bounds[2] = other->maxZ;
    x = body->x - other->x;
    z = body->z - other->z;
    turnCosine = angleCos((u16)other->heading);
    turnSine = angleSin((u16)other->heading);
    rect.x = turnCosine * x - turnSine * z;
    rect.z = turnSine * x + turnCosine * z;
    rect.heading = body->heading - other->heading;
    rect.minX = body->minX;
    rect.maxX = body->maxX;
    rect.minZ = body->minZ;
    rect.maxZ = body->maxZ;
    sine = angleSin((u16)other->heading);
    cosine = angleCos((u16)other->heading);
    rotatePoint((PointZX *)delta, -sine, cosine, &local);
    rectGetSortedCorners(&rect, corners);
    if (spatialSegmentRectIntersect(bounds, corners, (f32 *)&local, (void *)arg3, (f32 *)&normal)) {
        rotatePoint(&local, sine, cosine, (PointZX *)delta);
        rotatePoint(&normal, sine, cosine, out);
        return 1;
    }
    return 0;
}
