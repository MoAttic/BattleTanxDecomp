<!-- cakeunbake:generated, do not edit by hand -->

[Prev](unit_heading_errors.md) | [Up](../../../Home.md) | [Next](unit_nearest_search.md)

# unit_motion_damage

Source: `src/game/sys_80076000/unit_motion_damage.c`

## Data

### struct Record80097C64A

```c
struct Record80097C64A
```

No docblock yet.

### struct DamageShield

```c
struct DamageShield
```

No docblock yet.

### struct ContactHit

```c
struct ContactHit
```

No docblock yet.

### struct ContactProbe

```c
struct ContactProbe
```

No docblock yet.

### struct DriveInput

```c
struct DriveInput
```

No docblock yet.

### struct Record8009C8C8A

```c
struct Record8009C8C8A
```

No docblock yet.

### struct Record8009D4B4A

```c
struct Record8009D4B4A
```

No docblock yet.

## Functions

### unitIntegrateMotion

```c
void unitIntegrateMotion(void *arg0, f32 arg1);
```

No docblock yet.

### unitStopSound

```c
static void unitStopSound(s32 *handle);
```

No docblock yet.

### unitHandleKilled

```c
s32 unitHandleKilled(CombatUnit *unit, u32 attacker, s32 spawn);
```

No docblock yet.

### unitImpactStrength

```c
static s32 unitImpactStrength(s32 damage);
```

No docblock yet.

### unitTakeDamage

```c
s32 unitTakeDamage(CombatUnit *unit, s32 amount, s32 entityId, s32 friendly);
```

No docblock yet.

### playerAdvanceSlot474

```c
void playerAdvanceSlot474(void *arg0);
```

No docblock yet.

### unitFireWeapon

```c
void unitFireWeapon(void *arg0, void *arg1, s32 arg2, s32 arg3);
```

No docblock yet.

### unitUpdateShake

```c
void unitUpdateShake(void *arg0);
```

No docblock yet.

### unitPlayHitSound

```c
void unitPlayHitSound(CombatUnit *unit, s32 sound);
```

No docblock yet.

### unitAwardKillPoints

```c
void unitAwardKillPoints(void *arg0, s32 arg1, s32 arg2);
```

No docblock yet.

### unitDropRewardByKind

```c
void unitDropRewardByKind(ButtonBinding *arg0, u32 arg1);
```

No docblock yet.

### unitStopSoundShowMessage

```c
void unitStopSoundShowMessage(Unknown8009BB5C *unit);
```

No docblock yet.

### unitUpdateDriveAuto

```c
s32 unitUpdateDriveAuto(void *self, f32 *rawInput);
```

No docblock yet.

### unitUpdateDriveControl

```c
s32 unitUpdateDriveControl(void *self, f32 *rawInput, u8 mode);
```

No docblock yet.

### unitHeadingDeltaWrapped

```c
void unitHeadingDeltaWrapped(void *arg0, f32 arg1, f32 arg2, s32 arg3);
```

No docblock yet.

### unitUpdateDriveDemo

```c
void unitUpdateDriveDemo(CombatUnit *arg0, void *arg1);
```

No docblock yet.

### playerRecordSyncValue450

```c
void playerRecordSyncValue450(void *arg0);
```

No docblock yet.

### unitQueueDrawParts

```c
void unitQueueDrawParts(void *member);
```

No docblock yet.

---

## Related

- Uses: [mapped_data](../../../include/game/mapped_data.md), [sys_80076000](../../../include/game/sys_80076000.md), [vehicle_data](../../../include/game/vehicle_data.md), [bt_callback_control](../../../include/shared/bt_callback_control.md), [bt_player](../../../include/shared/bt_player.md), [bt_records](../../../include/shared/bt_records.md), [bt_span_1000_code_80094704](../../../include/shared/bt_span_1000_code_80094704.md), [bt_unit](../../../include/shared/bt_unit.md), [code_8008f4ec](../../../include/span_1000/code_8008f4ec.md), [code_800e9538](../../../include/span_1000/code_800e9538.md)
- Used By: none
- Related Blobs: none
