#include "game/navigation_calls.h"
#include "game/horizontal_length.h"
#include "ultra64.h"
#include "game/sys_80076000.h"
#include "game/mapped_calls.h"
#include "game/mapped_data.h"
#include "shared/bt_navigation_mesh.h"
#include "include_asm.h"
#include "shared/bt_navigation_mesh.h"

#include "shared/bt_span_1000_code_80091a60.h"
#include "shared/bt_span_1000_code_800e0b00.h"
#include <ultra64.h>
























#include "shared/bt_span_1000_code_80091a60.h"
#include "shared/bt_navigation_mesh.h"


           /* extern */
const f32 D_80074428 = 2.0f;

void meshEdgeMidpointPoint(s32 arg0, struct PolygonPoint *arg1) {
    u16 sp10;
    u16 sp12;
    struct PolygonPoint *var_a1;
    struct PolygonPoint *var_v1;
    meshEdgeVertices(arg0 & 0xFFFF, &sp10, &sp12);
    var_a1 = ((void *)0);
    if ((sp10 < D_80135834->vertexCount) && (sp10 != 0)) {
        var_a1 = &D_80135834->vertices[sp10];
    }
    if (sp12 >= D_80135834->vertexCount) {
        var_v1 = ((void *)0);
    } else if (sp12 == 0) {
        var_v1 = ((void *)0);
    } else {
        var_v1 = &D_80135834->vertices[sp12];
    }
    arg1->x = (var_a1->x + var_v1->x) / D_80074428;
    arg1->y = (var_a1->y + var_v1->y) / D_80074428;
}

INCLUDE_RODATA("span_1000", D_8007442C);
INCLUDE_DATA("span_1000", D_80074430);
INCLUDE_DATA("span_1000", D_80074434);
INCLUDE_DATA("span_1000", D_80074438);
INCLUDE_RODATA("span_1000", D_8007443C);
INCLUDE_DATA("span_1000", D_80074440);
INCLUDE_DATA("span_1000", D_80074444);
INCLUDE_DATA("span_1000", D_80074448);
INCLUDE_RODATA("span_1000", D_8007444C);
INCLUDE_RODATA("span_1000", D_8007445C);
INCLUDE_RODATA("span_1000", D_80074478);
INCLUDE_DATA("span_1000", D_8007447C);
INCLUDE_RODATA("span_1000", D_80074480);
INCLUDE_RODATA("span_1000", D_800744B0);
INCLUDE_RODATA("span_1000", D_800744B4);
INCLUDE_RODATA("span_1000", D_800744B8);
INCLUDE_DATA("span_1000", D_800744C8);
#include "game/sys_80076000.h"
#include "shared/bt_span_1000_code_800e0b00.h"
f32 vectorLengthApprox(f32 *offset)
{
    f32 z;
    f32 x;
    z = offset[1];
    if (!(z > 0.0f)) {
        z = -z;
    }
    x = offset[0];
    if (!(x > 0.0f)) {
        x = -x;
    }
    if (x < z) {
        return z + x * D_80074434 / D_80074438;
    }
    return x + z * D_8007442C / D_80074430;
}

f32 vec2Length(f32 *offset) {
    return sqrtf(offset[1] * offset[1] + offset[0] * offset[0]);
}
#include "game/sys_80076000.h"
f32 pointDistanceApprox(f32 *a, f32 *b) {
    f32 offset[2];
    f32 dz;
    f32 dx;
    dz = a[1] - b[1];
    if (!(dz > 0.0f)) {
        dz = -dz;
    }
    offset[1] = dz;
    dx = a[0] - b[0];
    if (!(dx > 0.0f)) {
        dx = -dx;
    }
    offset[0] = dx;
    return approxHorizontalLength(offset, &D_8007443C, &D_80074440, &D_80074444, &D_80074448);
}

#include "game/mapped_data.h"

f32 positionDistanceApprox(void *from, void *to) {
    f32 *a = from;
    f32 *b = to;
    f32 offset[2];
    f32 dz;
    f32 dx;
    dx = a[0] - b[0];
    if (!(dx > 0.0f)) {
        dx = -dx;
    }
    offset[1] = dx;
    dz = a[2] - b[2];
    if (!(dz > 0.0f)) {
        dz = -dz;
    }
    offset[0] = dz;
    return approxHorizontalLength(offset, &D_8007444C, &D_auto_80074450, &D_auto_80074454, &D_auto_80074458);
}

#include "game/sys_80076000.h"
u16 meshPreviousCorner(u16 index) {
    u16 group = index / 3;
    u16 slot = index % 3;
    return (slot + 2) % 3 + group * 3;
}

#include "game/ai_commands.h"

u16 meshCornerNeighbor(u16 index) {
    return D_80135834->corners[index].neighbor;
}
#include "shared/bt_span_1000_code_80091a60.h"
#include "game/sys_80076000.h"

s32 polygonCrossIsNegative(struct PolygonPoint *a, struct PolygonPoint *origin, struct PolygonPoint *c)
{
    f32 ay = a->x - origin->x;
    f32 ax = a->y - origin->y;
    f32 cx = c->y - origin->y;
    f32 cy = c->x - origin->x;
    return ay * cx - cy * ax < 0.0f;
}

#ifdef NON_MATCHING
s32 lineSegmentSideTest(void *arg0, void *arg1, void *arg2, void *arg3, void *arg4) {
    PointZX *arg0Record = arg0;
    PointZX *arg1Record = arg1;
    PointZX *arg2Record = arg2;
    PointZX *arg3Record = arg3;
    PointZX *arg4Record = arg4;
    f32 temp_f12;
    f32 temp_f4;
    f32 temp_f4_2;
    f32 temp_f4_3;
    f32 temp_f8;
    f32 var_f0;
    f32 var_f0_2;
    f32 var_f10;
    f32 var_f2;
    f32 var_f6;

    temp_f4 = arg1Record->x - arg0Record->x;
    if (!(temp_f4 > 0.0f)) {
        if (-temp_f4 < 0.01f) {
            goto block_6;
        }
        goto block_7;
    }
    if (temp_f4 < D_8007445C) {
block_6:
        var_f10 = 1.6e+06f;
    } else {
block_7:
        var_f10 = (arg1Record->z - arg0Record->z) / temp_f4;
    }
    temp_f4_2 = arg3Record->x - arg2Record->x;
    if (!(temp_f4_2 > 0.0f)) {
        if (-temp_f4_2 < 0.01f) {
            goto block_14;
        }
        goto block_15;
    }
    if (temp_f4_2 < 0.01f) {
block_14:
        var_f6 = 1.6e+06f;
    } else {
block_15:
        var_f6 = (arg3Record->z - arg2Record->z) / temp_f4_2;
    }
    temp_f12 = arg0Record->x;
    temp_f8 = arg0Record->z - (temp_f12 * var_f10);
    if (var_f10 == var_f6) {
        if (temp_f8 == (arg2Record->z - (arg2Record->x * var_f6))) {
            arg4Record->x = (f32) ((temp_f12 + arg1Record->x) / 2.0f);
            var_f0 = (arg0Record->z + arg1Record->z) / 2.0f;
            goto block_25;
        }
        return 0;
    }
    temp_f4_3 = var_f10 - var_f6;
    var_f2 = 0.0f;
    var_f0_2 = var_f10 * 0.0f;
    if (temp_f4_3 == 0.0f) {

    } else {
        var_f2 = (var_f0_2 - temp_f8) / temp_f4_3;
        var_f0_2 = var_f10 * var_f2;
    }
    var_f0 = var_f0_2 + temp_f8;
    arg4Record->x = var_f2;
block_25:
    arg4Record->z = var_f0;
    return 1;
}
#else
INCLUDE_ASM("span_1000", lineSegmentSideTest);
#endif

#include "shared/bt_span_1000_code_80091a60.h"
#include "game/sys_80076000.h"
s32 pointsEqual(struct PolygonPoint *arg0, struct PolygonPoint *arg1) {
    s32 var_v0;

    var_v0 = 0;
    if ((arg0->x == arg1->x) && (arg0->y == arg1->y)) {
        var_v0 = 1;
    }
    return var_v0;
}

void rangeSeparate(f32 *source, f32 *target)
{
    f32 value = *source;
    if (*target < value + D_80074478) {
        f32 step = D_8007447C;
        *source = value - step;
        *target += step;
    }
}

#ifdef NON_MATCHING
#include "game/navigation_data.h"

s32 lineSegmentIntersectPoint(void *arg0, void *arg1, void *arg2, void *arg3, void *arg4, s16 *arg5) {
    f32 sp0, sp4;
    f32 sp8;
    f32 spC;
    f32 sp10;
    f32 sp14;
    f32 sp18;
    f32 sp1C;
    f32 sp20;
    f32 sp24;
    f32 temp_f0;
    f32 temp_f0_2;
    f32 temp_f0_3;
    f32 temp_f0_4;
    f32 temp_f0_5;
    f32 temp_f0_6;
    f32 temp_f0_7;
    f32 temp_f0_8;
    f32 temp_f12;
    f32 temp_f2;
    f32 temp_f2_2;
    f32 temp_f2_3;
    f32 temp_f2_4;
    f32 temp_f2_5;
    f32 temp_f2_6;
    f32 temp_f2_7;
    f32 temp_f2_8;
    f32 temp_f4;
    f32 temp_f4_2;
    f32 temp_f4_3;
    f32 temp_f8;
    f32 var_f0;
    f32 var_f0_2;
    f32 var_f10;
    f32 var_f2;
    f32 var_f6;
    s16 var_t0;
    s32 var_v0;
    s32 var_v0_2;
    s32 var_v1;
    s32 var_v1_2;
    s32 var_v1_3;
    s32 var_v1_4;

    temp_f2 = (*(f32 *)((u8 *)(arg0) + 4));
    temp_f0 = (*(f32 *)((u8 *)(arg1) + 4));
    var_t0 = 0;
    if (temp_f2 < temp_f0) {
        sp8 = temp_f2;
    } else {
        sp8 = temp_f0;
    }
    temp_f2_2 = (*(f32 *)((u8 *)(arg0) + 0));
    temp_f0_2 = (*(f32 *)((u8 *)(arg1) + 0));
    if (!(temp_f2_2 < temp_f0_2)) {
        sp10 = temp_f0_2;
    } else {
        sp10 = temp_f2_2;
    }
    temp_f2_3 = (*(f32 *)((u8 *)(arg0) + 4));
    temp_f0_3 = (*(f32 *)((u8 *)(arg1) + 4));
    if (!(temp_f0_3 < temp_f2_3)) {
        spC = temp_f0_3;
    } else {
        spC = temp_f2_3;
    }
    temp_f2_4 = (*(f32 *)((u8 *)(arg0) + 0));
    temp_f0_4 = (*(f32 *)((u8 *)(arg1) + 0));
    if (!(temp_f0_4 < temp_f2_4)) {
        sp14 = temp_f0_4;
    } else {
        sp14 = temp_f2_4;
    }
    temp_f2_5 = (*(f32 *)((u8 *)(arg2) + 4));
    temp_f0_5 = (*(f32 *)((u8 *)(arg3) + 4));
    if (!(temp_f2_5 < temp_f0_5)) {
        sp18 = temp_f0_5;
    } else {
        sp18 = temp_f2_5;
    }
    temp_f2_6 = (*(f32 *)((u8 *)(arg2) + 0));
    temp_f0_6 = (*(f32 *)((u8 *)(arg3) + 0));
    if (!(temp_f2_6 < temp_f0_6)) {
        sp20 = temp_f0_6;
    } else {
        sp20 = temp_f2_6;
    }
    temp_f2_7 = (*(f32 *)((u8 *)(arg2) + 4));
    temp_f0_7 = (*(f32 *)((u8 *)(arg3) + 4));
    if (!(temp_f0_7 < temp_f2_7)) {
        sp1C = temp_f0_7;
    } else {
        sp1C = temp_f2_7;
    }
    temp_f2_8 = (*(f32 *)((u8 *)(arg2) + 0));
    temp_f0_8 = (*(f32 *)((u8 *)(arg3) + 0));
    if (!(temp_f0_8 < temp_f2_8)) {
        sp24 = temp_f0_8;
    } else {
        sp24 = temp_f2_8;
    }
    if (spC < (sp8 + D_80074480)) {
        sp8 -= D_auto_80074484;
        spC += D_auto_80074484;
    }
    if (sp14 < (sp10 + D_80074480)) {
        sp10 -= D_auto_80074488;
        sp14 += D_auto_80074488;
    }
    if (sp1C < (sp18 + D_80074480)) {
        sp18 -= D_auto_8007448C;
        sp1C += D_auto_8007448C;
    }
    if (sp24 < (sp20 + D_80074480)) {
        sp20 -= D_auto_80074490;
        sp24 += D_auto_80074490;
    }
    temp_f4 = (*(f32 *)((u8 *)(arg1) + 4)) - (*(f32 *)((u8 *)(arg0) + 4));
    if (temp_f4 > 0.0f) {
        if (temp_f4 < D_auto_80074494) {
            goto block_43;
        }
        goto block_44;
    }
    if (-temp_f4 < D_auto_80074498) {
block_43:
        var_f10 = D_auto_8007449C;
    } else {
block_44:
        var_f10 = ((*(f32 *)((u8 *)(arg1) + 0)) - (*(f32 *)((u8 *)(arg0) + 0))) / temp_f4;
    }
    temp_f4_2 = (*(f32 *)((u8 *)(arg3) + 4)) - (*(f32 *)((u8 *)(arg2) + 4));
    if (!(temp_f4_2 > 0.0f)) {
        if (-temp_f4_2 < D_auto_800744A4) {
            goto block_51;
        }
        goto block_52;
    }
    if (temp_f4_2 < D_auto_800744A0) {
block_51:
        var_f6 = D_auto_800744A8;
    } else {
block_52:
        var_f6 = ((*(f32 *)((u8 *)(arg3) + 0)) - (*(f32 *)((u8 *)(arg2) + 0))) / temp_f4_2;
    }
    temp_f12 = (*(f32 *)((u8 *)(arg0) + 4));
    temp_f8 = (*(f32 *)((u8 *)(arg0) + 0)) - (temp_f12 * var_f10);
    if (var_f10 == var_f6) {
        var_v0_2 = 1;
        if (temp_f8 == ((*(f32 *)((u8 *)(arg2) + 0)) - ((*(f32 *)((u8 *)(arg2) + 4)) * var_f6))) {
            sp4 = (f32) ((temp_f12 + (*(f32 *)((u8 *)(arg1) + 4))) / D_auto_800744AC);
            var_f0 = ((*(f32 *)((u8 *)(arg0) + 0)) + (*(f32 *)((u8 *)(arg1) + 0))) / D_auto_800744AC;
            goto block_62;
        }
        var_v0_2 = 0;
    } else {
        temp_f4_3 = var_f10 - var_f6;
        var_f2 = 0.0f;
        var_f0_2 = var_f10 * 0.0f;
        if (temp_f4_3 == 0.0f) {

        } else {
            var_f2 = (var_f0_2 - temp_f8) / temp_f4_3;
            var_f0_2 = var_f10 * var_f2;
        }
        var_f0 = var_f0_2 + temp_f8;
        var_v0_2 = 1;
        sp4 = var_f2;
block_62:
        sp0 = var_f0;
    }
    if (var_v0_2 == 0) {
        return 0;
    }
    var_v0 = 0;
    if ((sp8 <= sp4) && (sp4 <= spC) && (sp10 <= sp0) && (sp0 <= sp14) && (sp18 <= sp4) && (sp4 <= sp1C) && (sp20 <= sp0) && (sp0 <= sp24)) {
        var_v0 = 1;
    }
    if (arg5 != NULL) {
        if (var_v0 != 0) {
            var_v1 = 0;
            if (((*(f32 *)((u8 *)(arg0) + 4)) == (*(f32 *)((u8 *)(arg2) + 4))) && ((*(f32 *)((u8 *)(arg0) + 0)) == (*(f32 *)((u8 *)(arg2) + 0)))) {
                var_v1 = 1;
            }
            if (var_v1 != 0) {
                var_t0 = 1;
            }
            var_v1_2 = 0;
            if (((*(f32 *)((u8 *)(arg0) + 4)) == (*(f32 *)((u8 *)(arg3) + 4))) && ((*(f32 *)((u8 *)(arg0) + 0)) == (*(f32 *)((u8 *)(arg3) + 0)))) {
                var_v1_2 = 1;
            }
            if (var_v1_2 != 0) {
                var_t0 += 1;
            }
            var_v1_3 = 0;
            if (((*(f32 *)((u8 *)(arg1) + 4)) == (*(f32 *)((u8 *)(arg2) + 4))) && ((*(f32 *)((u8 *)(arg1) + 0)) == (*(f32 *)((u8 *)(arg2) + 0)))) {
                var_v1_3 = 1;
            }
            if (var_v1_3 != 0) {
                var_t0 += 1;
            }
            var_v1_4 = 0;
            if (((*(f32 *)((u8 *)(arg1) + 4)) == (*(f32 *)((u8 *)(arg3) + 4))) && ((*(f32 *)((u8 *)(arg1) + 0)) == (*(f32 *)((u8 *)(arg3) + 0)))) {
                var_v1_4 = 1;
            }
            if (var_v1_4 != 0) {
                var_t0 += 1;
            }
        }
        *arg5 = var_t0;
    }
    if (arg4 != NULL) {
        (*(f32 *)((u8 *)(arg4) + 4)) = sp4;
        (*(f32 *)((u8 *)(arg4) + 0)) = sp0;
    }
    return var_v0;
}
#else
INCLUDE_ASM("span_1000", lineSegmentIntersectPoint);
#endif

void meshCellCentroid(const MeshCorner *cell, struct PolygonPoint *out) {
    NavigationMesh *mesh = D_80135834;
    struct PolygonPoint center;
    u16 i;

    center.x = 0.0f;
    center.y = 0.0f;
    for (i = 0; i < 3; i++) {
        const MeshCorner *corner = cell + i;
        struct PolygonPoint *vertex = &mesh->vertices[corner->vertex];

        center.x += vertex->x;
        center.y += vertex->y;
    }
    center.x /= D_800744B0;
    center.y /= D_800744B0;
    out->x = center.x;
    out->y = center.y;
}
