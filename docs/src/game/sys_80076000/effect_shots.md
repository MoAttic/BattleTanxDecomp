<!-- cakeunbake:generated, do not edit by hand -->

[Prev](effect_profile_sprite.md) | [Up](../../../Home.md) | [Next](effect_slot_lists.md)

# effect_shots

Source: `src/game/sys_80076000/effect_shots.c`

## Data

None.

## Functions

### sceneTableEntryResolve

```c
inline s32 sceneTableEntryResolve(void);
```

The display list of the marks that shots leave on walls.

Returns: TODO

### effectKind02Update

```c
void effectKind02Update(EffectHeader *header, s32 *state);
```

Move a shell on, and settle what it hits.

Parameters:

- `header`: the shell
- `state`: where the new state of the effect goes |

### effectPlaceModelKindA

```c
void effectPlaceModelKindA(void *arg0);
```

No docblock yet.

### effectSpawnKind02

```c
s32 effectSpawnKind02(f32 *pos, f32 *velocity, f32 *acceleration, s16 heading, u8 player, u8 damage, u16 mode, u16 trailVariant, s32 ignored, u8 direct);
```

No docblock yet.

### effectKind16Update

```c
void effectKind16Update(EffectKind16 *effect, s32 *state);
```

Move a missile on, steer it by the pad of its player, and settle what it hits.

Parameters:

- `effect`: the missile
- `state`: where the new state of the effect goes |

### effectDrawKind16Model

```c
void effectDrawKind16Model(void *object);
```

No docblock yet.

### effectSpawnKind16

```c
EffectKind16 *effectSpawnKind16(Vec3f *pos, f32 speed, u16 angle, u8 player, u8 damage, u16 arg5, u8 useLocalPoints, Vec3f *start, Vec3f *end, s32 arg9, s16 arg10);
```

No docblock yet.

### recordBuildRotationMatrix

```c
void recordBuildRotationMatrix(EffectKind16 *record, s32 unused1, s32 unused2, void *target);
```

No docblock yet.

### recordBuildRotationMatrixIfEnabled

```c
void recordBuildRotationMatrixIfEnabled(EffectKind16 *record, s32 unused, s32 enabled, s32 unused3, void *target);
```

No docblock yet.

### effectSpawnRay

```c
inline s32 effectSpawnRay(Vec3f *origin, PointZX *direction, f32 speed, s16 angle, u8 player, u8 damage, u16 mode, u16 trailVariant, s32 owner, u8 enabled);
```

Fire a ray that keeps its speed, and find out how far it can go.

Parameters:

- `origin`: where it starts
- `direction`: the velocity over the ground
- `speed`: the speed
- `angle`: the heading
- `player`: who fires it
- `damage`: the damage
- `mode`: 1 for a drawn shot, else a trail
- `trailVariant`: which trail
- `owner`: the owner to leave out
- `enabled`: nonzero when a player's own unit fires it

Returns: 0, or -1 when no effect is free

### effectKind22Update

```c
void effectKind22Update(EffectHeader *header, s32 *state);
```

Move a ray on, and settle what it hits; a mirror sends off a new one.

Parameters:

- `header`: the ray
- `state`: where the new state of the effect goes |

### effectPlaceModelKindB

```c
void effectPlaceModelKindB(void *arg0);
```

No docblock yet.

---

## Related

- Uses: [abi](../../../include/PR/abi.md), [sys_80076000](../../../include/game/sys_80076000.md), [bt_records](../../../include/shared/bt_records.md), [bt_span_1000_code_8008b1f0](../../../include/shared/bt_span_1000_code_8008b1f0.md), [bt_span_1000_code_8008f248](../../../include/shared/bt_span_1000_code_8008f248.md), [bt_span_1000_code_80094704](../../../include/shared/bt_span_1000_code_80094704.md)
- Used By: none
- Related Blobs: none
