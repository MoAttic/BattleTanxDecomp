<!-- cakeunbake:generated, do not edit by hand -->

[Prev](ai_max_health.md) | [Up](../../../Home.md) | [Next](ai_op_context_routine.md)

# ai_objective

Source: `src/game/sys_80076000/ai_objective.c`

## Data

None.

## Functions

### aiSetObjective

```c
s32 aiSetObjective(struct AiUnitContext *context);
```

No docblock yet.

### aiSetRailSpeed

```c
s32 aiSetRailSpeed(struct AiUnitContext *context);
```

No docblock yet.

### aiOpCopyFlag

```c
s32 aiOpCopyFlag(struct AiUnitContext *context);
```

No docblock yet.

### aiOpCopyFlagInverted

```c
s32 aiOpCopyFlagInverted(struct AiUnitContext *context);
```

No docblock yet.

### aiOpSetTimerRange

```c
s32 aiOpSetTimerRange(struct AiUnitContext *context);
```

No docblock yet.

### aiOpSpawnModeEffect

```c
void aiOpSpawnModeEffect(struct AiUnitContext *context, s32 action);
```

Give a computer unit a special weapon or a shield by chance. The chance is a parameter or comes from the stage.

Parameters:

- `context`: the AI context of the unit
- `action`: the special weapon to give, 8 for a shield

### aiOpUnitCall99D90

```c
s32 aiOpUnitCall99D90(struct AiUnitContext *arg0);
```

No docblock yet.

### aiOpSetMode8

```c
s32 aiOpSetMode8(struct AiUnitContext *arg0);
```

No docblock yet.

### aiOpSetMode3

```c
s32 aiOpSetMode3(struct AiUnitContext *arg0);
```

No docblock yet.

### aiOpSetMode2

```c
s32 aiOpSetMode2(struct AiUnitContext *arg0);
```

No docblock yet.

### aiOpSetSelectionFlag

```c
s32 aiOpSetSelectionFlag(struct AiUnitContext *context);
```

No docblock yet.

### aiOpClearSelectionFlag

```c
s32 aiOpClearSelectionFlag(struct AiUnitContext *context);
```

No docblock yet.

### aiOpClearUnitChildValue18

```c
s32 aiOpClearUnitChildValue18(struct AiUnitContext *arg0);
```

No docblock yet.

### aiOpRunUnitRoutine4494

```c
s32 aiOpRunUnitRoutine4494(struct AiUnitContext *arg0);
```

No docblock yet.

### aiOpSetDeadline

```c
s32 aiOpSetDeadline(struct AiUnitContext *context);
```

No docblock yet.

### aiClearDeadline

```c
s32 aiClearDeadline(struct AiUnitContext *context);
```

No docblock yet.

### aiSetThresholdBelowHealth

```c
s32 aiSetThresholdBelowHealth(struct AiUnitContext *context);
```

No docblock yet.

### aiSetThresholdHalfHealth

```c
s32 aiSetThresholdHalfHealth(struct AiUnitContext *context);
```

No docblock yet.

---

## Related

- Uses: [ai_commands](../../../include/game/ai_commands.md), [sys_80076000](../../../include/game/sys_80076000.md), [bt_player](../../../include/shared/bt_player.md), [bt_span_1000_code_8007a470](../../../include/shared/bt_span_1000_code_8007a470.md), [bt_span_1000_code_800e5328](../../../include/shared/bt_span_1000_code_800e5328.md), [bt_unit](../../../include/shared/bt_unit.md)
- Used By: none
- Related Blobs: none
