<!-- cakeunbake:generated, do not edit by hand -->

[Prev](title_screen.md) | [Up](../../../Home.md) | [Next](unit_damage_events.md)

# unit_ai_state

Source: `src/game/sys_80076000/unit_ai_state.c`

## Data

None.

## Functions

### unitCanReachTargetEffect

```c
inline s32 unitCanReachTargetEffect(CombatUnit *unit, void *object, u32 serial);
```

No docblock yet.

### unitInMode

```c
static inline s32 unitInMode(CombatUnit *unit, s32 mode);
```

Whether a unit is in a mode.

Parameters:

- `unit`: the combat unit
- `mode`: the mode

Returns: 1 when it is

### aiResolveUnitTracking

```c
s16 aiResolveUnitTracking(AiUnitContext *context, f32 *weights, s32 *tracking);
```

Keep the target a unit tracks while it can reach it, or score the units of the other teams and pick one.

Parameters:

- `context`: the AI context of the unit
- `weights`: the weight of each part of the score
- `tracking`: where to tell whether the old target stays, or NULL

Returns: the number of the unit to attack, or 255

### teamSelectLowestPairing

```c
s16 teamSelectLowestPairing(void *context);
```

Pick the team unit with the lowest pairing value that has a record flag.

Behavior:

- Walk the unit ids of the own group of the team, skip the id of the context unit and return the id whose pairing with the context unit is the lowest and whose unit record has its second byte set. Return 255 when none qualifies.

### unitClearPairingsFor

```c
void unitClearPairingsFor(s16 unitId);
```

No docblock yet.

### unitInitAiState

```c
void unitInitAiState(s16 id, s32 engaged, u8 role);
```

No docblock yet.

### findUnitMemberId

```c
static inline s16 findUnitMemberId(CombatUnit *unit);
```

No docblock yet.

### setUnitMode

```c
static inline void setUnitMode(CombatUnit *unit, u8 mode);
```

No docblock yet.

### unitSetModeFromVisibility

```c
void unitSetModeFromVisibility(CombatUnit *unit, s32 engaged);
```

No docblock yet.

### unitStopAndIdle

```c
void unitStopAndIdle(CombatUnit *unit);
```

No docblock yet.

### unitAwardKill

```c
void unitAwardKill(CombatUnit *unit);
```

No docblock yet.

### unitAwardKillEither

```c
void unitAwardKillEither(CombatUnit *arg0, CombatUnit *arg1);
```

No docblock yet.

### unitAwardKillPair

```c
inline void unitAwardKillPair(CombatUnit *first, CombatUnit *second);
```

No docblock yet.

### unitHandleContactWithEffect

```c
void unitHandleContactWithEffect(CombatUnit *unit, void *effect, s32 unused, f32 *point);
```

Answer a contact of a computer driven unit: a box blows up, two attackers of different teams kill each other, a waiting unit pauses.

Parameters:

- `unit`: the combat unit
- `effect`: the effect it touches
- `unused`: not read
- `point`: the place to turn to

### unitHandlerEmptyA

```c
void unitHandlerEmptyA(CombatUnit *unit, s32 event);
```

No docblock yet.

### unitHandlerEmptyB

```c
void unitHandlerEmptyB(void);
```

No docblock yet.

---

## Related

- Uses: [ai_commands](../../../include/game/ai_commands.md), [sys_80076000](../../../include/game/sys_80076000.md), [bt_player](../../../include/shared/bt_player.md), [bt_records](../../../include/shared/bt_records.md), [bt_span_1000_code_8008b1f0](../../../include/shared/bt_span_1000_code_8008b1f0.md), [bt_span_1000_code_80091a60](../../../include/shared/bt_span_1000_code_80091a60.md), [bt_span_1000_code_800e5328](../../../include/shared/bt_span_1000_code_800e5328.md), [bt_unit](../../../include/shared/bt_unit.md)
- Used By: none
- Related Blobs: none
