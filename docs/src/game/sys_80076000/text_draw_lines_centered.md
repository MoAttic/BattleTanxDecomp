<!-- cakeunbake:generated, do not edit by hand -->

[Prev](text_draw_basic.md) | [Up](../../../Home.md) | [Next](text_draw_lines_left.md)

# text_draw_lines_centered

Source: `src/game/sys_80076000/text_draw_lines_centered.c`

## Data

None.

## Functions

### textDrawLinesCentered

```c
void textDrawLinesCentered(void *context, u8 *text, s32 lineCount, s32 lineHeight, s32 left, s32 right);
```

No docblock yet.

### textDrawStringRightAligned

```c
void textDrawStringRightAligned(void *context, u8 *text, s32 right, s32 y);
```

No docblock yet.

### emitFontTile

```c
static void emitFontTile(void **list, u8 *glyph, f64 scaleS, f64 scaleT, f32 stepS, f32 stepT);
```

No docblock yet.

### textDrawGlyph

```c
void textDrawGlyph(void *context, s32 ch);
```

No docblock yet.

### textDrawGlyphDigit

```c
void textDrawGlyphDigit(void **displayList, u8 ch);
```

No docblock yet.

### gfxSetTextRenderState

```c
void gfxSetTextRenderState(Unknown800AB128 **gfxp);
```

No docblock yet.

---

## Related

- Uses: [mapped_data](../../../include/game/mapped_data.md), [sys_80076000](../../../include/game/sys_80076000.md), [bt_records](../../../include/shared/bt_records.md), [code_800e9538](../../../include/span_1000/code_800e9538.md)
- Used By: none
- Related Blobs: none
