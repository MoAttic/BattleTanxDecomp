<!-- cakeunbake:generated, do not edit by hand -->

[Prev](UnitAiState) | [Up](Home) | [Next](UnitDriveSteering)

# UnitDamageEvents

Source: `src/game/sys_80076000/unit_damage_events.c`

## Data

None.

## Functions

### effectKind00Update

```c
void effectKind00Update(void *arg0, s32 *arg1);
```

No docblock yet.

### unitContextReleaseSub

```c
void unitContextReleaseSub(Unknown8009EDAC *context);
```

No docblock yet.

### unitSpawnDebrisByType

```c
void unitSpawnDebrisByType(void *data);
```

No docblock yet.

### effectKind00EventDamage

```c
void effectKind00EventDamage(void *arg0, QueryObject *arg1, Unknown800ED8C0 *arg2, u32 *arg3);
```

No docblock yet.

### unitApplyDamageEvent

```c
void unitApplyDamageEvent(Unknown8009F100Part1 *context, void *unused, Unknown8009F100Part2 *event);
```

No docblock yet.

### unitBuildAttachMatrix

```c
void unitBuildAttachMatrix(void *arg0, s32 unused1, s32 *arg2, f32 (*arg3)[4]);
```

No docblock yet.

### unitCheckValue1CPositive

```c
void unitCheckValue1CPositive(Unknown8009F34CPart1 *object, s32 arg1, s32 arg2, s8 *result);
```

No docblock yet.

### effectKind00EventBlast

```c
void effectKind00EventBlast(void *arg0, s32 unused1, void *arg2);
```

No docblock yet.

### contactUnitStopSounds

```c
void contactUnitStopSounds(Unknown8009F544 *contact);
```

No docblock yet.

### unitReferenceGetPosition

```c
void unitReferenceGetPosition(UnitReference *reference, f32 position[3]);
```

No docblock yet.

### effectKind00Event

```c
void effectKind00Event(void *arg0, QueryObject *arg1, u32 arg2, void *arg3, f32 (*arg4)[4]);
```

Handle an event sent to a kind 00 effect that follows a unit.

Behavior:

- Pass damage events to the damage handler. For unit transform events copy the unit angles, its position or its saved matrix into the reply by the requested kind. Other events do nothing.

### unitClampValues3E0And3E4

```c
void unitClampValues3E0And3E4(Unknown8009F100 *t, f32 x, f32 y);
```

No docblock yet.

### effectBroadcastRadius

```c
void effectBroadcastRadius(void *sender, PointZX *center, f32 radius, f32 damage, u8 owner);
```

No docblock yet.

### unitSpawnDeathEffect

```c
void unitSpawnDeathEffect(s16 arg0, u16 arg1, void *arg2, s32 arg3, u8 arg4, u8 arg5, u8 arg6);
```

No docblock yet.

---

## Related

- Uses: [AiCommands](AiCommands), [BtRecords](BtRecords), [BtSpan1000Code8008B1F0](BtSpan1000Code8008B1F0), [BtSpan1000Code80091A60](BtSpan1000Code80091A60), [BtUnit](BtUnit), [Code800E9538](Code800E9538), [MappedData](MappedData), [Sys80076000](Sys80076000), [VehicleData](VehicleData)
- Used By: none
- Related Blobs: none
