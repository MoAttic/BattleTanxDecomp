<!-- cakeunbake:generated, do not edit by hand -->

[Prev](frame_lists.md) | [Up](../../../Home.md) | [Next](frame_prim_color.md)

# frame_matrix_lists

Source: `src/game/sys_80076000/frame_matrix_lists.c`

## Data

### struct FrameFinishTask

```c
struct FrameFinishTask
```

No docblock yet.

### struct FrameFinishLists

```c
struct FrameFinishLists
```

No docblock yet.

### struct Record8008332CA

```c
struct Record8008332CA
```

No docblock yet.

## Functions

### frameFinishAndSendTask

```c
void *frameFinishAndSendTask(s32 *arg0, void *arg1);
```

No docblock yet.

### frameLoadMatrixMain

```c
u32 frameLoadMatrixMain(s32 source, u8 flags, u16 perspNorm);
```

No docblock yet.

### frameLoadMatrixOverlay

```c
u32 frameLoadMatrixOverlay(u32 source, u8 flags, u16 perspNorm);
```

No docblock yet.

### matrixAppendCachedList0

```c
void matrixAppendCachedList0(Unknown8007E75CPart1 *source, u8 flags);
```

No docblock yet.

### matrixAppendCachedList1

```c
void matrixAppendCachedList1(Unknown8007E694Part1 *matrix, u8 params);
```

No docblock yet.

### matrixAppendCachedList0Alt

```c
void matrixAppendCachedList0Alt(Unknown8007E75CPart1 *source, u8 flags);
```

No docblock yet.

### matrixAppendCachedList1Alt

```c
void matrixAppendCachedList1Alt(Unknown8007E694Part1 *matrix, u8 params);
```

No docblock yet.

### frameLoadProjectionMain

```c
void frameLoadProjectionMain(void *view, u16 perspNorm);
```

No docblock yet.

### frameLoadProjectionOverlay

```c
void frameLoadProjectionOverlay(Unknown8007E9C8Part1 *proj, u16 perspNorm);
```

No docblock yet.

### gfxAppendSlotMatrixList0

```c
s32 gfxAppendSlotMatrixList0(s32 params);
```

No docblock yet.

### gfxAppendSlotMatrixList1

```c
s32 gfxAppendSlotMatrixList1(s32 params);
```

No docblock yet.

### gfxAppendMatrixAddressList0

```c
void gfxAppendMatrixAddressList0(u32 address, s32 params);
```

No docblock yet.

### gfxAppendMatrixAddressList0Alt

```c
void gfxAppendMatrixAddressList0Alt(u32 address, s32 params);
```

No docblock yet.

### gfxAppendPerspNormMatrix

```c
void gfxAppendPerspNormMatrix(u32 matrix, u8 flags, u16 perspNorm);
```

No docblock yet.

### matrixPackAppendList0

```c
u32 matrixPackAppendList0(u32 source, u8 flags);
```

No docblock yet.

### matrixPackAppendList1

```c
u32 matrixPackAppendList1(s32 source, s32 flags);
```

No docblock yet.

### matrixPackAppendList0Alt

```c
u32 matrixPackAppendList0Alt(s32 source, s32 flags);
```

No docblock yet.

### matrixPackAppendList1Alt

```c
u32 matrixPackAppendList1Alt(u32 source, u8 flags);
```

No docblock yet.

### frameCallList0

```c
void frameCallList0(Gfx *displayList);
```

No docblock yet.

### frameCallList1

```c
void frameCallList1(void *displayList);
```

No docblock yet.

### frameCallList2

```c
void frameCallList2(void *displayList);
```

No docblock yet.

### frameCopyCommands

```c
void frameCopyCommands(u32 count, const Gfx *commands);
```

No docblock yet.

### frameAppendCommands

```c
void frameAppendCommands(s32 count, Gfx *commands);
```

No docblock yet.

### frameCurrentSlot

```c
FrameSlot *frameCurrentSlot(void);
```

No docblock yet.

### frameListsOffsetD8Get

```c
void *frameListsOffsetD8Get(void);
```

No docblock yet.

### frameFlipLists

```c
s32 frameFlipLists(void);
```

No docblock yet.

### frameGetState

```c
void *frameGetState(void);
```

No docblock yet.

### frameFindPixelBufferInline

```c
static __inline__ s16 frameFindPixelBufferInline(u16 *pixels);
```

No docblock yet.

### frameSetBuffer

```c
void frameSetBuffer(s32 slot, void *pixels);
```

No docblock yet.

### frameGetBuffer

```c
void *frameGetBuffer(s32 slot);
```

No docblock yet.

### gameUpdateByScreenState

```c
s32 gameUpdateByScreenState(void);
```

No docblock yet.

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
s32 drawGroupAddItem(Gfx *key, Gfx *list, void *view, void *fixed, Gfx *commands, s32 player, s32 layer);
```

No docblock yet.

### billboardGroupAddItem

```c
s32 billboardGroupAddItem(u32 key, s32 commands, void *position, f32 scaleX, f32 scaleY, u16 angle, s32 player, s32 layer);
```

No docblock yet.

### drawLayerRenderGroups

```c
inline void drawLayerRenderGroups(s32 layer, ViewMatrix *views, u16 *perspNorms);
```

No docblock yet.

### billboardGroupsRender

```c
void billboardGroupsRender(s32 bucket, void *matrices, u16 *indices);
```

No docblock yet.

### frameBuildViewMatrices

```c
s32 frameBuildViewMatrices(void);
```

No docblock yet.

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

### value80125854Get

```c
s32 value80125854Get(void);
```

No docblock yet.

### value80125854Set

```c
void value80125854Set(s32 arg0);
```

No docblock yet.

### scratchPoolReset

```c
int scratchPoolReset(void);
```

No docblock yet.

### scratchPoolAlloc

```c
u8 *scratchPoolAlloc(s32 size);
```

No docblock yet.

### value80125850Get

```c
s32 value80125850Get(void);
```

No docblock yet.

### levelSetupForMode

```c
void levelSetupForMode(s32 arg0, s32 *arg1);
```

No docblock yet.

### sceneGet

```c
Scene *sceneGet(void);
```

No docblock yet.

### polygonPointDistanceClass

```c
s32 polygonPointDistanceClass(struct PolygonPoint *a, struct PolygonPoint *b, s32 mode);
```

No docblock yet.

### sceneUpdateViewCones

```c
void sceneUpdateViewCones(Scene *scene);
```

No docblock yet.

### sceneModelPartFrameIndex

```c
s32 sceneModelPartFrameIndex(SceneModelPart *owner, s32 index);
```

No docblock yet.

### sceneAddModelPartDrawItem

```c
void sceneAddModelPartDrawItem(Scene *level, s32 arg1, void *arg2, void *arg3, s32 arg4, s32 arg5, s32 index);
```

No docblock yet.

### sceneAddBillboardPartDrawItem

```c
void sceneAddBillboardPartDrawItem(Scene *arg0, s32 arg1, void *arg2, void *arg3, s32 arg4, s32 arg5, s32 arg6, s32 arg7);
```

No docblock yet.

### sceneFrameCommands

```c
static Gfx *sceneFrameCommands(Gfx *key, SceneModelPart *part, s32 frame);
```

No docblock yet.

### sceneQueueModelPartsMasked

```c
void sceneQueueModelPartsMasked(Scene *scene, s32 model, void *view, s32 layer, s32 frame, u8 mask, Gfx *source, s32 count, Gfx *override);
```

No docblock yet.

### sceneQueueModelPartsForViews

```c
void sceneQueueModelPartsForViews(void *table, s32 model, s32 view, s32 fixed, s32 layer, s32 frame, s32 source, s32 count, s32 mask);
```

No docblock yet.

### sceneQueueBillboardParts

```c
void sceneQueueBillboardParts(void *arg0, s32 arg1, void *arg2, f32 arg3, f32 arg4, u16 arg5, Gfx *arg6, s32 arg7, s32 arg8, u8 arg9);
```

No docblock yet.

### pointInsideRadius

```c
s32 pointInsideRadius(s32 base, s32 index, f32 x, f32 z);
```

No docblock yet.

---

## Related

- Uses: [abi](../../../include/PR/abi.md), [billboard](../../../include/game/billboard.md), [include/game/frame_lists](../../../include/game/frame_lists.md), [mapped_data](../../../include/game/mapped_data.md), [sys_80076000](../../../include/game/sys_80076000.md), [bt_common_types_d507c48987bb](../../../include/shared/bt_common_types_d507c48987bb.md), [bt_gfx](../../../include/shared/bt_gfx.md), [bt_player](../../../include/shared/bt_player.md), [bt_records](../../../include/shared/bt_records.md), [bt_span_1000_code_80078e30](../../../include/shared/bt_span_1000_code_80078e30.md), [bt_span_1000_code_8007a470](../../../include/shared/bt_span_1000_code_8007a470.md), [bt_span_1000_code_8007c700](../../../include/shared/bt_span_1000_code_8007c700.md), [bt_span_1000_code_80091a60](../../../include/shared/bt_span_1000_code_80091a60.md), [code_800a27d0](../../../include/span_1000/code_800a27d0.md), [code_800e9538](../../../include/span_1000/code_800e9538.md)
- Used By: none
- Related Blobs: none
