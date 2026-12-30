<!-- cakeunbake:generated, do not edit by hand -->

[Prev](unit_drive_steering.md) | [Up](../../../Home.md) | [Next](unit_heading_errors.md)

# unit_heading

Source: `src/game/sys_80076000/unit_heading.c`

## Data

None.

## Functions

### unitIsIdleLongEnough

```c
s32 unitIsIdleLongEnough(CombatUnit *unit);
```

No docblock yet.

### unitGetTeam

```c
u8 unitGetTeam(CombatUnit *unit);
```

No docblock yet.

### unitHeadingFromVelocity

```c
u16 unitHeadingFromVelocity(CombatUnit *unit);
```

No docblock yet.

### vectorHeadingFromXZ

```c
u16 vectorHeadingFromXZ(Kinematics *vec);
```

No docblock yet.

### unitHeadingFromMotionVector

```c
u16 unitHeadingFromMotionVector(CombatUnit *unit, Kinematics *motion);
```

No docblock yet.

### unitUpdateSpatialBox

```c
s32 unitUpdateSpatialBox(CombatUnit *unit, f32 x, f32 z, u16 heading);
```

Place a unit at a start point when nothing else stands there.

Parameters:

- `unit`: the combat unit
- `x`: the ground x
- `z`: the ground z
- `heading`: the heading

Returns: 1, or -1 when the place is taken

### entityFindReachablePoint

```c
s32 entityFindReachablePoint(CombatUnit *entity);
```

No docblock yet.

### unitQueryNearbyByKind

```c
s32 unitQueryNearbyByKind(CombatUnit *unit);
```

Whether the ground under a unit is free: the box of its kind holds nothing but the unit itself.

Parameters:

- `unit`: the combat unit

Returns: 1 when it is free

### markerSlotsClear

```c
void markerSlotsClear(void);
```

No docblock yet.

### unitGetRecord

```c
void *unitGetRecord(s32 index);
```

No docblock yet.

---

## Related

- Uses: [sys_80076000](../../../include/game/sys_80076000.md), [bt_player](../../../include/shared/bt_player.md), [bt_records](../../../include/shared/bt_records.md), [bt_span_1000_code_8007a470](../../../include/shared/bt_span_1000_code_8007a470.md), [bt_unit](../../../include/shared/bt_unit.md)
- Used By: none
- Related Blobs: none
