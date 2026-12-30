<!-- cakeunbake:generated, do not edit by hand -->

[Prev](player_index_tables.md) | [Up](../../../Home.md) | [Next](random_float.md)

# player_records

Source: `src/game/sys_80076000/player_records.c`

## Data

None.

## Functions

### gameInitPlayersFromState

```c
void gameInitPlayersFromState(StageRecord *state);
```

Set up the players of a game from the settings of its stage: their view, team, color, units and reserves.

Parameters:

- `state`: the settings of the stage |

### playerGetRecord

```c
PlayerRecord *playerGetRecord(u16 index);
```

No docblock yet.

### value802DF34AGet

```c
s32 value802DF34AGet(void);
```

No docblock yet.

### noopStub800A66C0

```c
void noopStub800A66C0(void);
```

No docblock yet.

### teamPointsTally

```c
void teamPointsTally(void);
```

No docblock yet.

---

## Related

- Uses: [abi](../../../include/PR/abi.md), [ai_commands](../../../include/game/ai_commands.md), [data_records](../../../include/game/data_records.md), [sys_80076000](../../../include/game/sys_80076000.md)
- Used By: none
- Related Blobs: none
