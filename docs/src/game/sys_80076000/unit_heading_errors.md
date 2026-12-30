<!-- cakeunbake:generated, do not edit by hand -->

[Prev](unit_heading.md) | [Up](../../../Home.md) | [Next](unit_motion_damage.md)

# unit_heading_errors

Source: `src/game/sys_80076000/unit_heading_errors.c`

## Data

None.

## Functions

### unitLineOfFireBlocked

```c
inline s32 unitLineOfFireBlocked(CombatUnit *unit, f32 *target);
```

No docblock yet.

### gameGetTickSeconds

```c
f32 gameGetTickSeconds(void);
```

No docblock yet.

### byChance

```c
static inline s32 byChance(f32 chance);
```

Try the luck.

Parameters:

- `chance`: the chance from 0 to 1

Returns: 1 when it happens

### aiProbeObstacleRays

```c
void aiProbeObstacleRays(CombatUnit *unit, DriveCommand *out, void *target);
```

Decide which fire buttons a computer driven unit presses: it fires when the way to its target is free, and by chance with its special weapon.

Parameters:

- `unit`: the combat unit
- `out`: gets the buttons
- `target`: the place it aims at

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
s32 memberFlagBit5Clear(CombatUnit *member);
```

No docblock yet.

### unitFindIndexInGroup

```c
s32 unitFindIndexInGroup(CombatUnit *unit);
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

### unitComputeHeadingErrors

```c
void unitComputeHeadingErrors(CombatUnit *unit, f32 *point, s32 *bodyDelta, s32 *headDelta, s32 arg4);
```

No docblock yet.

---

## Related

- Uses: [abi](../../../include/PR/abi.md), [ai_commands](../../../include/game/ai_commands.md), [sys_80076000](../../../include/game/sys_80076000.md), [bt_records](../../../include/shared/bt_records.md), [bt_span_1000_code_8007a470](../../../include/shared/bt_span_1000_code_8007a470.md), [bt_span_1000_code_80091a60](../../../include/shared/bt_span_1000_code_80091a60.md), [bt_span_1000_code_800e21e4](../../../include/shared/bt_span_1000_code_800e21e4.md), [bt_unit](../../../include/shared/bt_unit.md), [code_800dda08](../../../include/span_1000/code_800dda08.md)
- Used By: none
- Related Blobs: none
