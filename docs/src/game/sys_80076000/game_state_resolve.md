<!-- cakeunbake:generated, do not edit by hand -->

[Prev](game_state_machine.md) | [Up](../../../Home.md) | [Next](game_update.md)

# game_state_resolve

Source: `src/game/sys_80076000/game_state_resolve.c`

## Data

None.

## Functions

### gameRunStateUntilResolved

```c
s32 gameRunStateUntilResolved(s32 state);
```

No docblock yet.

### cameraResetForPlayer0

```c
void cameraResetForPlayer0(void);
```

No docblock yet.

### flag80125780Set

```c
void flag80125780Set(void);
```

No docblock yet.

### gameStateModeIs3To6

```c
s32 gameStateModeIs3To6(void);
```

No docblock yet.

### gameStateModeIs3To7

```c
s32 gameStateModeIs3To7(void);
```

No docblock yet.

### gameStateModeIsInGroup

```c
s32 gameStateModeIsInGroup(void);
```

No docblock yet.

### gameSettingsMerge

```c
void gameSettingsMerge(GameSettings *src, GameSettings *dst);
```

No docblock yet.

### debugDumpTeamSettings

```c
s32 debugDumpTeamSettings(u8 *name, s32 append);
```

Write the tuning of every player of the running stage to a text file on the development computer.

Parameters:

- `name`: the name of the file
- `append`: nonzero to write behind what the file holds

Returns: 1, or 0 when the file does not open

### gameStageUpdatePlayerResults

```c
void gameStageUpdatePlayerResults(void);
```

Take the tuning of every player, as it was changed while the game ran, back into the settings it came from.

---

## Related

- Uses: [data_records](../../../include/game/data_records.md), [screenshot_data](../../../include/game/screenshot_data.md), [sys_80076000](../../../include/game/sys_80076000.md), [bt_player](../../../include/shared/bt_player.md), [bt_span_1000_code_8007c700](../../../include/shared/bt_span_1000_code_8007c700.md)
- Used By: none
- Related Blobs: none
