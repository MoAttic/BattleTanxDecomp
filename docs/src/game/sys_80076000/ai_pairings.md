<!-- cakeunbake:generated, do not edit by hand -->

[Prev](ai_op_unit_status.md) | [Up](../../../Home.md) | [Next](ai_param_push.md)

# ai_pairings

Source: `src/game/sys_80076000/ai_pairings.c`

## Data

### struct Record800E5A70A

```c
struct Record800E5A70A
```

No docblock yet.

### struct Record800E5AB0A

```c
struct Record800E5AB0A
```

No docblock yet.

### struct Record800E5AB0B

```c
struct Record800E5AB0B
```

No docblock yet.

### struct Record800E5AB0C

```c
struct Record800E5AB0C
```

No docblock yet.

### struct Record800E6A30A

```c
struct Record800E6A30A
```

No docblock yet.

## Functions

### unitFindPairing

```c
UnitPairing *unitFindPairing(s32 first, s32 second);
```

No docblock yet.

### unitAddPairing

```c
static void unitAddPairing(s16 a, s16 b, u8 connected);
```

No docblock yet.

### aiBuildUnitPairings

```c
void aiBuildUnitPairings(u16 teamCount, AiTeam *teams);
```

No docblock yet.

### recordClearSixFields

```c
void recordClearSixFields(struct Rec *r);
```

No docblock yet.

### unitPairingInit

```c
void unitPairingInit(UnitPairing *pair, u8 first, u8 second, u8 connected);
```

No docblock yet.

### aiPairingEvaluate

```c
void aiPairingEvaluate(void *pairing);
```

No docblock yet.

### aiOpBoostParameter1002

```c
void aiOpBoostParameter1002(void *arg0, s32 arg1);
```

No docblock yet.

### aiSetParametersForActiveUnits

```c
void aiSetParametersForActiveUnits(void);
```

No docblock yet.

### clearUnitPairing

```c
static inline void clearUnitPairing(UnitPairing *p);
```

No docblock yet.

### restartPairedUnit

```c
static inline void restartPairedUnit(CombatUnit *unit);
```

No docblock yet.

### aiResetUnitPairings

```c
void aiResetUnitPairings(s32 arg0, s32 arg1);
```

No docblock yet.

### aiFindClosestPairedUnit

```c
void aiFindClosestPairedUnit(s32 id);
```

No docblock yet.

### aiUnitRunPathStep

```c
void aiUnitRunPathStep(CombatUnit *unit);
```

No docblock yet.

### aiUnitSelectGoal

```c
void aiUnitSelectGoal(CombatUnit *unit, void *command, f32 *point, s32 *flags, f32 *a, f32 *b);
```

No docblock yet.

### aiUnitRunDualPathStep

```c
void aiUnitRunDualPathStep(CombatUnit *unit, s32 *flags);
```

No docblock yet.

### aiUpdateUnitStates

```c
void aiUpdateUnitStates(s32 unused0, s32 unused1, s32 *flags);
```

No docblock yet.

### aiSpawnEffectKind0B

```c
EffectKind11 *aiSpawnEffectKind0B(u16 id, AiTeam *arg);
```

No docblock yet.

### aiUpdateFrame

```c
void aiUpdateFrame(void *arg0, s32 *arg1);
```

No docblock yet.

### aiOpSelectObjectiveForOwner

```c
s32 aiOpSelectObjectiveForOwner(struct ResetState *context);
```

No docblock yet.

### aiOpSelectObjectiveFromContext

```c
s32 aiOpSelectObjectiveFromContext(struct ResetState *arg0);
```

No docblock yet.

### aiOpApplyLookup

```c
s32 aiOpApplyLookup(s32 arg0);
```

No docblock yet.

### aiOpSelectTargetFromUnit

```c
s32 aiOpSelectTargetFromUnit(void *arg0);
```

No docblock yet.

### aiOpDoNothing6A70

```c
s32 aiOpDoNothing6A70(void);
```

No docblock yet.

### aiOpSetSegmentToOrigin

```c
s32 aiOpSetSegmentToOrigin(struct ResetState *context);
```

No docblock yet.

### aiOpResetSelectionPath

```c
s32 aiOpResetSelectionPath(struct ResetState *context);
```

No docblock yet.

### aiOpUpdateSelectionOffset18

```c
s32 aiOpUpdateSelectionOffset18(struct ResetState *arg0);
```

No docblock yet.

### aiOpApplyLookupAlt

```c
s32 aiOpApplyLookupAlt(s32 arg0);
```

No docblock yet.

### aiOpSelectObjectiveFromCommand

```c
s32 aiOpSelectObjectiveFromCommand(struct ResetState *context);
```

No docblock yet.

### aiOpClearSelection

```c
s32 aiOpClearSelection(struct ResetState *context);
```

No docblock yet.

---

## Related

- Uses: [ai_commands](../../../include/game/ai_commands.md), [mapped_data](../../../include/game/mapped_data.md), [sys_80076000](../../../include/game/sys_80076000.md), [bt_ai_team](../../../include/shared/bt_ai_team.md), [bt_player](../../../include/shared/bt_player.md), [bt_span_1000_code_8007a470](../../../include/shared/bt_span_1000_code_8007a470.md), [bt_span_1000_code_800e21e4](../../../include/shared/bt_span_1000_code_800e21e4.md), [bt_span_1000_code_800e5328](../../../include/shared/bt_span_1000_code_800e5328.md), [bt_unit](../../../include/shared/bt_unit.md), [code_8008f4ec](../../../include/span_1000/code_8008f4ec.md), [code_80097038](../../../include/span_1000/code_80097038.md), [code_800e21e4](../../../include/span_1000/code_800e21e4.md), [code_800e5328](../../../include/span_1000/code_800e5328.md), [code_800e9538](../../../include/span_1000/code_800e9538.md)
- Used By: none
- Related Blobs: none
