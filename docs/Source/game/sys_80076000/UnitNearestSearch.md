<!-- cakeunbake:generated, do not edit by hand -->

[Prev](UnitMotionDamage) | [Up](Home) | [Next](UnitSoundStop)

# UnitNearestSearch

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

- Uses: [AiCommands](AiCommands), [BtRecords](BtRecords), [BtSpan1000Code8007A470](BtSpan1000Code8007A470), [BtSpan1000Code800E21E4](BtSpan1000Code800E21E4), [BtUnit](BtUnit), [Code8008F4Ec](Code8008F4Ec), [Code80097038](Code80097038), [Code800Dda08](Code800Dda08), [Code800E9538](Code800E9538), [MappedData](MappedData), [Sys80076000](Sys80076000)
- Used By: none
- Related Blobs: none
