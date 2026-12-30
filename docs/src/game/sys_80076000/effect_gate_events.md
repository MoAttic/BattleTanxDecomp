<!-- cakeunbake:generated, do not edit by hand -->

[Prev](effect_falling_debris.md) | [Up](../../../Home.md) | [Next](effect_gate_kind21.md)

# effect_gate_events

Source: `src/game/sys_80076000/effect_gate_events.c`

## Data

None.

## Functions

### releaseGate

```c
static inline void releaseGate(EffectKind21 *effect);
```

No docblock yet.

### effectGateHandleEvent

```c
void effectGateHandleEvent(EffectKind21 *effect, void *sender, void *input, void *output);
```

No docblock yet.

### effectReportObjectPosition

```c
void effectReportObjectPosition(void *arg0, s32 unused1, s32 unused2, void *arg3);
```

No docblock yet.

### effectGateHandleHitA

```c
void effectGateHandleHitA(EffectKind21 *effect, void *sender, void *input, void *output);
```

No docblock yet.

### effectGateHandleHitB

```c
void effectGateHandleHitB(EffectKind21 *effect, void *sender, void *input);
```

No docblock yet.

### effectKind21Report

```c
void effectKind21Report(EffectKind21 *effect, void *sender, u32 message, void *input, PositionReport *report);
```

No docblock yet.

### effectTickSoundTimer

```c
void effectTickSoundTimer(EffectKind0C *effect, s32 *state);
```

No docblock yet.

### effectKind0CDraw

```c
void effectKind0CDraw(EffectKind0C *effect);
```

Draw the line of an instant shot for each view that sees it.

Parameters:

- `effect`: the shot |

### effectKind0CSpawn

```c
s32 effectKind0CSpawn(Vec3f *origin, u16 heading, u8 player, s16 impact, s32 damage, s32 bounces, s32 ignored, u8 direct);
```

Fire a shot that hits at once, and draw its line.

Parameters:

- `origin`: where it starts
- `heading`: the heading
- `player`: who fires it
- `impact`: which hit effect it leaves
- `damage`: the damage
- `bounces`: how often it may be thrown back or split
- `ignored`: the owner to leave out
- `direct`: nonzero when a player's own unit fires it

Returns: 0, or -1 when no effect is free

### effectSpawnKind0D

```c
s32 effectSpawnKind0D(Vec3f *pos, u16 heading, u8 player, s16 impactVariant, s32 damage, s32 bounces, s32 ignored, s32 delay);
```

No docblock yet.

### effectTickSpawnDelay

```c
void effectTickSpawnDelay(EffectKind0D *spawn, s32 *state);
```

No docblock yet.

### effectKind23Update

```c
void effectKind23Update(EffectKind23 *effect, s32 *state);
```

No docblock yet.

### effectKind23Draw

```c
void effectKind23Draw(EffectHeader *header);
```

Draw a streak that fades with its age.

Parameters:

- `header`: the streak |

### effectKind23Spawn

```c
void effectKind23Spawn(Vec3f *start, Vec3f *end, s32 life, s32 mode, u8 red, u8 green, u8 blue);
```

Draw a streak between two points for a while.

Parameters:

- `start`: one end
- `end`: the other end
- `life`: how long it stays
- `mode`: 0 to run along the line and 1 to fade in place
- `red`: the red part of the color
- `green`: the green part
- `blue`: the blue part |

### effectSpawnSparkBurst

```c
void effectSpawnSparkBurst(f32 *origin, u8 byte0, u8 byte1, u8 byte2);
```

No docblock yet.

### effectUpdateSparkDrift

```c
void effectUpdateSparkDrift(void *arg0, s32 *result);
```

No docblock yet.

### effectSpawnKind24

```c
s32 effectSpawnKind24(Vec3f *a, Vec3f *b, s32 arg2, s32 arg3, u8 arg4);
```

No docblock yet.

### effectSpawnColorSparks

```c
void effectSpawnColorSparks(Vec3f *origin);
```

No docblock yet.

---

## Related

- Uses: [sys_80076000](../../../include/game/sys_80076000.md), [bt_records](../../../include/shared/bt_records.md), [bt_span_1000_code_8008b1f0](../../../include/shared/bt_span_1000_code_8008b1f0.md), [bt_span_1000_code_8008f248](../../../include/shared/bt_span_1000_code_8008f248.md), [bt_span_1000_code_80091a60](../../../include/shared/bt_span_1000_code_80091a60.md), [bt_unit](../../../include/shared/bt_unit.md)
- Used By: none
- Related Blobs: none
