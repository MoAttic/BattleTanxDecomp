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

### pointPair

```c
static struct PolygonPoint pointPair(f32 y, f32 x);
```

No docblock yet.

### spatialSegmentRectIntersect

```c
s32 spatialSegmentRectIntersect(void *arg0, void *arg1, void *arg2, void *arg3, void *arg4);
```

No docblock yet.

### rectGetSortedCorners

```c
void rectGetSortedCorners(Unknown8010B740Part1 *rect, Unknown8010B740 *out);
```

No docblock yet.

### spatialRayCastRectSweep

```c
u8 spatialRayCastRectSweep(QueryBox *body, f32 *delta, QueryBox *other, s32 arg3, s32 arg4);
```

No docblock yet.

---

## Related

- Uses: [sys_80076000](../../../include/game/sys_80076000.md), [bt_records](../../../include/shared/bt_records.md), [bt_span_1000_code_80091a60](../../../include/shared/bt_span_1000_code_80091a60.md)
- Used By: none
- Related Blobs: none
