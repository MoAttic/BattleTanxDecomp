<!-- cakeunbake:generated, do not edit by hand -->

[Prev](unit_ai_state.md) | [Up](../../../Home.md) | [Next](unit_drive_steering.md)

# unit_damage_events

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

- Uses: [ai_commands](../../../include/game/ai_commands.md), [mapped_data](../../../include/game/mapped_data.md), [sys_80076000](../../../include/game/sys_80076000.md), [vehicle_data](../../../include/game/vehicle_data.md), [bt_records](../../../include/shared/bt_records.md), [bt_span_1000_code_8008b1f0](../../../include/shared/bt_span_1000_code_8008b1f0.md), [bt_span_1000_code_80091a60](../../../include/shared/bt_span_1000_code_80091a60.md), [bt_unit](../../../include/shared/bt_unit.md), [code_800e9538](../../../include/span_1000/code_800e9538.md)
- Used By: none
- Related Blobs: none
