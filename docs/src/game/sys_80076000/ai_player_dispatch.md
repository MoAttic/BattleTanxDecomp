<!-- cakeunbake:generated, do not edit by hand -->

[Prev](ai_path_history.md) | [Up](../../../Home.md) | [Next](ai_queue_run.md)

# ai_player_dispatch

Source: `src/game/sys_80076000/ai_player_dispatch.c`

## Data

None.

## Functions

### playerRefreshUnitQueues

```c
void playerRefreshUnitQueues(u16 slot);
```

No docblock yet.

### aiDispatchUnitsForTeam

```c
void aiDispatchUnitsForTeam(s32 index);
```

No docblock yet.

### aiFlagPlayer

```c
void aiFlagPlayer(s32 arg0);
```

No docblock yet.

### aiFlagAllPlayers

```c
void aiFlagAllPlayers(void);
```

No docblock yet.

### aiTickAllPlayers

```c
void aiTickAllPlayers(void);
```

No docblock yet.

### fieldsClearFive

```c
void fieldsClearFive(AiTeam *fields);
```

No docblock yet.

### aiListsAppendPlayerUnits

```c
void aiListsAppendPlayerUnits(AiTeam *lists, s16 id);
```

No docblock yet.

### groupAddPlayer

```c
static inline void groupAddPlayer(AiGroup *group, u16 id);
```

Add a player and its five units to a group.

Parameters:

- `group`: the group
- `id`: the player number

### teamClear

```c
static inline void teamClear(AiTeam *team);
```

Take all players and units out of a team.

Parameters:

- `team`: the team

### aiResetTeamTables

```c
void aiResetTeamTables(void);
```

Rebuild the lists of the players and units of each team and of its opponents.

### noopStub800E5198

```c
void noopStub800E5198(void);
```

No docblock yet.

### levelHasAlternateStart

```c
s32 levelHasAlternateStart(s32 index, s32 unused, s32 players, s32 mode);
```

No docblock yet.

### noopStub800E51B8

```c
void noopStub800E51B8(void);
```

No docblock yet.

### cameraAnchorFollowSelected

```c
void cameraAnchorFollowSelected(void);
```

No docblock yet.

---

## Related

- Uses: [sys_80076000](../../../include/game/sys_80076000.md), [bt_ai_team](../../../include/shared/bt_ai_team.md), [bt_player](../../../include/shared/bt_player.md), [bt_records](../../../include/shared/bt_records.md), [bt_rom_assets](../../../include/shared/bt_rom_assets.md), [bt_span_1000_code_8007a470](../../../include/shared/bt_span_1000_code_8007a470.md), [bt_span_1000_code_8008b1f0](../../../include/shared/bt_span_1000_code_8008b1f0.md), [bt_span_1000_code_80091a60](../../../include/shared/bt_span_1000_code_80091a60.md), [bt_unit](../../../include/shared/bt_unit.md)
- Used By: none
- Related Blobs: none
