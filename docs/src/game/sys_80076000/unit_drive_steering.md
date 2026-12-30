<!-- cakeunbake:generated, do not edit by hand -->

[Prev](unit_damage_events.md) | [Up](../../../Home.md) | [Next](unit_heading.md)

# unit_drive_steering

Source: `src/game/sys_80076000/unit_drive_steering.c`

## Data

None.

## Functions

### driveCommandClear

```c
inline void driveCommandClear(s32 unused, DriveCommand *command);
```

Clear a drive command.

Parameters:

- `unused`: not read
- `command`: the command |

### unitComputeDriveSteering

```c
void unitComputeDriveSteering(CombatUnit *unit, DriveCommand *out, void *target);
```

No docblock yet.

### unitApplyModeValue

```c
inline void unitApplyModeValue(CombatUnit *obj, DriveCommand *arg1);
```

Turn the turret to what the unit aims at, or straight ahead when it aims at nothing.

Parameters:

- `obj`: the unit
- `arg1`: the drive command to fill |

### unitIsWithinStatusRange

```c
inline s32 unitIsWithinStatusRange(CombatUnit *member);
```

Whether a unit is as near to its goal as it wants to be.

Parameters:

- `member`: the unit

Returns: 1 when it is near enough

### driveStraightness

```c
static inline f32 driveStraightness(s32 kind, s32 error);
```

How straight ahead a goal lies: 1 for straight ahead, falling to 0 at the angle from which the unit turns on the spot.

Parameters:

- `unit`: the unit
- `error`: the angle to the goal

Returns: the straightness

### aiComputeDriveParams

```c
void aiComputeDriveParams(CombatUnit *unit, DriveCommand *command);
```

Decide how fast a computer unit drives and turns to reach its goal.

Parameters:

- `unit`: the unit
- `command`: the drive command to fill |

### aiComputeUnitInput

```c
void aiComputeUnitInput(CombatUnit *unit, DriveCommand *command);
```

Decide what a computer unit does this frame: drive, turn, aim and fire.

Parameters:

- `unit`: the unit
- `command`: the drive command to fill |

### unitIsState2

```c
s32 unitIsState2(const CombatUnit *unit);
```

No docblock yet.

### unitIsState1

```c
int unitIsState1(CombatUnit *unit);
```

No docblock yet.

### selectionClear

```c
void selectionClear(int *p);
```

No docblock yet.

### unitClearTurnState

```c
void unitClearTurnState(struct CombatUnit *s);
```

No docblock yet.

### unitClearTurnStateFull

```c
void unitClearTurnStateFull(struct CombatUnit *self);
```

No docblock yet.

### targetSelectUnitWithPoint

```c
void targetSelectUnitWithPoint(TargetSelection *arg0, s16 arg1, s16 arg2);
```

No docblock yet.

### selectionSetNearestShot

```c
void selectionSetNearestShot(TargetSelection *selection, s32 id);
```

Aim a selection at the shot nearest to a unit.

Parameters:

- `selection`: the selection
- `id`: the unit number

### targetSelectionReset

```c
void targetSelectionReset(TargetSelection *selection);
```

No docblock yet.

### selectionSetPoint

```c
void selectionSetPoint(TargetSelection *selection, s32 unused, f32 x, f32 z);
```

No docblock yet.

### followSelectionResolve

```c
static inline void followSelectionResolve(FollowSelection *selection, TargetSelection *view, s32 state, CombatUnit *unit);
```

No docblock yet.

### followSelectionUpdate

```c
void followSelectionUpdate(void *data);
```

No docblock yet.

### followSelectionInit

```c
void followSelectionInit(void *data, s32 index, s32 sourceId);
```

No docblock yet.

### aiFindNearestPlayerUnit

```c
void *aiFindNearestPlayerUnit(s32 arg0, PointZX *out, s32 arg2);
```

No docblock yet.

### unitSelectionInit

```c
s32 unitSelectionInit(void *arg0, s16 arg1, u16 arg2, s32 arg3);
```

No docblock yet.

### selectionSetSegment

```c
void selectionSetSegment(SegmentSelection *command, f32 *first, f32 *second);
```

No docblock yet.

### targetFillFromObject

```c
void targetFillFromObject(TargetSelection *out, CombatUnit *owner);
```

No docblock yet.

### targetSelectUnitMode5

```c
void targetSelectUnitMode5(TargetSelection *selection, s16 sourceId, s16 targetId);
```

No docblock yet.

### targetSelectUnitMode10

```c
void targetSelectUnitMode10(void *arg0, s16 sourceId, s16 targetId);
```

No docblock yet.

### unitSecondaryMatchesMode

```c
s32 unitSecondaryMatchesMode(void *arg0);
```

No docblock yet.

---

## Related

- Uses: [ai_commands](../../../include/game/ai_commands.md), [sys_80076000](../../../include/game/sys_80076000.md), [bt_records](../../../include/shared/bt_records.md), [bt_span_1000_code_8007a470](../../../include/shared/bt_span_1000_code_8007a470.md), [bt_span_1000_code_80091a60](../../../include/shared/bt_span_1000_code_80091a60.md), [bt_span_1000_code_800e21e4](../../../include/shared/bt_span_1000_code_800e21e4.md), [bt_unit](../../../include/shared/bt_unit.md)
- Used By: none
- Related Blobs: none
