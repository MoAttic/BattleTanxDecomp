#include "game/navigation_calls.h"
#include "game/horizontal_length.h"
#include "ultra64.h"
#include "game/sys_80076000.h"
#include "game/mapped_calls.h"
#include "game/mapped_data.h"
#include "shared/bt_navigation_mesh.h"
#include "include_asm.h"
#include "shared/bt_player.h"
#include "game/world_data.h"
#include "shared/bt_span_1000_code_80091a60.h"
#include "shared/bt_span_1000_code_800e0b00.h"
#include <ultra64.h>
#include "shared/bt_span_1000_code_80091a60.h"
#include "shared/bt_span_1000_code_800e0b00.h"
#include "game/ai_commands.h"
#include "shared/bt_span_1000_code_80091a60.h"
#include "shared/bt_span_1000_code_80091a60.h"
#include "shared/bt_records.h"
#include "shared/bt_span_1000_code_8008b1f0.h"
#include "game/navigation_data.h"

           /* extern */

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
    arg1->x = (var_a1->x + var_v1->x) / 2.0f;
    arg1->y = (var_a1->y + var_v1->y) / 2.0f;
}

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
        return z + x * 3.0f / 8.0f;
    }
    return x + z * 3.0f / 8.0f;
}

f32 vec2Length(f32 *offset) {
    return sqrtf(offset[1] * offset[1] + offset[0] * offset[0]);
}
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
    return approxHorizontalLength(offset);
}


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
    return approxHorizontalLength(offset);
}

u16 meshPreviousCorner(u16 index) {
    u16 group = index / 3;
    u16 slot = index % 3;
    return (slot + 2) % 3 + group * 3;
}


u16 meshCornerNeighbor(u16 index) {
    return D_80135834->corners[index].neighbor;
}

s32 polygonCrossIsNegative(struct PolygonPoint *a, struct PolygonPoint *origin, struct PolygonPoint *c)
{
    f32 ay = a->x - origin->x;
    f32 ax = a->y - origin->y;
    f32 cx = c->y - origin->y;
    f32 cy = c->x - origin->x;
    return ay * cx - cy * ax < 0.0f;
}

/**
 * Find where the lines through two segments meet. Two segments on one line meet in the middle of the first.
 * @param a the start of the first segment
 * @param b its end
 * @param c the start of the second segment
 * @param d its end
 * @param out where the point goes
 * @return 0 for parallel lines, 1 otherwise
 */
inline s32 lineSegmentSideTest(PointZX *a, PointZX *b, PointZX *c, PointZX *d, PointZX *out) {
    f32 run, first, second, offset, secondOffset, x;

    run = b->x - a->x;
    if (run > 0.0f ? run < 0.01f : -run < 0.01f) {
        first = 1600000.0f;
    } else {
        first = (b->z - a->z) / run;
    }
    run = d->x - c->x;
    if (run > 0.0f ? run < 0.01f : -run < 0.01f) {
        second = 1600000.0f;
    } else {
        second = (d->z - c->z) / run;
    }
    offset = a->z - a->x * first;
    secondOffset = c->z - c->x * second;
    if (first == second) {
        if (offset == secondOffset) {
            out->x = (a->x + b->x) / 2.0f;
            out->z = (a->z + b->z) / 2.0f;
            return 1;
        }
        return 0;
    }
    run = first - second;
    x = 0.0f;
    if (run != 0.0f) {
        x = (secondOffset - offset) / run;
    }
    out->x = x;
    out->z = first * x + offset;
    return 1;
}

/**
 * Tell if two points are the same.
 * @param arg0 one point
 * @param arg1 the other point
 * @return 1 when they are, else 0
 */
inline s32 pointsEqual(struct PolygonPoint *arg0, struct PolygonPoint *arg1) {
    s32 var_v0;

    var_v0 = 0;
    if ((arg0->x == arg1->x) && (arg0->y == arg1->y)) {
        var_v0 = 1;
    }
    return var_v0;
}

/**
 * Give a stretch that is almost a point a little length.
 * @param source its lower end
 * @param target its upper end |
 */
inline void rangeSeparate(f32 *source, f32 *target)
{
    f32 value = *source;
    if (*target < value + 0.02f) {
        f32 step = 0.01f;
        *source = value - step;
        *target += step;
    }
}


/* A stretch of one axis. */
typedef struct Range {
    f32 low, high;
} Range;

/**
 * Find where two segments cross, with a little room at their ends.
 * @param a the start of the first segment
 * @param b its end
 * @param c the start of the second segment
 * @param d its end
 * @param out where the crossing goes, or NULL
 * @param shared where the number of shared ends goes, or NULL
 * @return 1 when they cross, else 0
 */
s32 lineSegmentIntersectPoint(PointZX *a, PointZX *b, PointZX *c, PointZX *d, PointZX *out, s16 *shared) {
    PointZX point;
    Range firstX, firstZ, secondX, secondZ;
    s16 corners = 0;
    s32 meets;

    if (a->x < b->x) {
        firstX.low = a->x;
    } else {
        firstX.low = b->x;
    }
    if (a->z < b->z) {
        firstZ.low = a->z;
    } else {
        firstZ.low = b->z;
    }
    if (a->x > b->x) {
        firstX.high = a->x;
    } else {
        firstX.high = b->x;
    }
    if (a->z > b->z) {
        firstZ.high = a->z;
    } else {
        firstZ.high = b->z;
    }
    if (c->x < d->x) {
        secondX.low = c->x;
    } else {
        secondX.low = d->x;
    }
    if (c->z < d->z) {
        secondZ.low = c->z;
    } else {
        secondZ.low = d->z;
    }
    if (c->x > d->x) {
        secondX.high = c->x;
    } else {
        secondX.high = d->x;
    }
    if (c->z > d->z) {
        secondZ.high = c->z;
    } else {
        secondZ.high = d->z;
    }
    rangeSeparate(&firstX.low, &firstX.high);
    rangeSeparate(&firstZ.low, &firstZ.high);
    rangeSeparate(&secondX.low, &secondX.high);
    rangeSeparate(&secondZ.low, &secondZ.high);
    if (!lineSegmentSideTest(a, b, c, d, &point)) {
        return 0;
    }
    meets = 0;
    if (firstX.low <= point.x && point.x <= firstX.high && firstZ.low <= point.z && point.z <= firstZ.high &&
        secondX.low <= point.x && point.x <= secondX.high && secondZ.low <= point.z && point.z <= secondZ.high) {
        meets = 1;
    }
    if (shared) {
        if (meets) {
            if (pointsEqual((struct PolygonPoint *)a, (struct PolygonPoint *)c)) {
                corners++;
            }
            if (pointsEqual((struct PolygonPoint *)a, (struct PolygonPoint *)d)) {
                corners++;
            }
            if (pointsEqual((struct PolygonPoint *)b, (struct PolygonPoint *)c)) {
                corners++;
            }
            if (pointsEqual((struct PolygonPoint *)b, (struct PolygonPoint *)d)) {
                corners++;
            }
        }
        *shared = corners;
    }
    if (out) {
        out->x = point.x;
        out->z = point.z;
    }
    return meets;
}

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
    center.x /= 3.0f;
    center.y /= 3.0f;
    out->x = center.x;
    out->y = center.y;
}

void meshMidpoint(PlayerPoint *a, PlayerPoint *b, PlayerPoint *middle) {
    middle->x = (a->x + b->x) / 2.0f;
    middle->z = (a->z + b->z) / 2.0f;
}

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
    return approxHorizontalLength(offset);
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
