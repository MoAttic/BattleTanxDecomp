<!-- cakeunbake:generated, do not edit by hand -->

[Prev](screen_transition.md) | [Up](../../../Home.md) | [Next](segment_intersect_point.md)

# segment_intersect

Source: `src/game/sys_80076000/segment_intersect.c`

## Data

None.

## Functions

### intersectSegments2d

```c
static inline s32 intersectSegments2d(struct PolygonPoint a, struct PolygonPoint b, struct PolygonPoint c, struct PolygonPoint d, struct PolygonPoint *out);
```

No docblock yet.

### segmentIntersectDelta

```c
s32 segmentIntersectDelta(struct PolygonPoint a, struct PolygonPoint b, struct PolygonPoint c, struct PolygonPoint d, struct PolygonPoint *delta, struct PolygonPoint *hit);
```

No docblock yet.

### spatialSegmentRectIntersect

```c
s32 spatialSegmentRectIntersect(f64 *bounds, struct PolygonPoint *corners, struct PolygonPoint *delta, struct PolygonPoint *contact, struct PolygonPoint *normal);
```

Moves a turned box along an offset until it touches an upright box.

Parameters:

- `bounds`: the left, right, top and bottom of the standing box
- `corners`: the four corners of the moving box, from the leftmost over the top
- `delta`: the offset, cut at the contact
- `contact`: gets the place of the contact
- `normal`: gets the direction the standing box pushes to

Returns: 0 for no contact, 1 for a corner of the standing box, 2 for one of its sides

### rectGetSortedCorners

```c
void rectGetSortedCorners(QueryBox *rect, PointZX *out);
```

No docblock yet.

### rotatePoint

```c
static inline void rotatePoint(PointZX *in, f32 sine, f32 cosine, PointZX *out);
```

Turn a ground point by a heading given as sine and cosine.

Parameters:

- `in`: the point
- `sine`: the sine
- `cosine`: the cosine
- `out`: where the result goes

### spatialRayCastRectSweep

```c
u8 spatialRayCastRectSweep(QueryBox *body, f32 *delta, QueryBox *other, s32 arg3, s32 arg4);
```

Sweep a turned box along an offset against another turned box, in the frame of the other one.

Parameters:

- `body`: the moving box
- `delta`: the offset, cut at the contact
- `other`: the standing box
- `arg3`: where the contact goes
- `arg4`: where the normal goes

Returns: 1 when they touch

---

## Related

- Uses: [sys_80076000](../../../include/game/sys_80076000.md), [bt_records](../../../include/shared/bt_records.md), [bt_span_1000_code_80091a60](../../../include/shared/bt_span_1000_code_80091a60.md)
- Used By: none
- Related Blobs: none
