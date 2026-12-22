<!-- cakeunbake:generated, do not edit by hand -->

[Prev](TextureTable) | [Up](Home) | [Next](UnitDamageEvents)

# UnitAiState

Source: `src/game/sys_80076000/unit_ai_state.c`

## Data

### struct UnitContactLatch

```c
struct UnitContactLatch
```

No docblock yet.

## Functions

### unitCanReachTargetEffect

```c
s32 unitCanReachTargetEffect(CombatUnit *unit, void *object, u32 serial);
```

No docblock yet.

### aiResolveUnitTracking

```c
s16 aiResolveUnitTracking(AiUnitContext *context, f32 *weights, s32 *tracking);
```

No docblock yet.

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
void unitInitAiState(s16 arg0, s32 arg1, s8 arg2);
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
void unitAwardKillEither(Unknown800E44ECRaw0 *arg0, Unknown800E44ECRaw1 *arg1);
```

No docblock yet.

### unitAwardKillPair

```c
void unitAwardKillPair(Unknown800E4584Part1 *first, Unknown800E4584Part1 *second);
```

No docblock yet.

### unitHandleContactWithEffect

```c
void unitHandleContactWithEffect(CombatUnit *unit, void *effect, s32 unused, f32 *point);
```

Handle a contact between a unit and an effect.

Behavior:

- Resolve the contact by the effect kind. For two units in state 8 that target each other on the same team, set the contact latch of the one that was targeted. Otherwise apply the damage, status and score changes of the effect to the unit.

### unitHandlerEmptyA

```c
void unitHandlerEmptyA(void);
```

No docblock yet.

### unitHandlerEmptyB

```c
void unitHandlerEmptyB(void);
```

No docblock yet.

---

## Related

- Uses: [AiCommands](AiCommands), [BtPlayer](BtPlayer), [BtRecords](BtRecords), [BtSpan1000Code8008B1F0](BtSpan1000Code8008B1F0), [BtSpan1000Code800E5328](BtSpan1000Code800E5328), [BtUnit](BtUnit), [Code80097038](Code80097038), [Code800E21E4](Code800E21E4), [Code800E9538](Code800E9538), [MappedData](MappedData), [Sys80076000](Sys80076000)
- Used By: none
- Related Blobs: none
