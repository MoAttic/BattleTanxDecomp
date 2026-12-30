<!-- cakeunbake:generated, do not edit by hand -->

[Prev](effect_kind2d_lines.md) | [Up](../../../Home.md) | [Next](effect_profile39.md)

# effect_overlay_quad

Source: `src/game/sys_80076000/effect_overlay_quad.c`

## Data

None.

## Functions

### effectDrawOverlayDisc

```c
void effectDrawOverlayDisc(EffectKind2B *effect);
```

Draw a disc on the ground for each view that sees it. It grows, glows for some time and fades away.

Parameters:

- `effect`: the disc

### effectDrawOverlayQuad

```c
void effectDrawOverlayQuad(EffectKind2B *effect);
```

Draw a flat sign, or the sides of a box or a wedge, around an effect for each view.

Parameters:

- `effect`: the effect

### frameEmitQuad

```c
void frameEmitQuad(s32 unused, f32 (*v)[3]);
```

No docblock yet.

### effectDispatchIfListNotFull

```c
void effectDispatchIfListNotFull(EffectKind2B *obj);
```

No docblock yet.

### unitCancelValue1C

```c
void unitCancelValue1C(EffectKind2B *record, s32 enabled);
```

No docblock yet.

---

## Related

- Uses: [sys_80076000](../../../include/game/sys_80076000.md), [bt_player](../../../include/shared/bt_player.md), [bt_records](../../../include/shared/bt_records.md), [bt_span_1000_code_800824e4](../../../include/shared/bt_span_1000_code_800824e4.md), [bt_span_1000_code_8008b1f0](../../../include/shared/bt_span_1000_code_8008b1f0.md), [bt_span_1000_code_800a9fc4](../../../include/shared/bt_span_1000_code_800a9fc4.md)
- Used By: none
- Related Blobs: none
