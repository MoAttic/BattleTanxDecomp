<!-- cakeunbake:generated, do not edit by hand -->

[Prev](vec3_copy.md) | [Up](../../../Home.md) | [Next](vertex_color_scale.md)

# vector_distance

Source: `src/game/sys_80076000/vector_distance.c`

## Data

### struct Record800E0EFCA

```c
struct Record800E0EFCA
```

No docblock yet.

## Functions

### meshEdgeMidpointPoint

```c
void meshEdgeMidpointPoint(s32 arg0, struct PolygonPoint *arg1);
```

No docblock yet.

### vectorLengthApprox

```c
f32 vectorLengthApprox(f32 *offset);
```

No docblock yet.

### vec2Length

```c
f32 vec2Length(f32 *offset);
```

No docblock yet.

### pointDistanceApprox

```c
f32 pointDistanceApprox(f32 *a, f32 *b);
```

No docblock yet.

### positionDistanceApprox

```c
f32 positionDistanceApprox(void *from, void *to);
```

No docblock yet.

### meshPreviousCorner

```c
u16 meshPreviousCorner(u16 index);
```

No docblock yet.

### meshCornerNeighbor

```c
u16 meshCornerNeighbor(u16 index);
```

No docblock yet.

### polygonCrossIsNegative

```c
s32 polygonCrossIsNegative(struct PolygonPoint *a, struct PolygonPoint *origin, struct PolygonPoint *c);
```

No docblock yet.

### lineSegmentSideTest

```c
s32 lineSegmentSideTest(void *arg0, void *arg1, void *arg2, void *arg3, void *arg4);
```

No docblock yet.

### pointsEqual

```c
s32 pointsEqual(struct PolygonPoint *arg0, struct PolygonPoint *arg1);
```

No docblock yet.

### rangeSeparate

```c
void rangeSeparate(f32 *source, f32 *target);
```

No docblock yet.

### lineSegmentIntersectPoint

```c
s32 lineSegmentIntersectPoint(void *arg0, void *arg1, void *arg2, void *arg3, void *arg4, s16 *arg5);
```

No docblock yet.

### meshCellCentroid

```c
void meshCellCentroid(const MeshCorner *cell, struct PolygonPoint *out);
```

No docblock yet.

---

## Related

- Uses: [ai_commands](../../../include/game/ai_commands.md), [horizontal_length](../../../include/game/horizontal_length.md), [mapped_data](../../../include/game/mapped_data.md), [sys_80076000](../../../include/game/sys_80076000.md), [bt_navigation_mesh](../../../include/shared/bt_navigation_mesh.md), [bt_span_1000_code_80091a60](../../../include/shared/bt_span_1000_code_80091a60.md), [code_800e0b00](../../../include/span_1000/code_800e0b00.md), [code_800e9538](../../../include/span_1000/code_800e9538.md)
- Used By: none
- Related Blobs: none
