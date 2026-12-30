<!-- cakeunbake:generated, do not edit by hand -->

[Prev](team_menu_screen.md) | [Up](../../../Home.md) | [Next](text_draw_basic.md)

# team_ref_counts

Source: `src/game/sys_80076000/team_ref_counts.c`

## Data

None.

## Functions

### teamFindWinner

```c
s32 teamFindWinner(void);
```

No docblock yet.

### refCountIncrement

```c
void refCountIncrement(s32 arg0);
```

No docblock yet.

### refCountDecrement

```c
void refCountDecrement(s32 arg0);
```

No docblock yet.

### refCountGet

```c
u8 refCountGet(s32 arg0);
```

No docblock yet.

### tableEntry72Get

```c
void *tableEntry72Get(s32 index);
```

No docblock yet.

### value802DF350Clear

```c
void value802DF350Clear(void);
```

No docblock yet.

### value802DF350Get

```c
s32 value802DF350Get(void);
```

No docblock yet.

### effectKind15Expire

```c
int effectKind15Expire(EffectKind15 *arg0, s32 *arg1);
```

No docblock yet.

### effectSpawnKind15Box

```c
EffectKind15 *effectSpawnKind15Box(u8 player, PointZX *point);
```

No docblock yet.

### effectSpawnKind14Station

```c
s32 effectSpawnKind14Station(u8 player, PointZX *point, void *unused, u8 *source);
```

No docblock yet.

### effectKind15Draw

```c
void effectKind15Draw(void *arg0);
```

Draw a box that stands on the ground in the color of its team. A box on a unit that went out of sight is released.

Parameters:

- `arg0`: the box

### effectListCount

```c
inline int effectListCount(PlayerStation *arg0);
```

No docblock yet.

### effectNodeRelease

```c
void effectNodeRelease(EffectKind15 *node, u16 player);
```

No docblock yet.

### effectNodeCancel

```c
void effectNodeCancel(EffectKind15 *node, f32 x, f32 z, s32 index);
```

No docblock yet.

### effectKind15Update

```c
int effectKind15Update(EffectKind15 *arg0);
```

No docblock yet.

### stationRemoveBox

```c
static inline s32 stationRemoveBox(PlayerStation *station, EffectKind15 *box);
```

Take a box out of the list of its bunker. The result is 0 when the list does not hold it.

Parameters:

- `station`: the bunker
- `box`: the box

Returns: 1 when the box was in the list

### effectNodeAwardAndRelease

```c
void effectNodeAwardAndRelease(void *arg0, void *arg1);
```

A unit drives over a box: take the box from the bunker of another team and hand it to the unit, or bring it home.

Parameters:

- `arg0`: the unit that touches the box
- `arg1`: the box

### unitReleaseEffectChain

```c
void unitReleaseEffectChain(CombatUnit *unit, EffectKind14 *owner);
```

No docblock yet.

### effectCheckStateAndReport

```c
void effectCheckStateAndReport(s32 arg0, void *arg1, s32 unused2, s32 *arg3);
```

No docblock yet.

### effectCheckStateAndReportB

```c
void effectCheckStateAndReportB(s32 arg0, void *arg1, s32 arg2, s32 unused3, s32 *arg4);
```

No docblock yet.

### unitReleaseEffectsForAllyA

```c
void unitReleaseEffectsForAllyA(void *arg0, void *arg1);
```

No docblock yet.

### unitReleaseEffectsForAllyB

```c
void unitReleaseEffectsForAllyB(EffectKind14 *arg0, EffectKind00 *arg1, s32 arg2);
```

No docblock yet.

### noopStub800A7548

```c
void noopStub800A7548(void);
```

No docblock yet.

### effectSpawnKind1F

```c
void effectSpawnKind1F(f32 arg0, f32 arg1, s32 arg2);
```

No docblock yet.

### effectInhibitCheck

```c
void effectInhibitCheck(void *arg0, EffectKind00 *context, void *arg2, s32 *result);
```

No docblock yet.

### effectInhibitEventCheck

```c
void effectInhibitEventCheck(void *arg0, EffectKind00 *context, s32 inhibited, void *arg3, s32 *result);
```

No docblock yet.

---

## Related

- Uses: [abi](../../../include/PR/abi.md), [ai_commands](../../../include/game/ai_commands.md), [sys_80076000](../../../include/game/sys_80076000.md), [bt_player](../../../include/shared/bt_player.md), [bt_records](../../../include/shared/bt_records.md), [bt_span_1000_code_8008b1f0](../../../include/shared/bt_span_1000_code_8008b1f0.md), [bt_span_1000_code_8008f248](../../../include/shared/bt_span_1000_code_8008f248.md), [bt_span_1000_code_80091a60](../../../include/shared/bt_span_1000_code_80091a60.md), [bt_unit](../../../include/shared/bt_unit.md)
- Used By: none
- Related Blobs: none
