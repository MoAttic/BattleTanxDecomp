<!-- cakeunbake:generated, do not edit by hand -->

[Prev](UnitDriveSteering) | [Up](Home) | [Next](UnitHeadingErrors)

# UnitHeading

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

- Uses: [BtPlayer](BtPlayer), [BtRecords](BtRecords), [BtSpan1000Code8007A470](BtSpan1000Code8007A470), [BtUnit](BtUnit), [Code8008F4Ec](Code8008F4Ec), [Code800E9538](Code800E9538), [MappedData](MappedData), [Sys80076000](Sys80076000), [VehicleData](VehicleData)
- Used By: none
- Related Blobs: none
