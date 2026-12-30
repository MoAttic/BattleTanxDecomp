<!-- cakeunbake:generated, do not edit by hand -->

[Prev](effect_kind06.md) | [Up](../../../Home.md) | [Next](effect_kind1b_target.md)

# effect_kind10

Source: `src/game/sys_80076000/effect_kind10.c`

## Data

None.

## Functions

### effectKind10FinishReturn2

```c
int effectKind10FinishReturn2(void *unused, int *out);
```

Report a finished effect with result 2.

Behavior:

- Store 2 through the second argument and return 2. The first argument is not read.

Parameters:

- `unused`: not read
- `out`: receives 2

Returns: 2

### effectSpawnKind10

```c
void effectSpawnKind10(s32 arg0, s32 x, s32 z, s32 arg3, s32 arg4, s32 arg5, s32 arg6, s32 arg7, u8 arg8);
```

Create a wall that shots, blasts and heavy units break.

Parameters:

- `arg0`: the map object
- `x`: the ground x
- `z`: the ground z
- `arg3`: the lower x of its box
- `arg4`: the upper x
- `arg5`: the lower z
- `arg6`: the upper z
- `arg7`: the heading
- `arg8`: nonzero when it explodes |

### effectKind10Explode

```c
inline void effectKind10Explode(EffectKind10 *effect);
```

Blow the wall up in the middle of its box, with sparks when it holds explosives.

Parameters:

- `effect`: the wall |

### effectKind10BreakObject

```c
static inline void effectKind10BreakObject(EffectKind10 *effect);
```

Swap the map object of the effect for its broken model.

Parameters:

- `effect`: the effect

### effectKind10HandleContact

```c
void effectKind10HandleContact(EffectKind10 *effect, EffectContact *sender, HitReport *hit, s32 *reply);
```

Break the wall when a shot hits it, or wear it down while a unit drives into it.

Parameters:

- `effect`: the wall
- `sender`: what touches it
- `hit`: the hit
- `reply`: where the answer goes |

### effectReportValues

```c
void effectReportValues(EffectKind10 *effect, s32 arg1, s32 arg2, PositionReport *report);
```

No docblock yet.

### effectKind10OnHitA

```c
void effectKind10OnHitA(EffectKind10 *effect, s32 unused1, PointZX *hit, s32 unused3);
```

No docblock yet.

### effectKind10OnHitB

```c
void effectKind10OnHitB(EffectKind10 *effect, s32 unused1, PointZX *hit);
```

No docblock yet.

### effectKind10Report

```c
void effectKind10Report(EffectKind10 *arg0, s32 arg1, u32 arg2, s32 arg3, PositionReport *arg4);
```

No docblock yet.

### effectSpawnKind26

```c
void effectSpawnKind26(Vec3f *position, s32 variant);
```

No docblock yet.

### scriptHasStep

```c
static inline s32 scriptHasStep(EffectScriptStep *script, s32 step);
```

No docblock yet.

### effectRunScript

```c
void effectRunScript(ScriptedEffect *effect, s32 *status);
```

No docblock yet.

### objectAgeAtLeast

```c
s32 objectAgeAtLeast(ScriptedEffect *arg0, u32 arg1);
```

No docblock yet.

### soundSetVolume100Return1

```c
s32 soundSetVolume100Return1(s32 arg0, s32 arg1);
```

No docblock yet.

### pointInitLoop

```c
void pointInitLoop(SpatialRecord record);
```

No docblock yet.

---

## Related

- Uses: [sys_80076000](../../../include/game/sys_80076000.md), [bt_records](../../../include/shared/bt_records.md), [bt_span_1000_code_8008b1f0](../../../include/shared/bt_span_1000_code_8008b1f0.md), [bt_span_1000_code_80091a60](../../../include/shared/bt_span_1000_code_80091a60.md), [bt_span_1000_code_800ec380](../../../include/shared/bt_span_1000_code_800ec380.md)
- Used By: none
- Related Blobs: none
