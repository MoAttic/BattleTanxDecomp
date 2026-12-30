<!-- cakeunbake:generated, do not edit by hand -->

[Prev](effect_kind2b_spawn.md) | [Up](../../../Home.md) | [Next](effect_overlay_quad.md)

# effect_kind2d_lines

Source: `src/game/sys_80076000/effect_kind2d_lines.c`

## Data

None.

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
inline void quadCornersKind2D(EffectKind2D *quad, f32 *center, f32 corners[4][3]);
```

No docblock yet.

### frameEmitTexturedQuad

```c
static inline void frameEmitTexturedQuad(f32 corners[4][3], f32 low, f32 high);
```

Draw a rectangle with the texture that is loaded.

Parameters:

- `corners`: its four corners
- `low`: the start of the texture
- `high`: its end

### effectKind2DDrawLineTextured

```c
void effectKind2DDrawLineTextured(EffectKind2D *line, f32 *center);
```

Draw one panel of a glowing line for each view: two layers of light, then its picture.

Parameters:

- `line`: the line
- `center`: the middle of the panel

### effectKind2DDrawLine

```c
void effectKind2DDrawLine(EffectKind2D *line);
```

No docblock yet.

---

## Related

- Uses: [sys_80076000](../../../include/game/sys_80076000.md), [bt_player](../../../include/shared/bt_player.md), [bt_records](../../../include/shared/bt_records.md), [bt_span_1000_code_8008b1f0](../../../include/shared/bt_span_1000_code_8008b1f0.md)
- Used By: none
- Related Blobs: none
