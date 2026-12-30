<!-- cakeunbake:generated, do not edit by hand -->

[Prev](ai_parameters.md) | [Up](../../../Home.md) | [Next](ai_player_dispatch.md)

# ai_path_history

Source: `src/game/sys_80076000/ai_path_history.c`

## Data

None.

## Functions

### aiPathHistoryTrimByDistance

```c
f32 aiPathHistoryTrimByDistance(CombatUnit *unit, FollowSelection *selection, f32 *from);
```

Aim a unit at the next place of its route: keep to the place it drives to until it gets there, then take the next one from its path.

Parameters:

- `unit`: the combat unit
- `selection`: its selection, receives the place
- `from`: where the unit stands

Returns: always 0

### floatGetConstant4E4

```c
f32 floatGetConstant4E4(void);
```

No docblock yet.

### searchResultReset

```c
void searchResultReset(SearchResult *result);
```

No docblock yet.

### unitResolveEncounter

```c
void unitResolveEncounter(s16 firstId, s16 secondId, f32 distance);
```

No docblock yet.

### unitSetGoalPoint

```c
void unitSetGoalPoint(CombatUnit *unit, f32 *point);
```

No docblock yet.

---

## Related

- Uses: [ai_commands](../../../include/game/ai_commands.md), [sys_80076000](../../../include/game/sys_80076000.md), [bt_records](../../../include/shared/bt_records.md), [bt_span_1000_code_80091a60](../../../include/shared/bt_span_1000_code_80091a60.md), [bt_unit](../../../include/shared/bt_unit.md), [code_800dda08](../../../include/span_1000/code_800dda08.md)
- Used By: none
- Related Blobs: none
