<!-- cakeunbake:generated, do not edit by hand -->

[Prev](TableLookupClamped) | [Up](Home) | [Next](TextDrawBasic)

# TeamRefCounts

Source: `src/game/sys_80076000/team_ref_counts.c`

## Data

### struct PlayerStation

```c
struct PlayerStation
```

No docblock yet.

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
void effectKind15Draw(EffectKind15 *node);
```

No docblock yet.

### effectListCount

```c
inline int effectListCount(L *arg0);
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

### effectNodeAwardAndRelease

```c
void effectNodeAwardAndRelease(void *arg0, void *arg1);
```

No docblock yet.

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
void unitReleaseEffectsForAllyB(EffectKind14 *arg0, HandlerSender *arg1, s32 arg2);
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
void effectInhibitCheck(void *arg0, Unknown800A75ECPart1 *context, void *arg2, s32 *result);
```

No docblock yet.

### effectInhibitEventCheck

```c
void effectInhibitEventCheck(void *arg0, Unknown800A75ECPart1 *context, s32 inhibited, void *arg3, s32 *result);
```

No docblock yet.

---

## Related

- Uses: [AiCommands](AiCommands), [BtPlayer](BtPlayer), [BtRecords](BtRecords), [BtSpan1000Code8008B1F0](BtSpan1000Code8008B1F0), [BtSpan1000Code8008F248](BtSpan1000Code8008F248), [BtSpan1000Code80091A60](BtSpan1000Code80091A60), [BtUnit](BtUnit), [Code8008F4Ec](Code8008F4Ec), [Code800A6864](Code800A6864), [Code800E9538](Code800E9538), [MappedData](MappedData), [Sys80076000](Sys80076000)
- Used By: none
- Related Blobs: none
