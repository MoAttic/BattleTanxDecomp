<!-- cakeunbake:generated, do not edit by hand -->

[Prev](sound_volume.md) | [Up](../../../Home.md) | [Next](string_length.md)

# spatial_grid

Source: `src/game/sys_80076000/spatial_grid.c`

## Data

### struct SpatialHit

```c
struct SpatialHit
```

No docblock yet.

## Functions

### spatialGridInit

```c
void spatialGridInit(s32 width, s32 height);
```

No docblock yet.

### modeFlagsSet

```c
void modeFlagsSet(s32 index, u16 flags);
```

No docblock yet.

### modeFlagsClear

```c
void modeFlagsClear(s32 index, s32 flags);
```

No docblock yet.

### returnMinusOne6D00

```c
int returnMinusOne6D00(void);
```

No docblock yet.

### noopStub80106D08

```c
void noopStub80106D08(void);
```

No docblock yet.

### returnZero6D10

```c
s32 returnZero6D10(void);
```

No docblock yet.

### spatialRecordTake

```c
static inline void spatialRecordTake(s32 index);
```

Take the first free record of the grid and put it at the front of the used ones.

Parameters:

- `index`: the number of that record

### spatialRecordInsert

```c
s32 spatialRecordInsert(s32 owner, s32 x, s32 z, s32 minX, s32 maxX, s32 minZ, s32 maxZ, u16 mode, u16 heading);
```

Put a body with a turned box on the grid.

Parameters:

- `owner`: what the body belongs to
- `x`: the place along x
- `z`: the place along z
- `minX`: the lower x of the box
- `maxX`: the upper x
- `minZ`: the lower z
- `maxZ`: the upper z
- `mode`: what the body counts as
- `heading`: the heading

Returns: the number of its record, or -1 when it is off the grid or no record is free

### spatialCellIndexForPoint

```c
s32 spatialCellIndexForPoint(s32 owner, s32 x, s32 z, s32 radius, u16 mode);
```

Put a round body on the grid.

Parameters:

- `owner`: what the body belongs to
- `x`: the place along x
- `z`: the place along z
- `radius`: the radius
- `mode`: what the body counts as

Returns: the number of its record, or -1 when it is off the grid or no record is free

### returnMinusOne7168

```c
s32 returnMinusOne7168(void);
```

No docblock yet.

### spatialRecordRemove

```c
void spatialRecordRemove(s32 id);
```

Take a body off the grid and free its record.

Parameters:

- `id`: the number of its record |

### spatialSampleMotionAt

```c
void spatialSampleMotionAt(s32 id, s32 x, s32 z, u16 heading);
```

Move a body to a new place and list it in the cells that it now is in.

Parameters:

- `id`: the number of its record
- `x`: the place along x
- `z`: the place along z
- `heading`: the heading |

### noopStub80107704

```c
void noopStub80107704(void);
```

No docblock yet.

### recordCallIfValid

```c
void recordCallIfValid(s32 index, s32 a, s32 b, s32 c, s32 d);
```

No docblock yet.

### spatialRecordGetCorners

```c
void spatialRecordGetCorners(s32 arg0, void *arg1);
```

No docblock yet.

### spatialQueryBox

```c
u8 spatialQueryBox(QueryBox *box, s32 mask, struct QueryResult **results, s32 *count);
```

No docblock yet.

### spatialBodyCollidesAny

```c
u8 spatialBodyCollidesAny(s32 id, SegmentHit *results, s32 *count);
```

List the bodies that a body touches, at most 16.

Parameters:

- `id`: the number of its record
- `results`: where the hits go
- `count`: where their number goes

Returns: 1 when it touches one, else 0

### spatialQueryBodyHit

```c
s32 spatialQueryBodyHit(s32 self, QueryBox *body, u16 mask, s32 *scratch, s32 *owner);
```

No docblock yet.

### spatialCollectInRadius

```c
s32 spatialCollectInRadius(s32 x, s32 z, s32 radius, u16 mask, NearbyBody *results, s32 *count);
```

List the owners of the bodies that reach into a circle, at most 32.

Parameters:

- `x`: the middle along x
- `z`: the middle along z
- `radius`: the radius
- `mask`: the kinds of body that count
- `results`: where the owners go
- `count`: where their number goes

Returns: 1 when there is one, else 0

### squareInt

```c
static inline s32 squareInt(s32 value);
```

A number times itself.

Parameters:

- `value`: the number

Returns: its square

### spatialRayCastInt

```c
s32 spatialRayCastInt(f32 *start, f32 *end, s32 mask, SpatialHit *hit, s32 ignore);
```

Find the body nearest to the start of a line that the line meets, among all bodies.

Parameters:

- `start`: where the line starts
- `end`: where it ends
- `mask`: the kinds of body that count
- `hit`: where the hit goes
- `ignore`: the owner to leave out

Returns: 1 when it meets one, else 0

### cellsAcross

```c
static inline f32 cellsAcross(f32 distance);
```

How many half cells a distance goes across.

Parameters:

- `distance`: the distance, of either sign

Returns: the number, not rounded

### spatialRayCast

```c
s32 spatialRayCast(f32 *start, f32 *end, s32 mask, SpatialHit *hit, s32 ignore);
```

No docblock yet.

### spatialQuerySweep

```c
u8 spatialQuerySweep(QueryBox *body, s32 self, u16 mask, f32 *delta, f32 *out, s32 arg5, s32 arg6, s32 *owner);
```

No docblock yet.

### spatialIndexGetCorners

```c
void spatialIndexGetCorners(s32 index, PointZX *out);
```

No docblock yet.

### integerSqrt

```c
s32 integerSqrt(u32 arg0);
```

No docblock yet.

### areaBoxInit

```c
void areaBoxInit(AreaBox *box, s32 x, s32 y, s32 minA, s32 maxA, s32 minB, s32 maxB, u16 flags);
```

No docblock yet.

### recordSetThree

```c
void recordSetThree(QueryBox *record, int a, int b, int c);
```

No docblock yet.

### spatialRecordSetBounds

```c
void spatialRecordSetBounds(QueryRecord *record, s32 minZ, s32 maxZ, s32 minX, s32 maxX);
```

No docblock yet.

### spatialRotateToBox

```c
static inline void spatialRotateToBox(QueryBox *box, f32 dx, f32 dz, f32 *localZ, f32 *localX);
```

Turn an offset by the heading of a box, unless the box is not turned.

Parameters:

- `box`: the box
- `dx`: the offset along x
- `dz`: the offset along z
- `localZ`: where the turned z goes
- `localX`: where the turned x goes

### spatialBoxToLocal

```c
s32 spatialBoxToLocal(s32 x, s32 z, QueryBox *box);
```

No docblock yet.

### spatialRayCastBoxSweep

```c
s32 spatialRayCastBoxSweep(f32 *start, f32 *end, struct QueryBox *box, f32 *point, f32 *normal);
```

No docblock yet.

### spatialBoxGetCorners

```c
void spatialBoxGetCorners(void *source, void *output);
```

No docblock yet.

### spatialBoxesSeparated

```c
s32 spatialBoxesSeparated(struct QueryBox *dst, struct QueryBox *base, struct QueryBox *other);
```

No docblock yet.

### spatialBoxesCollide

```c
s32 spatialBoxesCollide(QueryBox *a, QueryBox *b, f32 *normal);
```

No docblock yet.

---

## Related

- Uses: [sys_80076000](../../../include/game/sys_80076000.md), [bt_common_types_d507c48987bb](../../../include/shared/bt_common_types_d507c48987bb.md), [bt_records](../../../include/shared/bt_records.md), [bt_span_1000_code_80091a60](../../../include/shared/bt_span_1000_code_80091a60.md)
- Used By: none
- Related Blobs: none
