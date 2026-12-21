<!-- cakeunbake:generated, do not edit by hand -->

[Prev](EffectFallingDebris) | [Up](Home) | [Next](EffectGateKind21)

# EffectGateEvents

Source: `src/game/sys_80076000/effect_gate_events.c`

## Data

### struct BeamSegment

```c
struct BeamSegment
```

No docblock yet.

## Functions

### releaseGate

```c
static inline void releaseGate(EffectKind21 *effect);
```

No docblock yet.

### effectGateHandleEvent

```c
void effectGateHandleEvent(EffectKind21 *effect, void *sender, void *input, void *output);
```

No docblock yet.

### effectReportObjectPosition

```c
void effectReportObjectPosition(void *arg0, s32 unused1, s32 unused2, void *arg3);
```

No docblock yet.

### effectGateHandleHitA

```c
void effectGateHandleHitA(EffectKind21 *effect, void *sender, void *input, void *output);
```

No docblock yet.

### effectGateHandleHitB

```c
void effectGateHandleHitB(EffectKind21 *effect, void *sender, void *input);
```

No docblock yet.

### effectKind21Report

```c
void effectKind21Report(EffectKind21 *effect, void *sender, u32 message, void *input, PositionReport *report);
```

No docblock yet.

### effectTickSoundTimer

```c
void effectTickSoundTimer(EffectKind0C *effect, s32 *state);
```

No docblock yet.

### effectKind0CDraw

```c
void effectKind0CDraw(BeamSegment *effect);
```

No docblock yet.

### effectKind0CSpawn

```c
s32 effectKind0CSpawn(void *spawnArgs, u16 arg1, u8 arg2, s16 arg3, s32 arg4, s32 arg5, s32 arg6, s32 arg7);
```

No docblock yet.

### effectSpawnKind0D

```c
s32 effectSpawnKind0D(f32 *pos, s16 value18, s8 value1A, s16 value1C, s32 value20, s32 value24, s32 value28, s32 value2C);
```

No docblock yet.

### effectTickSpawnDelay

```c
void effectTickSpawnDelay(Unknown800F1670 *spawn, s32 *state);
```

No docblock yet.

### effectKind23Update

```c
void effectKind23Update(EffectKind23 *effect, s32 *state);
```

No docblock yet.

### effectKind23Draw

```c
void effectKind23Draw(EffectKind23 *effect);
```

No docblock yet.

### effectKind23Spawn

```c
void effectKind23Spawn(f32 *origin, f32 *position, s32 arg2, s32 arg3, u8 byte0, u8 byte1, u8 byte2);
```

No docblock yet.

### effectSpawnSparkBurst

```c
void effectSpawnSparkBurst(f32 *origin, u8 byte0, u8 byte1, u8 byte2);
```

No docblock yet.

### effectUpdateSparkDrift

```c
void effectUpdateSparkDrift(void *arg0, s32 *result);
```

No docblock yet.

### effectSpawnKind24

```c
s32 effectSpawnKind24(Unknown800F1DC4 *a, Unknown800F1DC4 *b, s32 arg2, s32 arg3, u8 arg4);
```

No docblock yet.

### effectSpawnColorSparks

```c
void effectSpawnColorSparks(Unknown800F1DC4 *origin);
```

No docblock yet.

---

## Related

- Uses: [BtRecords](BtRecords), [BtSpan1000Code8008B1F0](BtSpan1000Code8008B1F0), [BtSpan1000Code80091A60](BtSpan1000Code80091A60), [BtUnit](BtUnit), [Code8008F4Ec](Code8008F4Ec), [Code800E9538](Code800E9538), [MappedData](MappedData), [Sys80076000](Sys80076000)
- Used By: none
- Related Blobs: none
