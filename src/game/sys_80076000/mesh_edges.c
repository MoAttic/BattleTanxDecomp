#include "game/navigation_calls.h"
#include "game/horizontal_length.h"
#include "ultra64.h"
#include "game/sys_80076000.h"
#include "game/mapped_calls.h"
#include "game/mapped_data.h"
#include "span_1000/code_800e9538.h"
#include "shared/bt_navigation_mesh.h"
#include "include_asm.h"

INCLUDE_DATA("span_1000", D_800E1A14);
#include "shared/bt_span_1000_code_80091a60.h"
#include "shared/bt_span_1000_code_800e0b00.h"
#include <ultra64.h>


static inline f32 edgeLength(f32 *a, f32 *b) {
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
    return approxHorizontalLength(offset, &D_800744B8, &D_auto_800744BC, &D_auto_800744C0, &D_auto_800744C4);
}

void edgeNormalizeScaled(f32 *from, f32 *to, f32 scale, f32 *out) {
    f32 delta[2];
    f32 length;

    delta[1] = to[1] - from[1];
    delta[0] = to[0] - from[0];
    length = edgeLength(to, from);
    out[1] = delta[1] * scale / length;
    out[0] = delta[0] * scale / length;
}

void meshEdgeVertices(s32 index, u16 *first, u16 *second) {
    u16 corner = (u16)index % 3;
    u16 next;

    next = (corner + 1) % 3 + (index - corner);
    *first = D_80135834->corners[(u16)index].vertex;
    *second = D_80135834->corners[next].vertex;
}
#include "game/sys_80076000.h"
#include "shared/bt_navigation_mesh.h"




static inline struct PolygonPoint *meshVertex(u16 *index)
{
    if (*index >= D_80135834->vertexCount) {
        return 0;
    }
    if (*index == 0) {
        return 0;
    }
    return &D_80135834->vertices[*index];
}
void meshCornerEdgeVertices(u16 corner, struct PolygonPoint **start, struct PolygonPoint **end)
{
    u16 first;
    u16 second;
    u16 offset;
    u16 next;

    offset = corner % 3;
    next = (offset + 1) % 3 + (corner - offset);
    first = D_80135834->corners[corner].vertex;
    second = D_80135834->corners[next].vertex;
    *start = meshVertex(&first);
    *end = meshVertex(&second);
}

void meshDisableKind(u8 kind) {
    if (D_80135834) {
        D_80135834->enabled[kind] = 0;
    }
}
u8 meshCellEnabled(u16 cell) {
    return D_80135834->enabled[D_80135834->kinds[cell]];
}
#include <PR/abi.h>
#include "shared/bt_span_1000_code_800e0b00.h"



              /* size 0x0 */

s32 byteAnd(s32 arg0, s32 arg1) {
    return arg0 & arg1 & 0xFF;
}
