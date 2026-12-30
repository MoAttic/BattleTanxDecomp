<!-- cakeunbake:generated, do not edit by hand -->

[Prev](ai_objective.md) | [Up](../../../Home.md) | [Next](ai_op_copy_value.md)

# ai_op_context_routine

Source: `src/game/sys_80076000/ai_op_context_routine.c`

## Data

None.

## Functions

### unitIsNearRail

```c
s32 unitIsNearRail(CombatUnit *unit, s32 arg1);
```

No docblock yet.

### unitStandsOnRail

```c
static inline s32 unitStandsOnRail(CombatUnit *rail, CombatUnit *unit);
```

Whether a unit stands about on the rail segment another unit follows.

Parameters:

- `rail`: the unit that follows the rail
- `unit`: the unit to test

Returns: 1 when it stands on the segment

### aiScoreRuleAgainstPairing

```c
s32 aiScoreRuleAgainstPairing(void *arg0);
```

No docblock yet.

### aiOpDoNothing6FA0

```c
s32 aiOpDoNothing6FA0(void);
```

No docblock yet.

### aiOpDoNothing6FA8

```c
s32 aiOpDoNothing6FA8(void);
```

No docblock yet.

### aiOpClearParameter1003

```c
s32 aiOpClearParameter1003(struct AiUnitContext *arg0);
```

No docblock yet.

### aiOpRunContextRoutine

```c
s32 aiOpRunContextRoutine(struct AiUnitContext *context);
```

No docblock yet.

---

## Related

- Uses: [ai_commands](../../../include/game/ai_commands.md), [sys_80076000](../../../include/game/sys_80076000.md), [bt_span_1000_code_800e5328](../../../include/shared/bt_span_1000_code_800e5328.md), [bt_unit](../../../include/shared/bt_unit.md)
- Used By: none
- Related Blobs: none
