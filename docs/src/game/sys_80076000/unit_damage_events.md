<!-- cakeunbake:generated, do not edit by hand -->

[Prev](unit_ai_state.md) | [Up](../../../Home.md) | [Next](unit_drive_steering.md)

# unit_damage_events

Source: `src/game/sys_80076000/unit_damage_events.c`

## Data

None.

## Functions

### unitReadSteering

```c
static inline f32 unitReadSteering(ButtonState *pad, u32 *controls, s32 index);
```

Reads one steering direction of a control preset.

Parameters:

- `pad`: what the controller holds
- `controls`: the words of the preset
- `index`: the word with the button for one way or a STEER_ value, before the word with the button for the other way

Returns: -80 to 80, and 0 within 3 of the middle of the stick

### effectKind00Update

```c
void effectKind00Update(EffectKind00 *effect, s32 *state);
```

Drives a unit for one frame: by the demo that plays, by its AI, or by the controller of its player.

Parameters:

- `effect`: the effect of the unit
- `state`: gets 2 when the unit is gone

### unitContextReleaseSub

```c
void unitContextReleaseSub(EffectKind00 *context);
```

No docblock yet.

### unitSpawnDebrisByType

```c
void unitSpawnDebrisByType(void *data);
```

No docblock yet.

### effectKind00EventDamage

```c
void effectKind00EventDamage(void *arg0, QueryObject *arg1, HitReport *hit, u32 *arg3);
```

Take the hit another effect gives a unit. A shield gets the hit in place of the unit.

Parameters:

- `arg0`: the contact of the unit
- `arg1`: the effect that hits
- `hit`: the report of the hit
- `arg3`: gets what the hitting effect does next

### unitApplyDamageEvent

```c
inline void unitApplyDamageEvent(EffectKind00 *context, void *unused, BlastReport *event);
```

No docblock yet.

### unitTurnTurret

```c
static inline void unitTurnTurret(CombatUnit *unit);
```

Turn the view heading of a unit after its turret, by the shorter way around.

Parameters:

- `unit`: the combat unit

### unitTilt

```c
static inline Vec3f unitTilt(CombatUnit *unit);
```

The pitch and roll a unit shakes by, with no heading.

Parameters:

- `unit`: the combat unit

Returns: the pitch, 0 and the roll

### unitBuildAttachMatrix

```c
inline void unitBuildAttachMatrix(void *arg0, s32 unused1, s32 *arg2, f32 (*arg3)[4]);
```

Build the matrix something attached to a unit follows: its body, its saved matrix, or its shaken turret view.

Parameters:

- `arg0`: the effect of the unit
- `unused1`: not read
- `arg2`: what to follow, 0 for the body, 1 for the saved matrix, 2 for the turret
- `arg3`: the matrix to fill

### unitCheckValue1CPositive

```c
inline void unitCheckValue1CPositive(EffectKind00 *object, s32 arg1, s32 arg2, s8 *result);
```

No docblock yet.

### unitDebrisModel

```c
static inline s32 unitDebrisModel(CombatUnit *unit);
```

The debris model of a unit by its kind.

Parameters:

- `unit`: the combat unit

Returns: the model number

### effectKind00EventBlast

```c
void effectKind00EventBlast(void *arg0, s32 unused1, void *arg2, s32 unused3);
```

Take a blast once: the damage falls from 100 at the center to 50 at 4000 units, and a killed unit bursts into debris.

Parameters:

- `arg0`: the contact of the unit
- `unused1`: not read
- `arg2`: the report of the blast

### contactUnitStopSounds

```c
inline void contactUnitStopSounds(EffectKind00 *contact);
```

No docblock yet.

### unitReferenceGetPosition

```c
inline void unitReferenceGetPosition(EffectKind00 *reference, f32 position[3]);
```

No docblock yet.

### effectKind00Event

```c
void effectKind00Event(void *arg0, QueryObject *arg1, u32 arg2, void *arg3, f32 (*arg4)[4]);
```

Hand an event sent to a unit to the part that answers it.

Parameters:

- `arg0`: the contact of the unit
- `arg1`: the effect that sends the event
- `arg2`: the event number
- `arg3`: the report of the event
- `arg4`: where the answer goes

### unitClampValues3E0And3E4

```c
void unitClampValues3E0And3E4(CombatUnit *t, f32 x, f32 y);
```

No docblock yet.

### effectBroadcastRadius

```c
void effectBroadcastRadius(void *sender, PointZX *center, f32 radius, f32 damage, u8 owner);
```

No docblock yet.

### spawnRequestSet

```c
static inline void spawnRequestSet(SpawnRequest *request, s32 player, PlacementSpot *spot, s32 kind);
```

Fills the request to put a unit on the ground at one place.

Parameters:

- `request`: the request to fill
- `player`: the player the unit belongs to
- `spot`: the place
- `kind`: the kind of the unit

### unitSpawnDeathEffect

```c
void unitSpawnDeathEffect(s16 id, s32 player, PlacementSpot *spot, s32 kind, u8 role, u8 held, u8 silent);
```

Puts a unit back into the game at a place.

Parameters:

- `id`: the unit
- `player`: the player it belongs to
- `spot`: the place
- `kind`: the kind of the unit
- `role`: the role it starts with
- `held`: 1 for a unit a mission holds
- `silent`: 1 to start it protected

---

## Related

- Uses: [ai_commands](../../../include/game/ai_commands.md), [sys_80076000](../../../include/game/sys_80076000.md), [bt_records](../../../include/shared/bt_records.md), [bt_span_1000_code_8008b1f0](../../../include/shared/bt_span_1000_code_8008b1f0.md), [bt_span_1000_code_8008f248](../../../include/shared/bt_span_1000_code_8008f248.md), [bt_span_1000_code_80091a60](../../../include/shared/bt_span_1000_code_80091a60.md), [bt_span_1000_code_80094704](../../../include/shared/bt_span_1000_code_80094704.md), [bt_span_1000_code_800e21e4](../../../include/shared/bt_span_1000_code_800e21e4.md), [bt_unit](../../../include/shared/bt_unit.md)
- Used By: none
- Related Blobs: none
