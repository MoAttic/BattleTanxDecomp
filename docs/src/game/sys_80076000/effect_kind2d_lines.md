<!-- cakeunbake:generated, do not edit by hand -->

[Prev](effect_kind2b_spawn.md) | [Up](../../../Home.md) | [Next](effect_overlay_quad.md)

# effect_kind2d_lines

Source: `src/game/sys_80076000/effect_kind2d_lines.c`

## Data

### struct EffectKind1C

```c
struct EffectKind1C
```

No docblock yet.

## Functions

### effectSpawnKind2D

```c
s32 effectSpawnKind2D(EffectKind2DParams *params);
```

No docblock yet.

### effectUpdateKind2DFrames

```c
void effectUpdateKind2DFrames(EffectKind2D *effect);
```

No docblock yet.

### quadCornersKind2D

```c
void quadCornersKind2D(EffectKind2D *quad, f32 *center, f32 corners[4][3]);
```

No docblock yet.

### effectKind2DDrawLineTextured

```c
void effectKind2DDrawLineTextured(Unknown8010D388 *line, f32 *pos);
```

No docblock yet.

### effectKind2DDrawLine

```c
void effectKind2DDrawLine(Unknown8010D388 *line);
```

No docblock yet.

### effectSpawnKind1C

```c
s32 effectSpawnKind1C(void *owner, s32 packed, f32 x, f32 z, u16 angle, u8 value);
```

No docblock yet.

### effectKind1CUpdate

```c
void effectKind1CUpdate(void *arg0, s32 *arg1);
```

No docblock yet.

---

## Related

- Uses: [mapped_data](../../../include/game/mapped_data.md), [sys_80076000](../../../include/game/sys_80076000.md), [vehicle_data](../../../include/game/vehicle_data.md), [bt_records](../../../include/shared/bt_records.md), [bt_span_1000_code_8008b1f0](../../../include/shared/bt_span_1000_code_8008b1f0.md), [code_8008f4ec](../../../include/span_1000/code_8008f4ec.md), [code_800e9538](../../../include/span_1000/code_800e9538.md)
- Used By: none
- Related Blobs: none
