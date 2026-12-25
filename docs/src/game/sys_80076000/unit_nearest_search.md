<!-- cakeunbake:generated, do not edit by hand -->

[Prev](unit_motion_damage.md) | [Up](../../../Home.md) | [Next](unit_sound_stop.md)

# unit_nearest_search

Source: `src/game/sys_80076000/unit_nearest_search.c`

## Data

### struct NavigationItem

```c
struct NavigationItem
```

No docblock yet.

### struct Record800E1D40A

```c
struct Record800E1D40A
```

No docblock yet.

### struct Record800E1D40B

```c
struct Record800E1D40B
```

No docblock yet.

### struct Record800E1D40C

```c
struct Record800E1D40C
```

No docblock yet.

## Functions

### unitDistanceToPoint

```c
f32 unitDistanceToPoint(CombatUnit *unit, f32 *point);
```

No docblock yet.

### unitFindNearestItemKind3

```c
NavigationItem *unitFindNearestItemKind3(CombatUnit *unit);
```

No docblock yet.

### unitFindNearestShotKind1A

```c
void *unitFindNearestShotKind1A(CombatUnit *unit);
```

No docblock yet.

### aiPathHistoryTrimByDistance

```c
f32 aiPathHistoryTrimByDistance(void *arg0, void *arg1, f32 *arg2);
```

No docblock yet.

### floatGetConstant4E4

```c
f32 floatGetConstant4E4(void);
```

No docblock yet.

### searchResultReset

```c
void searchResultReset(SearchResult *result);
```

No docblock yet.

### unitResolveEncounter

```c
void unitResolveEncounter(s16 firstId, s16 secondId, f32 distance);
```

No docblock yet.

### unitSetGoalPoint

```c
void unitSetGoalPoint(Unknown800E2058Part1 *unit, f32 *point);
```

No docblock yet.

### unitLineOfFireBlocked

```c
s32 unitLineOfFireBlocked(CombatUnit *unit, f32 *target);
```

No docblock yet.

### gameGetTickSeconds

```c
f32 gameGetTickSeconds(void);
```

No docblock yet.

### aiProbeObstacleRays

```c
void aiProbeObstacleRays(CombatUnit *unit, DriveCommand *out, void *target);
```

No docblock yet.

### unitSetMode16

```c
s32 unitSetMode16(CombatUnit *unit);
```

No docblock yet.

### unitSetMode128

```c
s32 unitSetMode128(CombatUnit *unit);
```

No docblock yet.

### memberFlagBit5Clear

```c
s32 memberFlagBit5Clear(Unknown800E262C *member);
```

No docblock yet.

### unitFindIndexInGroup

```c
s32 unitFindIndexInGroup(Unknown800E2640 *unit);
```

No docblock yet.

### findUnitMemberId

```c
static inline s16 findUnitMemberId(CombatUnit *unit);
```

No docblock yet.

### unitSetEngageMode

```c
void unitSetEngageMode(CombatUnit *unit, u8 mode);
```

No docblock yet.

### angleIsBefore

```c
s32 angleIsBefore(u16 angle, u16 reference);
```

No docblock yet.

### headingFromTo

```c
u16 headingFromTo(f32 *from, f32 *to);
```

No docblock yet.

### angleSignedDelta

```c
s32 angleSignedDelta(s32 from, s32 to);
```

No docblock yet.

---

## Related

- Uses: [abi](../../../include/PR/abi.md), [ai_commands](../../../include/game/ai_commands.md), [mapped_data](../../../include/game/mapped_data.md), [sys_80076000](../../../include/game/sys_80076000.md), [bt_records](../../../include/shared/bt_records.md), [bt_span_1000_code_8007a470](../../../include/shared/bt_span_1000_code_8007a470.md), [bt_span_1000_code_800e21e4](../../../include/shared/bt_span_1000_code_800e21e4.md), [bt_unit](../../../include/shared/bt_unit.md), [code_8008f4ec](../../../include/span_1000/code_8008f4ec.md), [code_80097038](../../../include/span_1000/code_80097038.md), [code_800dda08](../../../include/span_1000/code_800dda08.md), [code_800e9538](../../../include/span_1000/code_800e9538.md)
- Used By: none
- Related Blobs: none
