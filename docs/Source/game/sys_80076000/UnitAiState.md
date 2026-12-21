<!-- cakeunbake:generated, do not edit by hand -->

[Prev](TextureTable) | [Up](Home) | [Next](UnitDamageEvents)

# UnitAiState

Source: `src/game/sys_80076000/unit_ai_state.c`

## Data

None.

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

No docblock yet.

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

No docblock yet.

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
