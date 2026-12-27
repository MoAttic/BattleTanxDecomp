<!-- cakeunbake:generated, do not edit by hand -->

[Prev](effect_kind06.md) | [Up](../../../Home.md) | [Next](effect_kind1b_target.md)

# effect_kind10

Source: `src/game/sys_80076000/effect_kind10.c`

## Data

None.

## Functions

### effectKind10FinishReturn2

```c
int effectKind10FinishReturn2(void *unused, int *out);
```

Report a finished effect with result 2.

Behavior:

- Store 2 through the second argument and return 2. The first argument is not read.

Parameters:

- `unused`: not read
- `out`: receives 2

Returns: 2

### effectSpawnKind10

```c
void effectSpawnKind10(s32 arg0, s32 x, s32 z, s32 arg3, s32 arg4, s32 arg5, s32 arg6, s32 arg7, u8 arg8);
```

No docblock yet.

### effectKind10Explode

```c
void effectKind10Explode(Unknown800ECC1C *effect);
```

No docblock yet.

### effectKind10HandleContact

```c
void effectKind10HandleContact(void *arg0, void *arg1, f32 *arg2, s32 *arg3);
```

No docblock yet.

### effectReportValues

```c
void effectReportValues(Unknown800ED358 *effect, s32 arg1, s32 arg2, Unknown800ED358Part1 *report);
```

No docblock yet.

### effectKind10OnHitA

```c
void effectKind10OnHitA(Unknown800ECC1C *effect, s32 unused1, Unknown80108E74Part1 *hit, s32 unused3);
```

No docblock yet.

### effectKind10OnHitB

```c
void effectKind10OnHitB(Unknown800ECC1C *effect, s32 unused1, Unknown80108E74Part1 *hit);
```

No docblock yet.

### effectKind10Report

```c
void effectKind10Report(EffectKind10 *arg0, s32 arg1, u32 arg2, s32 arg3, PositionReport *arg4);
```

No docblock yet.

### effectSpawnKind26

```c
void effectSpawnKind26(Unknown800ED8C0 *position, s32 variant);
```

No docblock yet.

### scriptHasStep

```c
static inline s32 scriptHasStep(EffectScriptStep *script, s32 step);
```

No docblock yet.

### effectRunScript

```c
void effectRunScript(ScriptedEffect *effect, s32 *status);
```

No docblock yet.

### objectAgeAtLeast

```c
s32 objectAgeAtLeast(Obj80137A3C *arg0, u32 arg1);
```

No docblock yet.

### soundSetVolume100Return1

```c
s32 soundSetVolume100Return1(s32 arg0, s32 arg1);
```

No docblock yet.

### pointInitLoop

```c
void pointInitLoop(SpatialRecord record);
```

No docblock yet.

---

## Related

- Uses: [mapped_data](../../../include/game/mapped_data.md), [sys_80076000](../../../include/game/sys_80076000.md), [bt_records](../../../include/shared/bt_records.md), [bt_span_1000_code_8008b1f0](../../../include/shared/bt_span_1000_code_8008b1f0.md), [bt_span_1000_code_80091a60](../../../include/shared/bt_span_1000_code_80091a60.md), [bt_span_1000_code_800ec380](../../../include/shared/bt_span_1000_code_800ec380.md), [code_8008f4ec](../../../include/span_1000/code_8008f4ec.md), [code_800e9538](../../../include/span_1000/code_800e9538.md)
- Used By: none
- Related Blobs: none
