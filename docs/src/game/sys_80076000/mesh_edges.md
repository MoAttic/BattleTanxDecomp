<!-- cakeunbake:generated, do not edit by hand -->

[Prev](member_getter.md) | [Up](../../../Home.md) | [Next](mesh_load_level.md)

# mesh_edges

Source: `src/game/sys_80076000/mesh_edges.c`

## Data

### struct Range

```c
struct Range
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
inline s32 lineSegmentSideTest(PointZX *a, PointZX *b, PointZX *c, PointZX *d, PointZX *out);
```

Find where the lines through two segments meet. Two segments on one line meet in the middle of the first.

Parameters:

- `a`: the start of the first segment
- `b`: its end
- `c`: the start of the second segment
- `d`: its end
- `out`: where the point goes

Returns: 0 for parallel lines, 1 otherwise

### pointsEqual

```c
inline s32 pointsEqual(struct PolygonPoint *arg0, struct PolygonPoint *arg1);
```

Tell if two points are the same.

Parameters:

- `arg0`: one point
- `arg1`: the other point

Returns: 1 when they are, else 0

### rangeSeparate

```c
inline void rangeSeparate(f32 *source, f32 *target);
```

Give a stretch that is almost a point a little length.

Parameters:

- `source`: its lower end
- `target`: its upper end |

### lineSegmentIntersectPoint

```c
s32 lineSegmentIntersectPoint(PointZX *a, PointZX *b, PointZX *c, PointZX *d, PointZX *out, s16 *shared);
```

Find where two segments cross, with a little room at their ends.

Parameters:

- `a`: the start of the first segment
- `b`: its end
- `c`: the start of the second segment
- `d`: its end
- `out`: where the crossing goes, or NULL
- `shared`: where the number of shared ends goes, or NULL

Returns: 1 when they cross, else 0

### meshCellCentroid

```c
void meshCellCentroid(const MeshCorner *cell, struct PolygonPoint *out);
```

No docblock yet.

### meshMidpoint

```c
void meshMidpoint(PlayerPoint *a, PlayerPoint *b, PlayerPoint *middle);
```

No docblock yet.

### edgeLength

```c
static inline f32 edgeLength(f32 *a, f32 *b);
```

No docblock yet.

### edgeNormalizeScaled

```c
void edgeNormalizeScaled(f32 *from, f32 *to, f32 scale, f32 *out);
```

No docblock yet.

### meshEdgeVertices

```c
void meshEdgeVertices(s32 index, u16 *first, u16 *second);
```

No docblock yet.

### meshVertex

```c
static inline struct PolygonPoint *meshVertex(u16 *index);
```

No docblock yet.

### meshCornerEdgeVertices

```c
void meshCornerEdgeVertices(u16 corner, struct PolygonPoint **start, struct PolygonPoint **end);
```

No docblock yet.

### meshDisableKind

```c
void meshDisableKind(u8 kind);
```

No docblock yet.

### meshCellEnabled

```c
u8 meshCellEnabled(u16 cell);
```

No docblock yet.

### byteAnd

```c
s32 byteAnd(s32 arg0, s32 arg1);
```

No docblock yet.

---

## Related

- Uses: [abi](../../../include/PR/abi.md), [ai_commands](../../../include/game/ai_commands.md), [horizontal_length](../../../include/game/horizontal_length.md), [sys_80076000](../../../include/game/sys_80076000.md), [bt_navigation_mesh](../../../include/shared/bt_navigation_mesh.md), [bt_player](../../../include/shared/bt_player.md), [bt_records](../../../include/shared/bt_records.md), [bt_span_1000_code_8008b1f0](../../../include/shared/bt_span_1000_code_8008b1f0.md), [bt_span_1000_code_80091a60](../../../include/shared/bt_span_1000_code_80091a60.md)
- Used By: none
- Related Blobs: none
