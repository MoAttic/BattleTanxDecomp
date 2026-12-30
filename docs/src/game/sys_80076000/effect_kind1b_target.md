<!-- cakeunbake:generated, do not edit by hand -->

[Prev](effect_kind10.md) | [Up](../../../Home.md) | [Next](effect_kind1d_marker.md)

# effect_kind1b_target

Source: `src/game/sys_80076000/effect_kind1b_target.c`

## Data

None.

## Functions

### effectKind1BDraw

```c
void effectKind1BDraw(EffectKind1B *effect);
```

Draws a turret. While it appears it turns and grows in height. A turret with two barrels pushes the one back that shot last.

Parameters:

- `effect`: the turret

### effectKind1BFindIdleTarget

```c
void effectKind1BFindIdleTarget(void *arg0);
```

Pick the idle enemy unit nearest to a turret. A unit past 0.92 of the squared view distance does not count.

Parameters:

- `arg0`: the turret

### areaIsClearAt

```c
inline s32 areaIsClearAt(f32 x, f32 y, s32 sizeIndex);
```

No docblock yet.

### buildBox

```c
static inline void buildBox(AreaBox *box, f32 x, f32 y, f32 half);
```

No docblock yet.

### areaIsClearAtSized

```c
inline s32 areaIsClearAtSized(f32 x, f32 y, s32 unused2, s32 unused3, s32 sizeIndex);
```

No docblock yet.

### effectSpawnKind1B

```c
s32 effectSpawnKind1B(u8 team, s32 player, s32 sizeIndex, u16 heading, PointZX *from, PointZX *unused, void *builder, u8 returns, u8 variant);
```

Builds a turret.

Parameters:

- `team`: the team it fights for
- `player`: the player that owns it
- `sizeIndex`: which of the four kinds
- `heading`: where it looks
- `from`: the place
- `unused`: not read
- `builder`: the unit that builds it, which needs free ground, or NULL
- `returns`: 1 when a destroyed turret comes back
- `variant`: its look

Returns: 0, or -1 when there is no room or no slot

### headingAlong

```c
static inline s32 headingAlong(f32 dx, f32 dz);
```

The heading that points along a ground offset, or 0 for no offset.

Parameters:

- `dx`: the offset along x
- `dz`: the offset along z

Returns: the heading in 1/65536 turns

### squareIsFree

```c
static inline s32 squareIsFree(f32 x, f32 z, f32 half);
```

Whether a square holds nothing.

Parameters:

- `x`: its middle
- `z`: its middle on the other axis
- `half`: half its width

Returns: 1 when it is free

### effectKind1BUpdate

```c
void effectKind1BUpdate(EffectKind1B *effect, s32 *result);
```

Runs a turret for one frame: it comes back, appears, turns to the nearest idle enemy and shoots at it, or looks for who hit it.

Parameters:

- `effect`: the turret
- `result`: gets 2 when the turret is gone

### effectKind1BReportByKind

```c
void effectKind1BReportByKind(EffectKind1B *effect, EffectContact *sender, HitReport *hit, s32 *result);
```

Takes a hit on a turret. When it holds no more, it blows up and the player who hit it gets points by its kind.

Parameters:

- `effect`: the turret
- `sender`: the effect that hits
- `hit`: the report of the hit
- `result`: gets what the hitting effect does next

### objectReportValues

```c
void objectReportValues(EffectKind1B *object, s32 arg1, s32 arg2, PositionReport *report);
```

No docblock yet.

### headingFromDelta

```c
static inline s32 headingFromDelta(f32 dx, f32 dz);
```

The heading that points against a ground offset, or 0 for no offset.

Parameters:

- `dx`: the offset along x
- `dz`: the offset along z

Returns: the heading in 1/65536 turns

### effectPlayImpact

```c
static inline void effectPlayImpact(EffectKind1B *effect, f32 dx, f32 dz);
```

Throw the pieces of a turret away from what hit it.

Parameters:

- `effect`: the turret
- `dx`: the way to the hit along x
- `dz`: the way to the hit along z

### effectKind1BApplyPointDamage

```c
void effectKind1BApplyPointDamage(EffectKind1B *effect, s32 unused, s32 input, s32 flags);
```

Damage a turret by a blast near it, the more the nearer, and blow it up when nothing is left of it.

Parameters:

- `effect`: the turret
- `unused`: not read
- `input`: the point of the blast
- `flags`: not read

### effectKind1BApplyImpact

```c
void effectKind1BApplyImpact(EffectKind1B *effect, s32 unused, s32 input);
```

Damage a turret by a blast report, and blow it up when nothing is left of it.

Parameters:

- `effect`: the turret
- `unused`: not read
- `input`: the report

### effectKind1BExplode

```c
void effectKind1BExplode(EffectKind1B *effect);
```

No docblock yet.

### effectKind1BReport

```c
void effectKind1BReport(EffectKind1B *arg0, s32 arg1, u32 arg2, s32 arg3, PositionReport *arg4);
```

No docblock yet.

---

## Related

- Uses: [sys_80076000](../../../include/game/sys_80076000.md), [bt_common_types_d507c48987bb](../../../include/shared/bt_common_types_d507c48987bb.md), [bt_player](../../../include/shared/bt_player.md), [bt_records](../../../include/shared/bt_records.md), [bt_span_1000_code_8007a470](../../../include/shared/bt_span_1000_code_8007a470.md), [bt_span_1000_code_8008b1f0](../../../include/shared/bt_span_1000_code_8008b1f0.md), [bt_span_1000_code_80091a60](../../../include/shared/bt_span_1000_code_80091a60.md), [bt_unit](../../../include/shared/bt_unit.md)
- Used By: none
- Related Blobs: none
