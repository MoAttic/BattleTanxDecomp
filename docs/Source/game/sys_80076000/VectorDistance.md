<!-- cakeunbake:generated, do not edit by hand -->

[Prev](Vec3Copy) | [Up](Home) | [Next](VertexColorScale)

# VectorDistance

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

- Uses: [AiCommands](AiCommands), [BtNavigationMesh](BtNavigationMesh), [BtSpan1000Code80091A60](BtSpan1000Code80091A60), [Code800E0B00](Code800E0B00), [Code800E9538](Code800E9538), [HorizontalLength](HorizontalLength), [MappedData](MappedData), [Sys80076000](Sys80076000)
- Used By: none
- Related Blobs: none
