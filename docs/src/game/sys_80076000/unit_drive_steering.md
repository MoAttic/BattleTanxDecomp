<!-- cakeunbake:generated, do not edit by hand -->

[Prev](unit_damage_events.md) | [Up](../../../Home.md) | [Next](unit_heading.md)

# unit_drive_steering

Source: `src/game/sys_80076000/unit_drive_steering.c`

## Data

### struct FollowSelection

```c
struct FollowSelection
```

No docblock yet.

### struct FollowView

```c
struct FollowView
```

No docblock yet.

### struct Record800E3980A

```c
struct Record800E3980A
```

No docblock yet.

### struct Record800E3980B

```c
struct Record800E3980B
```

No docblock yet.

### struct Record800E3980C

```c
struct Record800E3980C
```

No docblock yet.

### struct Record800E3BC0A

```c
struct Record800E3BC0A
```

No docblock yet.

## Functions

### unitApplyModeValue

```c
void unitApplyModeValue(Unknown800E2CFC *obj, s32 arg1);
```

No docblock yet.

### unitIsWithinStatusRange

```c
s32 unitIsWithinStatusRange(void *arg);
```

No docblock yet.

### aiComputeDriveParams

```c
void aiComputeDriveParams(void *arg0, void *arg1);
```

No docblock yet.

### aiComputeUnitInput

```c
void aiComputeUnitInput(void *arg0, void *arg1);
```

No docblock yet.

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
void unitClearTurnState(struct Unknown800E349C *s);
```

No docblock yet.

### unitClearTurnStateFull

```c
void unitClearTurnStateFull(struct Unknown800E349C *self);
```

No docblock yet.

### targetSelectUnitWithPoint

```c
void targetSelectUnitWithPoint(TargetSelection *arg0, s16 arg1, s16 arg2);
```

No docblock yet.

### selectionSetNearestShot

```c
void selectionSetNearestShot(TargetSelection *selection, s16 id);
```

No docblock yet.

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
static inline void followSelectionResolve(FollowSelection *selection, FollowView *view, s32 state, CombatUnit *unit);
```

No docblock yet.

### followSelectionUpdate

```c
void followSelectionUpdate(void *data);
```

No docblock yet.

### followSelectionInit

```c
void followSelectionInit(void *data, s16 index, s16 sourceId);
```

No docblock yet.

### aiFindNearestPlayerUnit

```c
void *aiFindNearestPlayerUnit(s32 arg0, void *arg1, s32 arg2);
```

No docblock yet.

### unitSelectionInit

```c
s32 unitSelectionInit(void *arg0, s16 arg1, u16 arg2, s32 arg3);
```

No docblock yet.

### selectionSetSegment

```c
void selectionSetSegment(Unknown800E3A38 *command, f32 *first, f32 *second);
```

No docblock yet.

### targetFillFromObject

```c
void targetFillFromObject(Unknown800E3A64Part2 *out, Unknown800E3A64Part1 *owner);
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

- Uses: [ai_commands](../../../include/game/ai_commands.md), [mapped_data](../../../include/game/mapped_data.md), [sys_80076000](../../../include/game/sys_80076000.md), [bt_records](../../../include/shared/bt_records.md), [bt_span_1000_code_8007a470](../../../include/shared/bt_span_1000_code_8007a470.md), [bt_span_1000_code_800e21e4](../../../include/shared/bt_span_1000_code_800e21e4.md), [bt_unit](../../../include/shared/bt_unit.md), [code_80097038](../../../include/span_1000/code_80097038.md), [code_800e21e4](../../../include/span_1000/code_800e21e4.md), [code_800e9538](../../../include/span_1000/code_800e9538.md)
- Used By: none
- Related Blobs: none
