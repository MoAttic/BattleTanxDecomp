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

/* The sides of the standing box, in the order of its bounds. */
enum { SIDE_LEFT, SIDE_RIGHT, SIDE_TOP, SIDE_BOTTOM };

/* The corners of the moving box, turned: rectGetSortedCorners starts at the leftmost and goes around over the top. */
enum { CORNER_LEFT, CORNER_TOP, CORNER_RIGHT, CORNER_BOTTOM };

/* Reports a hit and leaves the function when the way of a corner of the standing box, from `from` to `to`, crosses the edge
 * between two corners of the moving box. */
#define TEST_CORNER(first, second, normalY, normalX) \
    if (segmentIntersectPoint(corners[first], corners[second], from, to, &hit) == 1) { \
        delta->x = to.x - hit.x; \
        delta->y = to.y - hit.y; \
        contact->x = hit.x; \
        contact->y = hit.y; \
        normal->x = normalX; \
        normal->y = normalY; \
        return 1; \
    }

/**
 * Moves a turned box along an offset until it touches an upright box.
 * @param bounds the left, right, top and bottom of the standing box
 * @param corners the four corners of the moving box, from the leftmost over the top
 * @param delta the offset, cut at the contact
 * @param contact gets the place of the contact
 * @param normal gets the direction the standing box pushes to
 * @return 0 for no contact, 1 for a corner of the standing box, 2 for one of its sides
 */
s32 spatialSegmentRectIntersect(f64 *bounds, struct PolygonPoint *corners, struct PolygonPoint *delta, struct PolygonPoint *contact,
                                struct PolygonPoint *normal) {
    struct PolygonPoint from;
    struct PolygonPoint to;
    struct PolygonPoint hit;

    if (corners[CORNER_RIGHT].x < bounds[SIDE_LEFT]) {
        f64 cross;

        if (delta->x <= 0.0 || corners[CORNER_RIGHT].x + delta->x < bounds[SIDE_LEFT]) {
            return 0;
        }
        cross = (bounds[SIDE_LEFT] - corners[CORNER_RIGHT].x) * delta->y;
        if ((bounds[SIDE_TOP] - corners[CORNER_RIGHT].y) * delta->x < cross || cross < (bounds[SIDE_BOTTOM] - corners[CORNER_RIGHT].y) * delta->x) {
            from.x = bounds[SIDE_LEFT] - delta->x;
            from.y = bounds[SIDE_TOP] - delta->y;
            to.x = bounds[SIDE_LEFT];
            to.y = bounds[SIDE_TOP];
            TEST_CORNER(CORNER_BOTTOM, CORNER_RIGHT, 0.707f, -0.707f);
            from.y = bounds[SIDE_BOTTOM] - delta->y;
            to.y = bounds[SIDE_BOTTOM];
            TEST_CORNER(CORNER_RIGHT, CORNER_TOP, -0.707f, -0.707f);
            return 0;
        }
        delta->y = cross / delta->x;
        delta->x = bounds[SIDE_LEFT] - corners[CORNER_RIGHT].x;
        contact->x = bounds[SIDE_LEFT];
        contact->y = corners[CORNER_RIGHT].y + delta->y;
        normal->x = -1.0f;
        normal->y = 0.0f;
        return 2;
    }
    if (corners[CORNER_LEFT].x > bounds[SIDE_RIGHT]) {
        f64 cross;

        if (delta->x >= 0.0 || corners[CORNER_LEFT].x + delta->x > bounds[SIDE_RIGHT]) {
            return 0;
        }
        cross = (bounds[SIDE_RIGHT] - corners[CORNER_LEFT].x) * delta->y;
        if ((bounds[SIDE_TOP] - corners[CORNER_LEFT].y) * delta->x > cross || cross > (bounds[SIDE_BOTTOM] - corners[CORNER_LEFT].y) * delta->x) {
            from.x = bounds[SIDE_RIGHT] - delta->x;
            from.y = bounds[SIDE_TOP] - delta->y;
            to.x = bounds[SIDE_RIGHT];
            to.y = bounds[SIDE_TOP];
            TEST_CORNER(CORNER_LEFT, CORNER_BOTTOM, 0.707f, 0.707f);
            from.y = bounds[SIDE_BOTTOM] - delta->y;
            to.y = bounds[SIDE_BOTTOM];
            TEST_CORNER(CORNER_TOP, CORNER_LEFT, -0.707f, 0.707f);
            return 0;
        }
        delta->y = cross / delta->x;
        delta->x = bounds[SIDE_RIGHT] - corners[CORNER_LEFT].x;
        contact->x = bounds[SIDE_RIGHT];
        contact->y = corners[CORNER_LEFT].y + delta->y;
        normal->x = 1.0f;
        normal->y = 0.0f;
        return 2;
    }
    if (corners[CORNER_BOTTOM].y > bounds[SIDE_TOP]) {
        f64 cross;

        if (delta->y >= 0.0 || corners[CORNER_BOTTOM].y + delta->y > bounds[SIDE_TOP]) {
            return 0;
        }
        cross = (bounds[SIDE_TOP] - corners[CORNER_BOTTOM].y) * delta->x;
        if ((bounds[SIDE_LEFT] - corners[CORNER_BOTTOM].x) * delta->y < cross || cross < (bounds[SIDE_RIGHT] - corners[CORNER_BOTTOM].x) * delta->y) {
            from.x = bounds[SIDE_LEFT] - delta->x;
            from.y = bounds[SIDE_TOP] - delta->y;
            to.x = bounds[SIDE_LEFT];
            to.y = bounds[SIDE_TOP];
            TEST_CORNER(CORNER_BOTTOM, CORNER_RIGHT, 0.707f, -0.707f);
            from.x = bounds[SIDE_RIGHT] - delta->x;
            to.x = bounds[SIDE_RIGHT];
            TEST_CORNER(CORNER_LEFT, CORNER_BOTTOM, 0.707f, 0.707f);
            return 0;
        }
        delta->x = cross / delta->y;
        delta->y = bounds[SIDE_TOP] - corners[CORNER_BOTTOM].y;
        contact->x = corners[CORNER_BOTTOM].x + delta->x;
        contact->y = bounds[SIDE_TOP];
        normal->x = 0.0f;
        normal->y = 1.0f;
        return 2;
    }
    if (corners[CORNER_TOP].y < bounds[SIDE_BOTTOM]) {
        f64 cross;

        if (delta->y <= 0.0 || corners[CORNER_TOP].y + delta->y < bounds[SIDE_BOTTOM]) {
            return 0;
        }
        cross = (bounds[SIDE_BOTTOM] - corners[CORNER_TOP].y) * delta->x;
        if ((bounds[SIDE_LEFT] - corners[CORNER_TOP].x) * delta->y > cross || cross > (bounds[SIDE_RIGHT] - corners[CORNER_TOP].x) * delta->y) {
            from.x = bounds[SIDE_LEFT] - delta->x;
            from.y = bounds[SIDE_BOTTOM] - delta->y;
            to.x = bounds[SIDE_LEFT];
            to.y = bounds[SIDE_BOTTOM];
            TEST_CORNER(CORNER_RIGHT, CORNER_TOP, -0.707f, -0.707f);
            from.x = bounds[SIDE_RIGHT] - delta->x;
            to.x = bounds[SIDE_RIGHT];
            TEST_CORNER(CORNER_TOP, CORNER_LEFT, -0.707f, 0.707f);
            return 0;
        }
        delta->x = cross / delta->y;
        delta->y = bounds[SIDE_BOTTOM] - corners[CORNER_TOP].y;
        contact->x = corners[CORNER_TOP].x + delta->x;
        contact->y = bounds[SIDE_BOTTOM];
        normal->x = 0.0f;
        normal->y = -1.0f;
        return 2;
    }
    to.x = bounds[SIDE_LEFT];
    to.y = bounds[SIDE_BOTTOM];
    from.x = to.x - delta->x;
    from.y = to.y - delta->y;
    TEST_CORNER(CORNER_RIGHT, CORNER_TOP, -0.707f, -0.707f);
    to.y = bounds[SIDE_TOP];
    from.y = to.y - delta->y;
    TEST_CORNER(CORNER_BOTTOM, CORNER_RIGHT, 0.707f, -0.707f);
    to.x = bounds[SIDE_RIGHT];
    from.x = to.x - delta->x;
    TEST_CORNER(CORNER_LEFT, CORNER_BOTTOM, 0.707f, 0.707f);
    to.y = bounds[SIDE_BOTTOM];
    from.y = to.y - delta->y;
    TEST_CORNER(CORNER_TOP, CORNER_LEFT, -0.707f, 0.707f);
    return 0;
}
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
 * @param cosine the cosine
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
    if (spatialSegmentRectIntersect(bounds, (struct PolygonPoint *)corners, (struct PolygonPoint *)&local, (struct PolygonPoint *)arg3,
                                    (struct PolygonPoint *)&normal)) {
        rotatePoint(&local, sine, cosine, (PointZX *)delta);
        rotatePoint(&normal, sine, cosine, out);
        return 1;
    }
    return 0;
}
