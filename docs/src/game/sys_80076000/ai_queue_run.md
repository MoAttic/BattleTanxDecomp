<!-- cakeunbake:generated, do not edit by hand -->

[Prev](ai_player_dispatch.md) | [Up](../../../Home.md) | [Next](ai_rule_ops.md)

# ai_queue_run

Source: `src/game/sys_80076000/ai_queue_run.c`

## Data

### struct AiCandidate

```c
struct AiCandidate
```

No docblock yet.

## Functions

### aiScoreMemberKindC

```c
f32 aiScoreMemberKindC(AiScoreContext *context);
```

No docblock yet.

### aiScoreObjectiveProximity

```c
f32 aiScoreObjectiveProximity(AiScoreContext *context);
```

No docblock yet.

### aiScoreSamePlayState2

```c
f32 aiScoreSamePlayState2(AiScoreContext *context);
```

No docblock yet.

### aiScoreSamePlayConstant

```c
f32 aiScoreSamePlayConstant(AiScoreContext *context);
```

No docblock yet.

### aiScoreNearOrigin

```c
f32 aiScoreNearOrigin(AiScoreContext *context);
```

No docblock yet.

### routineRunning

```c
static inline s32 routineRunning(CombatUnit *unit);
```

What a unit is doing.

Parameters:

- `unit`: the unit

Returns: the routine it runs, 0 when it runs none

### memberContextInit

```c
static inline void memberContextInit(AiUnitContext *context, u16 id);
```

Set up the AI context of a unit.

Parameters:

- `context`: the context to fill
- `id`: the unit number

### aiScorePlayerOptions

```c
void aiScorePlayerOptions(struct AiUnitContext *context);
```

Score what each unit of a computer player can do, and give it the best.

Parameters:

- `context`: the AI context

---

## Related

- Uses: [ai_commands](../../../include/game/ai_commands.md), [data_records](../../../include/game/data_records.md), [sys_80076000](../../../include/game/sys_80076000.md), [bt_ai_team](../../../include/shared/bt_ai_team.md), [bt_unit](../../../include/shared/bt_unit.md)
- Used By: none
- Related Blobs: none
