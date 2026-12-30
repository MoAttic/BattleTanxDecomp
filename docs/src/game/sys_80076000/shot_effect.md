<!-- cakeunbake:generated, do not edit by hand -->

[Prev](settings_selection.md) | [Up](../../../Home.md) | [Next](sound_player_select.md)

# shot_effect

Source: `src/game/sys_80076000/shot_effect.c`

## Data

None.

## Functions

### effectSpawnShot

```c
s32 effectSpawnShot(u32 kind, f32 *position, u16 volume, u8 player, s32 motion, u8 alternate);
```

No docblock yet.

### objectReleaseChild

```c
void objectReleaseChild(ShotEffect *arg0, s32 *arg1);
```

No docblock yet.

### shotEffectSoundForKind

```c
inline s32 shotEffectSoundForKind(ShotEffect *object);
```

No docblock yet.

### shotBurst

```c
static inline void shotBurst(ShotEffect *object);
```

Let a shell burst into the debris of its kind and give its effect back.

Parameters:

- `object`: the shell

### effectKind1ADraw

```c
void effectKind1ADraw(void *object);
```

Draw a shell.

Parameters:

- `object`: the shell |

### effectDetonateByKind

```c
void effectDetonateByKind(ShotEffect *shot, s32 source, s32 unused, PositionReport *report);
```

Decide what a fired shell does when another effect touches it: it bursts, or a rail unit takes it along.

Parameters:

- `shot`: the shell
- `source`: the effect that touches it
- `unused`: not read
- `report`: gets what the other effect does next

### objectReportPosition

```c
void objectReportPosition(ShotEffect *object, s32 arg1, s32 arg2, PositionReport *report);
```

No docblock yet.

### headingFromDelta

```c
static inline s32 headingFromDelta(f32 dx, f32 dz);
```

The heading that points along a ground offset, or 0 for no offset.

Parameters:

- `dx`: the offset along x
- `dz`: the offset along z

Returns: the heading in 1/65536 turns

### effectDetonateSpawnDebris

```c
void effectDetonateSpawnDebris(ShotEffect *arg0, s32 arg1, s32 arg2, s32 arg3);
```

Detonate a mine once: free it and throw its debris away from the point that hit it.

Parameters:

- `arg0`: the mine
- `arg1`: not read
- `arg2`: the point that hit it
- `arg3`: not read

### effectDetonateObject

```c
void effectDetonateObject(ShotEffect *object);
```

Let a shell burst.

Parameters:

- `object`: the shell

### effectShotReport

```c
void effectShotReport(ShotEffect *effect, s32 arg1, u32 message, s32 arg3, PositionReport *report);
```

No docblock yet.

---

## Related

- Uses: [sys_80076000](../../../include/game/sys_80076000.md), [bt_player](../../../include/shared/bt_player.md), [bt_records](../../../include/shared/bt_records.md), [bt_span_1000_code_8008b1f0](../../../include/shared/bt_span_1000_code_8008b1f0.md)
- Used By: none
- Related Blobs: none
