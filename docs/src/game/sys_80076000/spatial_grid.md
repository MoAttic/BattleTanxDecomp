<!-- cakeunbake:generated, do not edit by hand -->

[Prev](sound_volume.md) | [Up](../../../Home.md) | [Next](squad_routes.md)

# spatial_grid

Source: `src/game/sys_80076000/spatial_grid.c`

## Data

### struct ContactResult

```c
struct ContactResult
```

No docblock yet.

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

### spatialRecordInsert

```c
s32 spatialRecordInsert(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6, u16 arg7, u16 arg8);
```

No docblock yet.

### spatialCellIndexForPoint

```c
s32 spatialCellIndexForPoint(s32 arg0, s16 arg1, s16 arg2, s16 arg3, u16 arg4);
```

No docblock yet.

### returnMinusOne7168

```c
s32 returnMinusOne7168(void);
```

No docblock yet.

### spatialRecordRemove

```c
void spatialRecordRemove(s32 index);
```

No docblock yet.

### spatialSampleMotionAt

```c
void spatialSampleMotionAt(s32 motion, s32 x, s32 z, u16 value);
```

No docblock yet.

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
u8 spatialBodyCollidesAny(s32 id, ContactResult *results, s32 *count);
```

No docblock yet.

### spatialQueryBodyHit

```c
s32 spatialQueryBodyHit(s32 self, Unknown80107F14 *body, u16 mask, s32 *scratch, s32 *owner);
```

No docblock yet.

### spatialCollectInRadius

```c
s32 spatialCollectInRadius(s32 x, s32 z, s32 radius, s32 mask, u32 *results, s32 *count);
```

No docblock yet.

### spatialRayCastInt

```c
s32 spatialRayCastInt(f32 *start, f32 *end, s32 mask, SpatialHit *hit, s32 ignore);
```

No docblock yet.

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
void spatialIndexGetCorners(s32 index, Unknown80108E74Part1 *out);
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
void recordSetThree(Record *record, int a, int b, int c);
```

No docblock yet.

### spatialRecordSetBounds

```c
void spatialRecordSetBounds(QueryRecord *record, s32 minZ, s32 maxZ, s32 minX, s32 maxX);
```

No docblock yet.

### spatialBoxToLocal

```c
s32 spatialBoxToLocal(s16 x, s16 z, QueryBox *box);
```

No docblock yet.

### spatialRayCastBoxSweep

```c
s32 spatialRayCastBoxSweep(f32 *arg0, f32 *arg1, struct QueryBox *arg2, f32 *arg3, f32 *arg4);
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

- Uses: [mapped_data](../../../include/game/mapped_data.md), [sys_80076000](../../../include/game/sys_80076000.md), [bt_common_types_d507c48987bb](../../../include/shared/bt_common_types_d507c48987bb.md), [bt_records](../../../include/shared/bt_records.md), [bt_span_1000_code_80091a60](../../../include/shared/bt_span_1000_code_80091a60.md), [code_80077930](../../../include/span_1000/code_80077930.md), [code_800e9538](../../../include/span_1000/code_800e9538.md), [code_80107b44](../../../include/span_1000/code_80107b44.md)
- Used By: none
- Related Blobs: none
