<!-- cakeunbake:generated, do not edit by hand -->

[Prev](effect_spawn_point.md) | [Up](../../../Home.md) | [Next](font_init_table.md)

# effect_wall

Source: `src/game/sys_80076000/effect_wall.c`

## Data

### struct FadeEffect

```c
struct FadeEffect
```

No docblock yet.

## Functions

### effectKind20Update

```c
void effectKind20Update(EffectKind17 *arg0, s32 *arg1);
```

No docblock yet.

### effectSpawnKind17

```c
void *effectSpawnKind17(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4);
```

No docblock yet.

### callbackStateClear

```c
void callbackStateClear(struct EffectKind17 *arg0);
```

No docblock yet.

### effectWallSyncBox

```c
void effectWallSyncBox(EffectKind17 *effect, void *sender, s32 *index);
```

No docblock yet.

### effectWallHandleHit

```c
s32 effectWallHandleHit(EffectKind17 *wall, void *sender, HitReport *hit, void *output);
```

No docblock yet.

### effectWallHandleEvent

```c
void effectWallHandleEvent(EffectKind17 *effect, void *sender, u32 event, s32 *index, void *output);
```

No docblock yet.

### effectKind18Update

```c
int effectKind18Update(EffectKind18 *arg0, s32 *arg1);
```

No docblock yet.

### effectSpawnKind18

```c
void effectSpawnKind18(EffectHeader *owner, Vec3f *position, u16 angle);
```

No docblock yet.

### effectKind18Draw

```c
void effectKind18Draw(void *object);
```

Draw the flash on a shield where a shot hit it.

Parameters:

- `object`: the flash |

### effectSpawnKind0E

```c
s32 effectSpawnKind0E(f32 *origin, u16 heading, u8 player, s32 owner);
```

No docblock yet.

### grenadeSlow

```c
static inline void grenadeSlow(EffectKind0E *effect, f32 drag);
```

Slow a rolling grenade by a part of its ground speed.

Parameters:

- `effect`: the effect
- `drag`: the part of the speed to lose

### effectKind0EUpdate

```c
void effectKind0EUpdate(EffectKind0E *effect, s32 *state);
```

Move a rolling grenade one step: count down to the blast, fall, bounce off the ground and off walls, and lose speed.

Parameters:

- `effect`: the grenade
- `state`: gets 2 when it blows up

### effectDrawRotatedModel

```c
void effectDrawRotatedModel(void *arg0);
```

No docblock yet.

### effectSpawnKind19

```c
void effectSpawnKind19(u8 red, u8 green, u8 blue, s32 frameLimit, s32 player);
```

No docblock yet.

### effectKind19Update

```c
void effectKind19Update(EffectKind19 *effect, s32 *state);
```

No docblock yet.

### effectDrawFadeOverlay

```c
void effectDrawFadeOverlay(void *arg0);
```

No docblock yet.

### effectSpawnKind20

```c
void effectSpawnKind20(u8 fromRed, u8 fromGreen, u8 fromBlue, u8 toRed, u8 toGreen, u8 toBlue, s32 duration, s32 mode);
```

Fade the screen from one color to another.

### effectUpdateColorFade

```c
void effectUpdateColorFade(EffectKind20 *effect, s32 *state);
```

No docblock yet.

### videoInterpolateFadeColor

```c
void videoInterpolateFadeColor(EffectKind20 *fade);
```

No docblock yet.

### effectSpawnKind0F

```c
s32 effectSpawnKind0F(void *arg0, u16 arg1, s8 arg2, s32 arg3);
```

No docblock yet.

---

## Related

- Uses: [abi](../../../include/PR/abi.md), [sys_80076000](../../../include/game/sys_80076000.md), [bt_records](../../../include/shared/bt_records.md), [bt_span_1000_code_8008b1f0](../../../include/shared/bt_span_1000_code_8008b1f0.md)
- Used By: none
- Related Blobs: none
