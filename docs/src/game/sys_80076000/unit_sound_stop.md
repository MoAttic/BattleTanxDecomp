<!-- cakeunbake:generated, do not edit by hand -->

[Prev](unit_nearest_search.md) | [Up](../../../Home.md) | [Next](vertex_color_scale.md)

# unit_sound_stop

Source: `src/game/sys_80076000/unit_sound_stop.c`

## Data

None.

## Functions

### areaBoxInitForShape

```c
void areaBoxInitForShape(f32 x, f32 y, u16 flags, u32 shape, AreaBox *box, f32 scale);
```

Sets the box a unit of one kind covers on the ground.

Parameters:

- `x`: the place of the box
- `y`: the place of the box on the other axis
- `flags`: what the box collides with
- `shape`: the kind of the unit
- `box`: the box to set
- `scale`: 1 for the unit's own size

### viewObjectIsSelectable

```c
s32 viewObjectIsSelectable(PlayerRecord *player, Scene *scene);
```

Whether a player's unit of kind 2 can still start on the rail of the scene.

Parameters:

- `player`: the player that spawns
- `scene`: the running scene

Returns: 1 when the player's start has a rail nobody took yet and the game uses rails

### unitSpawnDeathEffectSlot

```c
s32 unitSpawnDeathEffectSlot(s16 id, SpawnOrder *order);
```

Puts a unit into the world: its effect, its place, its motion, its weapons and its record in the spatial index.

Parameters:

- `id`: the unit to start
- `order`: where it starts, for which player and as what kind

Returns: 0, or -1 when no effect slot is free

### unitStopSounds

```c
void unitStopSounds(CombatUnit *arg0);
```

No docblock yet.

### unitsStopAllSounds

```c
void unitsStopAllSounds(void);
```

No docblock yet.

---

## Related

- Uses: [data_records](../../../include/game/data_records.md), [sys_80076000](../../../include/game/sys_80076000.md), [bt_records](../../../include/shared/bt_records.md), [bt_span_1000_code_80091a60](../../../include/shared/bt_span_1000_code_80091a60.md), [bt_unit](../../../include/shared/bt_unit.md)
- Used By: none
- Related Blobs: none
