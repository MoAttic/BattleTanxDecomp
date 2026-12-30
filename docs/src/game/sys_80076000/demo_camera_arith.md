<!-- cakeunbake:generated, do not edit by hand -->

[Prev](credits_scroll.md) | [Up](../../../Home.md) | [Next](depth_samples_clip_test.md)

# demo_camera_arith

Source: `src/game/sys_80076000/demo_camera_arith.c`

## Data

None.

## Functions

### gfxDrawTextureTileScaled

```c
void gfxDrawTextureTileScaled(void *list, void *texture, s32 format, s32 size, s32 width, s32 height, s32 tileWidth, s32 tileHeight, s32 x, s32 y, s32 drawWidth, s32 drawHeight, s32 offsetX, s32 offsetY, f32 scaleX, f32 scaleY);
```

Cover an area of the screen with a texture larger than the texture memory, tile by tile and at a scale.

Parameters:

- `list`: the display list
- `texture`: the picture
- `format`: its format
- `size`: its texel size
- `width`: its width
- `height`: not read
- `tileWidth`: the width of a tile
- `tileHeight`: the height of a tile
- `x`: the left edge on the screen
- `y`: the top edge
- `drawWidth`: how wide to draw
- `drawHeight`: how high to draw
- `offsetX`: where to start in the picture, along x
- `offsetY`: where to start along y
- `scaleX`: texels for each pixel along x
- `scaleY`: texels for each pixel along y

### gfxDrawTextureTileScaledAlt

```c
void gfxDrawTextureTileScaledAlt(void *list, void *texture, s32 format, s32 width, s32 height, s32 tileWidth, s32 tileHeight, s32 x, s32 y, s32 drawWidth, s32 drawHeight, s32 offsetX, s32 offsetY, f32 scaleX, f32 scaleY);
```

The same for a picture of 16 colors.

Parameters:

- `list`: the display list
- `texture`: the picture
- `format`: not read
- `width`: its width
- `height`: not read
- `tileWidth`: the width of a tile
- `tileHeight`: the height of a tile
- `x`: the left edge on the screen
- `y`: the top edge
- `drawWidth`: how wide to draw
- `drawHeight`: how high to draw
- `offsetX`: where to start in the picture, along x
- `offsetY`: where to start along y
- `scaleX`: texels for each pixel along x
- `scaleY`: texels for each pixel along y

### demoCameraInit

```c
void demoCameraInit(void);
```

No docblock yet.

### quadCornersFromExtents

```c
inline void quadCornersFromExtents(EffectKind2D *extents, Vec3f *center, Vec3f *corners);
```

Find the corners of an upright rectangle about a point.

Parameters:

- `extents`: the line that holds its half width and half height
- `center`: the middle
- `corners`: receives the four corners

### overlayEmitQuad

```c
static inline void overlayEmitQuad(Vec3f *corners, f32 low, f32 high);
```

Draw a rectangle with the texture that is loaded.

Parameters:

- `corners`: its four corners
- `low`: the start of the texture
- `high`: its end

### hudDrawRotatingOverlay

```c
void hudDrawRotatingOverlay(s32 arg0);
```

Draw the glowing panel that turns behind a menu, and move its colors and its picture on.

Parameters:

- `arg0`: the number of its light texture

### arithDecompressBlock

```c
s32 arithDecompressBlock(u32 sourceSize, u8 *source, u32 destinationSize, u8 *destination);
```

Unpack a block: read its size, then single bytes and runs that repeat what stands in a window of the last 4096 bytes.

Parameters:

- `sourceSize`: the size of the packed block
- `source`: the packed block
- `destinationSize`: how much fits
- `destination`: receives the bytes

Returns: 0, or -1 when it is empty or does not fit

---

## Related

- Uses: [ai_commands](../../../include/game/ai_commands.md), [frame_state](../../../include/game/frame_state.md), [sys_80076000](../../../include/game/sys_80076000.md), [bt_records](../../../include/shared/bt_records.md)
- Used By: none
- Related Blobs: none
