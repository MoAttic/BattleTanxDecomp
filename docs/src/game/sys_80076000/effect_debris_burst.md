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

Create a flying debris model.

Parameters:

- `position`: where it starts
- `direction`: its direction, before scaling
- `arg2`: the angle about x
- `arg3`: the angle about y
- `arg4`: the angle about z
- `scale`: the speed scale
- `arg6`: which model
- `arg7`: the flags
- `arg8`: the size of the model
- `arg9`: the animation frame

Returns: 0, or -1 when no effect is free

### effectSpawnDebrisBurst

```c
void effectSpawnDebrisBurst(Vec3f *position, s32 count, f32 scale, s32 arg3);
```

No docblock yet.

### effectKind10SpawnDebris

```c
void effectKind10SpawnDebris(PointZX *corners, s32 count, u16 heading, f32 bottom, f32 top, f32 scale, s32 model);
```

Throw debris from random points of a ground quad.

Parameters:

- `corners`: the corners of the quad
- `count`: how many pieces
- `heading`: the middle of the directions
- `bottom`: the lowest start height
- `top`: the highest start height
- `scale`: the speed scale
- `model`: which model |

### vertexBoundsExtend

```c
void vertexBoundsExtend(f32 *max, f32 *min, FrameVertex *vertices, s32 count);
```

No docblock yet.

### effectKind11ComputeBounds

```c
inline void effectKind11ComputeBounds(Scene *scene, SceneModelPart *part, f32 *center);
```

Find the center of the box around a model part.

Parameters:

- `scene`: the scene
- `part`: the model part
- `center`: where the center goes |

### effectSpawnKind11

```c
s32 effectSpawnKind11(f32 *position, u16 roll, u16 heading, u16 pitch, u16 spinX, u16 spinY, u16 spinZ, u16 direction, u16 coneMax, u16 coneMin, f32 speed, SceneModelPart *part, s32 frame, u8 flags);
```

Throw one tumbling piece of a model.

Parameters:

- `position`: the origin of the model
- `roll`: the angle about z
- `heading`: the angle about y
- `pitch`: the angle about x
- `spinX`: the turn per frame about x
- `spinY`: the turn per frame about y
- `spinZ`: the turn per frame about z
- `direction`: the middle of the ground directions
- `coneMax`: the widest angle from straight up
- `coneMin`: the narrowest angle from straight up
- `speed`: the ground speed scale
- `part`: the model part, or NULL for none
- `frame`: the animation frame
- `flags`: bit 1 leaves a trail, bit 3 makes it fall slowly

Returns: 0, or -1 when no effect is free

### effectUpdateEmber

```c
void effectUpdateEmber(EffectKind11 *d, s32 *state);
```

No docblock yet.

### objectDrawTransformed

```c
void objectDrawTransformed(EffectKind11 *obj);
```

No docblock yet.

### effectKind12Update

```c
void effectKind12Update(EffectKind12 *effect, s32 *state);
```

Break a map object apart: blast, sound, and one flying piece for each part of its broken model.

Parameters:

- `effect`: the effect
- `state`: where the new state of the effect goes |

### effectSpawnSpinBurst

```c
void effectSpawnSpinBurst(f32 *arg0, s32 count);
```

No docblock yet.

### effectSpawnModelDebris

```c
void effectSpawnModelDebris(s32 model, f32 *position, u16 roll, u16 heading, u16 pitch, u16 direction, s32 frame);
```

Throw every part of a model in one direction.

Parameters:

- `model`: which model
- `position`: the origin of the model
- `roll`: the angle about z
- `heading`: the angle about y
- `pitch`: the angle about x
- `direction`: the ground direction
- `frame`: the animation frame |

### effectSpawnModelDebrisAt

```c
void effectSpawnModelDebrisAt(s32 model, f32 *position, u16 roll, u16 heading, u16 pitch, s32 frame, u8 flags);
```

Throw every part of a model up and to all sides.

Parameters:

- `model`: which model
- `position`: the origin of the model
- `roll`: the angle about z
- `heading`: the angle about y
- `pitch`: the angle about x
- `frame`: the animation frame
- `flags`: the flags of each piece, or 0 for a trail on one in eight |

### effectSpawnKind12

```c
s32 effectSpawnKind12(s32 arg0, s32 arg1, s32 arg2, u16 arg3, s32 arg4, s32 arg5, s32 arg6, s32 arg7, s8 arg8);
```

No docblock yet.

### effectFillReport

```c
void effectFillReport(EffectKind12 *effect, void *unused1, void *unused2, PositionReport *report);
```

No docblock yet.

### effectAimAtTarget

```c
void effectAimAtTarget(EffectKind12 *entity, s32 unused, f32 *target);
```

No docblock yet.

### effectAimAtPoint

```c
void effectAimAtPoint(EffectKind12 *mover, s32 unused, PointZX *point);
```

No docblock yet.

---

## Related

- Uses: [abi](../../../include/PR/abi.md), [sys_80076000](../../../include/game/sys_80076000.md), [bt_records](../../../include/shared/bt_records.md), [bt_span_1000_code_800824e4](../../../include/shared/bt_span_1000_code_800824e4.md), [bt_span_1000_code_8008b1f0](../../../include/shared/bt_span_1000_code_8008b1f0.md), [bt_span_1000_code_8008f248](../../../include/shared/bt_span_1000_code_8008f248.md)
- Used By: none
- Related Blobs: none
