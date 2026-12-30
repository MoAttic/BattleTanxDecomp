<!-- cakeunbake:generated, do not edit by hand -->

[Prev](unit_heading_errors.md) | [Up](../../../Home.md) | [Next](unit_nearest_search.md)

# unit_motion_damage

Source: `src/game/sys_80076000/unit_motion_damage.c`

## Data

### struct GroundPoint

```c
struct GroundPoint
```

No docblock yet.

### struct DriveReply

```c
struct DriveReply
```

No docblock yet.

## Functions

### absFloat

```c
static inline f32 absFloat(f32 value);
```

The size of a number without its sign.

Parameters:

- `value`: the number

Returns: the size

### unitIntegrateMotion

```c
void unitIntegrateMotion(Kinematics *motion, f32 time);
```

Move a body on by its forces for a while, and stop it when it hardly moves.

Parameters:

- `motion`: the motion
- `time`: how long

### unitStopSound

```c
static inline void unitStopSound(s32 *handle);
```

Stop a sound of a unit, when it plays one.

Parameters:

- `handle`: the sound handle, -1 for none

### unitHandleKilled

```c
void unitHandleKilled(CombatUnit *unit, u32 attacker, s32 spawn);
```

Blow a unit up: book the loss and the points, show what is left of the enemy, drop its boxes and start its explosion.

Parameters:

- `unit`: the unit
- `attacker`: the player who hit it, 4 or more for nobody
- `spawn`: whether its wreck flies off as a shot

### unitImpactStrength

```c
static inline s32 unitImpactStrength(s32 damage);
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

### pointSetAhead

```c
static inline void pointSetAhead(Vec3f *point, f32 ahead, f32 height);
```

Set a point in front of a matrix.

Parameters:

- `point`: receives the point
- `ahead`: how far ahead
- `height`: how high

### barrelOffset

```c
static inline void barrelOffset(u32 kind, Vec3f *offset);
```

Find the end of the gun of a unit, seen from its turret.

Parameters:

- `kind`: the kind of the unit
- `offset`: receives the point

### headingOfMatrix

```c
static inline s32 headingOfMatrix(f32 (*matrix)[4]);
```

Read the heading out of a matrix.

Parameters:

- `matrix`: the matrix

Returns: the heading, 65536 to the full circle

### unitMarkFired

```c
static inline void unitMarkFired(CombatUnit *unit);
```

Let a unit glow as it fires, and note the tick.

Parameters:

- `unit`: the unit

### weaponSelectNext

```c
static inline void weaponSelectNext(CombatUnit *unit, WeaponSlot *weapon);
```

Take the next special weapon a unit has shots for, or none when it has no more.

Parameters:

- `unit`: the unit
- `weapon`: the weapon to change

### unitFireWeapon

```c
void unitFireWeapon(CombatUnit *unit, WeaponSlot *weapon, u8 pressed, s8 forced);
```

Fire a weapon of a unit once it has loaded: spawn its shot or effect, take one from its ammunition and go on to the next weapon when it is empty.

Parameters:

- `unit`: the unit
- `weapon`: the weapon
- `pressed`: whether the button went down just now
- `forced`: whether to fire without waiting

### unitUpdateShake

```c
void unitUpdateShake(CombatUnit *unit);
```

Rock the body of a unit by its speed, its shots and the hits it took.

Parameters:

- `unit`: the unit

### unitPlayHitSound

```c
inline void unitPlayHitSound(CombatUnit *unit, s32 sound);
```

No docblock yet.

### unitMend

```c
static inline void unitMend(CombatUnit *unit, f32 part);
```

Mend a unit by a part of its full health.

Parameters:

- `unit`: the combat unit
- `part`: the part from 0 to 1

### unitAddShield

```c
static inline void unitAddShield(CombatUnit *unit, s32 strength);
```

Give a unit a shield, or make the one it has stronger.

Parameters:

- `unit`: the combat unit
- `strength`: the strength

### unitAwardKillPoints

```c
void unitAwardKillPoints(void *arg0, s32 arg1, s32 arg2);
```

Give a unit what a pickup holds: health, ammunition, a shield, points or an extra unit, with a sound and a message for a player at the pad.

Parameters:

- `arg0`: the combat unit
- `arg1`: the kind of the pickup
- `arg2`: 0 to give it without points and message

### unitDropRewardByKind

```c
void unitDropRewardByKind(CombatUnit *unit, u32 kind);
```

No docblock yet.

### unitStopSoundShowMessage

```c
void unitStopSoundShowMessage(CombatUnit *unit);
```

No docblock yet.

### unitRailHeading

```c
static inline s32 unitRailHeading(CombatUnit *unit);
```

The heading a unit moves in on its rail.

Parameters:

- `unit`: the unit

Returns: the binary angle

### unitFadeGlow

```c
static inline void unitFadeGlow(CombatUnit *unit);
```

Lets the glow of a hit fade and ends the protection of a unit that just came back.

Parameters:

- `unit`: the unit

### isWall

```c
static inline u8 isWall(void *object);
```

Helper.

### unitUpdateDriveControl

```c
void unitUpdateDriveControl(CombatUnit *unit, DriveCommand *input, s32 mode);
```

No docblock yet.

### unitUpdateDriveAuto

```c
void unitUpdateDriveAuto(CombatUnit *unit, DriveCommand *input);
```

No docblock yet.

### unitDemoReload

```c
static inline void unitDemoReload(CombatUnit *unit);
```

Gives a unit of a demo one shot of special weapon 10 for the ammunition of weapon 6.

Parameters:

- `unit`: the unit

### unitHeadingDeltaWrapped

```c
inline void unitHeadingDeltaWrapped(CombatUnit *unit, f32 x, f32 z, u16 heading);
```

Turns the treads of a unit to fit a step to a place, forward and around.

Parameters:

- `unit`: the unit
- `x`: the place
- `z`: the place on the other axis
- `heading`: the heading there, as a binary angle

### unitUpdateDriveDemo

```c
void unitUpdateDriveDemo(CombatUnit *unit, DemoPose *pose);
```

Moves a unit the way a recorded demo holds it, and plays the events of the demo.

Parameters:

- `unit`: the unit
- `pose`: where the demo has the unit now

### playerRecordSyncValue450

```c
void playerRecordSyncValue450(void *arg0);
```

No docblock yet.

### pointBeside

```c
static inline void pointBeside(Vec3f *out, f32 *from, f32 x, f32 y, f32 z);
```

Sets a point beside another one.

Parameters:

- `out`: the point to set
- `from`: the other point
- `x`: how far on the first axis
- `y`: how far up
- `z`: how far on the last axis

### unitHullMask

```c
static inline u8 unitHullMask(CombatUnit *unit, PlayerRecord *player, u8 mask);
```

The views that see the hull of a unit: the view that sits in the unit does not.

Parameters:

- `unit`: the unit
- `player`: its player
- `mask`: the views that see the place of the unit

Returns: one bit for each view

### unitQueueDrawParts

```c
void unitQueueDrawParts(CombatUnit *unit);
```

Queues the models of a unit: its shadow, its hull and turret by its health, the boxes it carries, and a glow when it is hit or just came back.

Parameters:

- `unit`: the unit

---

## Related

- Uses: [data_records](../../../include/game/data_records.md), [sys_80076000](../../../include/game/sys_80076000.md), [bt_player](../../../include/shared/bt_player.md), [bt_records](../../../include/shared/bt_records.md), [bt_span_1000_code_80094704](../../../include/shared/bt_span_1000_code_80094704.md), [bt_span_1000_code_800e21e4](../../../include/shared/bt_span_1000_code_800e21e4.md), [bt_unit](../../../include/shared/bt_unit.md)
- Used By: none
- Related Blobs: none
