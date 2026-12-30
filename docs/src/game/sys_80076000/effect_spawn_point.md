<!-- cakeunbake:generated, do not edit by hand -->

[Prev](effect_slot_lists.md) | [Up](../../../Home.md) | [Next](effect_wall.md)

# effect_spawn_point

Source: `src/game/sys_80076000/effect_spawn_point.c`

## Data

### struct EffectKind1C

```c
struct EffectKind1C
```

No docblock yet.

## Functions

### effectSpawnKind1C

```c
s32 effectSpawnKind1C(void *owner, s32 packed, f32 x, f32 z, u16 angle, u8 value);
```

No docblock yet.

### effectKind1CUpdate

```c
void effectKind1CUpdate(SpawnPointEffect *effect, s32 *state);
```

Send a unit out of a spawn point when its delay is over and nothing stands on it.

Parameters:

- `effect`: the spawn point
- `state`: where the new state of the effect goes |

---

## Related

- Uses: [sys_80076000](../../../include/game/sys_80076000.md), [bt_player](../../../include/shared/bt_player.md), [bt_records](../../../include/shared/bt_records.md), [bt_span_1000_code_8008b1f0](../../../include/shared/bt_span_1000_code_8008b1f0.md)
- Used By: none
- Related Blobs: none
