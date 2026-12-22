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
u16 unitHeadingFromVelocity(Unknown8009FC0C *unit);
```

No docblock yet.

### vectorHeadingFromXZ

```c
u16 vectorHeadingFromXZ(Unknown8009FCD0 *vec);
```

No docblock yet.

### unitHeadingFromMotionVector

```c
u16 unitHeadingFromMotionVector(CombatUnit *unit, Kinematics *motion);
```

No docblock yet.

### unitUpdateSpatialBox

```c
s32 unitUpdateSpatialBox(Unknown800A75EC *entity, s32 a, s32 b, u16 angle);
```

No docblock yet.

### entityFindReachablePoint

```c
s32 entityFindReachablePoint(Unknown800A75EC *entity);
```

No docblock yet.

### unitQueryNearbyByKind

```c
s32 unitQueryNearbyByKind(CombatUnit *unit);
```

No docblock yet.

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

- Uses: [mapped_data](../../../include/game/mapped_data.md), [sys_80076000](../../../include/game/sys_80076000.md), [vehicle_data](../../../include/game/vehicle_data.md), [bt_player](../../../include/shared/bt_player.md), [bt_records](../../../include/shared/bt_records.md), [bt_span_1000_code_8007a470](../../../include/shared/bt_span_1000_code_8007a470.md), [bt_unit](../../../include/shared/bt_unit.md), [code_8008f4ec](../../../include/span_1000/code_8008f4ec.md), [code_800e9538](../../../include/span_1000/code_800e9538.md)
- Used By: none
- Related Blobs: none
