<!-- cakeunbake:generated, do not edit by hand -->

[Prev](game_state_resolve.md) | [Up](../../../Home.md) | [Next](image_screen_four.md)

# game_update

Source: `src/game/sys_80076000/game_update.c`

## Data

None.

## Functions

### gameUpdateByScreenState

```c
s32 gameUpdateByScreenState(void);
```

Move the game on by one frame. The phase of the game decides what runs: the countdown, the match itself, a pause, the end of a round or the wait for a button.

Returns: 1 when the game is over, else 0

### sceneRenderFrame

```c
void sceneRenderFrame(void);
```

No docblock yet.

### frameFillScreen

```c
s32 frameFillScreen(s32 arg0, s32 arg1, s32 arg2, s32 arg3, u8 arg4);
```

No docblock yet.

### viewportFillColor

```c
void viewportFillColor(u8 red, u8 green, u8 blue, u8 alpha, s32 viewport);
```

No docblock yet.

### frameDrawSceneLayers

```c
void frameDrawSceneLayers(void);
```

No docblock yet.

### colorSet801257F0

```c
void colorSet801257F0(u8 arg0, u8 arg1, u8 arg2, u8 arg3, u8 arg4);
```

No docblock yet.

### colorTableSetRgba

```c
void colorTableSetRgba(u8 arg0, u8 arg1, u8 arg2, u8 arg3, s32 arg4);
```

No docblock yet.

### bufferD801B6C20Get

```c
unsigned char *bufferD801B6C20Get(void);
```

No docblock yet.

### returnConst12320

```c
int returnConst12320(void);
```

No docblock yet.

### frameResetScratchBuffers

```c
void frameResetScratchBuffers(void);
```

Clear the scratch counters and draw group tables for a new frame.

Behavior:

- Zero the four scratch counters and the draw group rows that the frame used, reset the list counter and advance the three frame rotation index.

### gfxCopyListWithBranch

```c
Gfx *gfxCopyListWithBranch(Gfx *src, s32 count, Gfx *next);
```

No docblock yet.

### drawGroupAddItem

```c
s32 drawGroupAddItem(Gfx *key, Gfx *list, ViewMatrix *matrix, void *fixed, Gfx *commands, s32 player, s32 layer);
```

Queue one draw of a display list, grouped with the other draws of that list.

Parameters:

- `key`: the display list that sets the picture up
- `list`: the display list to draw
- `matrix`: the matrix, packed on its first use, or NULL
- `fixed`: the packed matrix when matrix is NULL
- `commands`: commands to run first, or NULL
- `player`: which view
- `layer`: the draw layer

Returns: 0, or -1 when a table is full

### billboardGroupAddItem

```c
s32 billboardGroupAddItem(u32 key, s32 commands, void *position, f32 scaleX, f32 scaleY, u16 angle, s32 player, s32 layer);
```

Queue one billboard, grouped with the others of its picture.

Parameters:

- `key`: the display list that sets the picture up
- `commands`: the display list to draw
- `position`: where it stands
- `scaleX`: the width scale
- `scaleY`: the height scale
- `angle`: the angle around the line of sight
- `player`: which view
- `layer`: the draw layer

Returns: 0, or -1 when a table is full

### drawLayerRenderGroups

```c
inline void drawLayerRenderGroups(s32 layer, ViewMatrix *views, u16 *perspNorms);
```

No docblock yet.

### billboardGroupsRender

```c
void billboardGroupsRender(s32 bucket, ViewMatrix *views, u16 *perspNorms);
```

Draw the billboards of a layer, grouped by their picture, for each view.

Parameters:

- `bucket`: the layer
- `views`: the view matrix of each player
- `perspNorms`: the perspective scale of each player

### frameBuildViewMatrices

```c
void frameBuildViewMatrices(void);
```

Join camera and projection of each view into one matrix, and draw all layers of the scene but the last.

### frameDrawLayer4

```c
s32 frameDrawLayer4(void);
```

No docblock yet.

### frameStoreCameraMatrices

```c
void frameStoreCameraMatrices(void);
```

No docblock yet.

---

## Related

- Uses: [abi](../../../include/PR/abi.md), [billboard](../../../include/game/billboard.md), [include/game/frame_lists](../../../include/game/frame_lists.md), [sys_80076000](../../../include/game/sys_80076000.md), [bt_common_types_d507c48987bb](../../../include/shared/bt_common_types_d507c48987bb.md), [bt_gfx](../../../include/shared/bt_gfx.md), [bt_player](../../../include/shared/bt_player.md), [bt_records](../../../include/shared/bt_records.md), [bt_span_1000_code_80078e30](../../../include/shared/bt_span_1000_code_80078e30.md), [bt_span_1000_code_8007a470](../../../include/shared/bt_span_1000_code_8007a470.md), [bt_span_1000_code_8007c700](../../../include/shared/bt_span_1000_code_8007c700.md), [bt_span_1000_code_80094704](../../../include/shared/bt_span_1000_code_80094704.md)
- Used By: none
- Related Blobs: none
