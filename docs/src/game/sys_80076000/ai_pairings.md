<!-- cakeunbake:generated, do not edit by hand -->

[Prev](ai_op_unit_status.md) | [Up](../../../Home.md) | [Next](ai_param_push.md)

# ai_pairings

Source: `src/game/sys_80076000/ai_pairings.c`

## Data

None.

## Functions

### unitFindPairing

```c
UnitPairing *unitFindPairing(s32 first, s32 second);
```

No docblock yet.

### aiBuildUnitPairings

```c
void aiBuildUnitPairings(u16 teamCount, AiTeam *teams);
```

No docblock yet.

### recordClearSixFields

```c
inline void recordClearSixFields(UnitPairing *pair);
```

Clear what a pairing says about its two units.

Parameters:

- `pair`: the pairing |

### unitPairingInit

```c
void unitPairingInit(UnitPairing *pair, s32 first, s32 second, s32 connected);
```

Set up the pairing of two units.

Parameters:

- `pair`: the pairing
- `first`: the lower unit number
- `second`: the higher unit number
- `connected`: nonzero when both are on the same side |

### unitReachable

```c
static inline u16 unitReachable(PointZX *from, CombatUnit *unit);
```

Whether a straight way leads from a point to a unit.

Parameters:

- `from`: the ground point
- `unit`: the unit

Returns: the cell the way ends in, or 0

### aiPairingEvaluate

```c
void aiPairingEvaluate(UnitPairing *pair);
```

Bring a pairing up to date: how far apart the units are, whether they see each other, and what they do when their ways cross.

Parameters:

- `pair`: the pairing |

### aiOpBoostParameter1002

```c
void aiOpBoostParameter1002(void *arg0, s32 arg1);
```

No docblock yet.

### effectAsTurret

```c
static inline EffectKind1B *effectAsTurret(EffectHeader *effect);
```

An effect as a turret.

Parameters:

- `effect`: the effect or NULL

Returns: the turret, or NULL for an effect of another kind

### unitTurretAimsAt

```c
static inline s32 unitTurretAimsAt(CombatUnit *unit, s16 id);
```

Whether the effect a unit tracks is a turret that aims at a unit.

Parameters:

- `unit`: the unit that tracks the effect
- `id`: the unit number that may be the target

Returns: 1 when the turret aims at that unit

### aiSetParametersForActiveUnits

```c
inline void aiSetParametersForActiveUnits(void);
```

Tell each active unit when a tracked turret starts or stops aiming at it.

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

### pairingOf

```c
static inline UnitPairing *pairingOf(s16 first, s16 second);
```

The record of a pair of units.

Parameters:

- `first`: the unit number that owns the pair
- `second`: the other unit number

Returns: the record, or NULL for a unit with itself

### aiFindClosestPairedUnit

```c
void aiFindClosestPairedUnit(s16 id);
```

Find the living team mate that stands closest to a unit and keep its number.

Parameters:

- `id`: the unit number

### aiUnitRunPathStep

```c
void aiUnitRunPathStep(CombatUnit *unit);
```

No docblock yet.

### aiUnitSelectGoal

```c
void aiUnitSelectGoal(CombatUnit *unit, TargetSelection *selection, f32 *point, s32 *repath, f32 *urgency, f32 *distance);
```

Bring the picked goal of a unit up to date, search the way to it when asked, and tell how near it is.

Parameters:

- `unit`: the unit
- `selection`: what the unit picked
- `point`: where the unit stands
- `repath`: nonzero to search the way again, cleared after the search, or NULL
- `urgency`: where the nearness goes, 1 for near
- `distance`: where the distance goes, 1 for 16000 |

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
EffectKind0B *aiSpawnEffectKind0B(u16 id, AiTeam *arg);
```

No docblock yet.

### aiUpdateFrame

```c
void aiUpdateFrame(void *arg0, s32 *arg1);
```

Do one step of the computer players each frame: refresh the pairs of units, the tracked turrets, the players and the unit states in turn.

Parameters:

- `arg0`: the effect that runs the step
- `arg1`: gets 2 when that effect ends

### aiOpSelectObjectiveForOwner

```c
s32 aiOpSelectObjectiveForOwner(struct AiUnitContext *context);
```

No docblock yet.

### aiOpSelectObjectiveFromContext

```c
s32 aiOpSelectObjectiveFromContext(struct AiUnitContext *arg0);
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
s32 aiOpSetSegmentToOrigin(struct AiUnitContext *context);
```

No docblock yet.

### aiOpResetSelectionPath

```c
s32 aiOpResetSelectionPath(struct AiUnitContext *context);
```

No docblock yet.

### aiOpUpdateSelectionOffset18

```c
s32 aiOpUpdateSelectionOffset18(struct AiUnitContext *arg0);
```

No docblock yet.

### aiOpApplyLookupAlt

```c
s32 aiOpApplyLookupAlt(s32 arg0);
```

No docblock yet.

### aiOpSelectObjectiveFromCommand

```c
s32 aiOpSelectObjectiveFromCommand(struct AiUnitContext *context);
```

No docblock yet.

### aiOpClearSelection

```c
s32 aiOpClearSelection(struct AiUnitContext *context);
```

No docblock yet.

---

## Related

- Uses: [ai_commands](../../../include/game/ai_commands.md), [sys_80076000](../../../include/game/sys_80076000.md), [bt_ai_team](../../../include/shared/bt_ai_team.md), [bt_player](../../../include/shared/bt_player.md), [bt_span_1000_code_8007a470](../../../include/shared/bt_span_1000_code_8007a470.md), [bt_span_1000_code_80091a60](../../../include/shared/bt_span_1000_code_80091a60.md), [bt_span_1000_code_800d1ad0](../../../include/shared/bt_span_1000_code_800d1ad0.md), [bt_span_1000_code_800e21e4](../../../include/shared/bt_span_1000_code_800e21e4.md), [bt_span_1000_code_800e5328](../../../include/shared/bt_span_1000_code_800e5328.md), [bt_unit](../../../include/shared/bt_unit.md)
- Used By: none
- Related Blobs: none
