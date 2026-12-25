<!-- cakeunbake:generated, do not edit by hand -->

[Prev](effect_contact.md) | [Up](../../../Home.md) | [Next](effect_falling_debris.md)

# effect_debris_burst

Source: `src/game/sys_80076000/effect_debris_burst.c`

## Data

### struct BoundsCommand

```c
struct BoundsCommand
```

No docblock yet.

## Functions

### spawnEffectKind08

```c
static inline s32 spawnEffectKind08(Vec3f *position, Vec3f *direction, s16 arg2, s16 arg3, u16 arg4, f32 scale, s32 arg6, u8 arg7, f32 arg8, s32 arg9);
```

No docblock yet.

### effectSpawnDebrisBurst

```c
void effectSpawnDebrisBurst(Vec3f *position, s32 count, f32 scale, s32 arg3);
```

No docblock yet.

### effectKind10SpawnDebris

```c
void effectKind10SpawnDebris(void *arg0, s32 arg1, u16 arg2, f32 arg3, f32 arg4, f32 arg5, s32 arg6);
```

No docblock yet.

### vertexBoundsExtend

```c
void vertexBoundsExtend(f32 *max, f32 *min, FrameVertex *vertices, s32 count);
```

No docblock yet.

### effectKind11ComputeBounds

```c
void effectKind11ComputeBounds(void *arg0, void *arg1, f32 *arg2);
```

No docblock yet.

### effectSpawnKind11

```c
void effectSpawnKind11(f32 *arg0, s32 arg1, s32 arg2, s32 arg3, s32 angleX, s32 angleY, s32 angleZ, s32 arg7, s32 arg8, s32 arg9, f32 arg10, void *part, s32 arg12, s32 arg13);
```

No docblock yet.

### effectUpdateEmber

```c
void effectUpdateEmber(Unknown8008FB1C *d, s32 *state);
```

No docblock yet.

### objectDrawTransformed

```c
void objectDrawTransformed(Unknown8008FC9CPart1 *obj);
```

No docblock yet.

### effectKind12Update

```c
void effectKind12Update(QueryObject *object, s32 *state);
```

Update the debris burst effect of a query object.

Behavior:

- Read the option flags and heading of the object. Depending on the flags, spawn the burst effect, query the nearby results and broadcast the burst radius to them.

### effectSpawnSpinBurst

```c
void effectSpawnSpinBurst(f32 *arg0, s32 count);
```

No docblock yet.

### effectSpawnModelDebris

```c
void effectSpawnModelDebris(s32 arg0, f32 *arg1, u16 arg2, s32 arg3, u16 arg4, u16 arg5, s32 arg6);
```

No docblock yet.

### effectSpawnModelDebrisAt

```c
void effectSpawnModelDebrisAt(s32 sound, f32 *position, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6);
```

No docblock yet.

### effectSpawnKind12

```c
s32 effectSpawnKind12(s32 arg0, s32 arg1, s32 arg2, u16 arg3, s32 arg4, s32 arg5, s32 arg6, s32 arg7, s8 arg8);
```

No docblock yet.

### effectFillReport

```c
void effectFillReport(Unknown800908CC *effect, void *unused1, void *unused2, Unknown800A0908Part1 *report);
```

No docblock yet.

### effectAimAtTarget

```c
void effectAimAtTarget(Unknown800908F0 *entity, s32 unused, f32 *target);
```

No docblock yet.

### effectAimAtPoint

```c
void effectAimAtPoint(Unknown80090A0C *mover, s32 unused, Unknown80090A0CPart1 *point);
```

No docblock yet.

---

## Related

- Uses: [abi](../../../include/PR/abi.md), [mapped_data](../../../include/game/mapped_data.md), [sys_80076000](../../../include/game/sys_80076000.md), [bt_records](../../../include/shared/bt_records.md), [bt_span_1000_code_800824e4](../../../include/shared/bt_span_1000_code_800824e4.md), [bt_span_1000_code_8008b1f0](../../../include/shared/bt_span_1000_code_8008b1f0.md), [bt_span_1000_code_8008f248](../../../include/shared/bt_span_1000_code_8008f248.md), [code_8008f4ec](../../../include/span_1000/code_8008f4ec.md), [code_800e9538](../../../include/span_1000/code_800e9538.md)
- Used By: none
- Related Blobs: none
