<!-- cakeunbake:generated, do not edit by hand -->

[Prev](EffectKind10) | [Up](Home) | [Next](EffectKind1DMarker)

# EffectKind1BTarget

Source: `src/game/sys_80076000/effect_kind1b_target.c`

## Data

### struct Record800A1170A

```c
struct Record800A1170A
```

No docblock yet.

### struct Record800A1170B

```c
struct Record800A1170B
```

No docblock yet.

### struct Record800A1170C

```c
struct Record800A1170C
```

No docblock yet.

### struct PlacedEffect

```c
struct PlacedEffect
```

No docblock yet.

### struct EffectImpact

```c
struct EffectImpact
```

No docblock yet.

## Functions

### effectKind1BFindIdleTarget

```c
void effectKind1BFindIdleTarget(void *arg0);
```

No docblock yet.

### areaIsClearAt

```c
s32 areaIsClearAt(f32 x, f32 y, s32 sizeIndex);
```

No docblock yet.

### buildBox

```c
static inline void buildBox(AreaBox *box, f32 x, f32 y, f32 half);
```

No docblock yet.

### areaIsClearAtSized

```c
s32 areaIsClearAtSized(f32 x, f32 y, s32 unused2, s32 unused3, s32 sizeIndex);
```

No docblock yet.

### effectSpawnKind1B

```c
s32 effectSpawnKind1B(s32 owner, s32 id, s32 sizeIndex, u16 angle, PointZX *from, PointZX *to, s32 check, s32 flags, s32 variant);
```

No docblock yet.

### effectKind1BUpdate

```c
void effectKind1BUpdate(void *arg0, s32 *arg1);
```

No docblock yet.

### effectKind1BReportByKind

```c
void effectKind1BReportByKind(void *arg0, void *arg1, void *arg2, s32 *arg3);
```

Report a hit on a kind 1B target by the kind of its sender.

Behavior:

- For hit senders, count down the hit points of the target. When they run out and the target is not flagged, spawn the break effects, mark the target and credit the score of the target kind to the hitting player on another team.

### objectReportValues

```c
void objectReportValues(Unknown800A2A28 *object, s32 arg1, s32 arg2, Unknown800A2A28Part1 *report);
```

No docblock yet.

### effectPlayImpact

```c
static void effectPlayImpact(EffectKind1B *effect, f32 dx, f32 dz);
```

No docblock yet.

### effectKind1BApplyPointDamage

```c
void effectKind1BApplyPointDamage(EffectKind1B *effect, s32 unused, s32 input, s32 flags);
```

No docblock yet.

### effectKind1BApplyImpact

```c
void effectKind1BApplyImpact(EffectKind1B *effect, s32 unused, s32 input);
```

No docblock yet.

### effectKind1BExplode

```c
void effectKind1BExplode(EffectKind1B *effect);
```

No docblock yet.

### effectKind1BReport

```c
void effectKind1BReport(EffectKind1B *arg0, s32 arg1, u32 arg2, s32 arg3, PositionReport *arg4);
```

No docblock yet.

---

## Related

- Uses: [BtCommonTypesD507C48987Bb](BtCommonTypesD507C48987Bb), [BtPlayer](BtPlayer), [BtRecords](BtRecords), [BtSpan1000Code8007A470](BtSpan1000Code8007A470), [BtSpan1000Code8008B1F0](BtSpan1000Code8008B1F0), [Code8008F4Ec](Code8008F4Ec), [Code80097038](Code80097038), [Code800A27D0](Code800A27D0), [MappedData](MappedData), [Sys80076000](Sys80076000)
- Used By: none
- Related Blobs: none
