<!-- cakeunbake:generated, do not edit by hand -->

[Prev](scene_clip_edge.md) | [Up](../../../Home.md) | [Next](scene_visibility.md)

# scene_model_queue

Source: `src/game/sys_80076000/scene_model_queue.c`

## Data

None.

## Functions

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
inline u8 *scratchPoolAlloc(s32 size);
```

No docblock yet.

### value80125850Get

```c
s32 value80125850Get(void);
```

No docblock yet.

### levelSetupForMode

```c
void levelSetupForMode(s32 level, s32 *entries);
```

Load a level into the scratch memory: its mesh for driving, the list of models it needs, and the scene itself.

Parameters:

- `level`: the level
- `entries`: what each of the four players selected

### sceneGet

```c
Scene *sceneGet(void);
```

No docblock yet.

### polygonPointDistanceClass

```c
inline s32 polygonPointDistanceClass(struct PolygonPoint *a, struct PolygonPoint *b, s32 mode);
```

No docblock yet.

### sceneUpdateViewCones

```c
void sceneUpdateViewCones(Scene *scene);
```

Move the view cone of each player to its camera, or switch culling off when the camera looks straight down.

Parameters:

- `scene`: the scene |

### sceneModelPartFrameIndex

```c
inline s32 sceneModelPartFrameIndex(SceneModelPart *owner, s32 index);
```

No docblock yet.

### sceneModelPartAnimation

```c
static inline u16 sceneModelPartAnimation(SceneModelPart *part);
```

Tell whether a model part is animated.

Parameters:

- `part`: the part

Returns: where its frames start and how many they are, 0 when it stands still

### sceneAddModelPartDrawItem

```c
void sceneAddModelPartDrawItem(Scene *scene, s32 model, ViewMatrix *matrix, s32 (*fixed)[4], s32 layer, s32 frame, s32 player);
```

Queue the parts of a model for one view. How far the model is from the view decides its detail.

Parameters:

- `scene`: the scene
- `model`: the model, or -1
- `matrix`: its matrix, or NULL
- `fixed`: its packed matrix when matrix is NULL
- `layer`: the draw layer
- `frame`: the frame of an animated part, -1 or -2 for the running ones
- `player`: which view

### sceneAddBillboardPartDrawItem

```c
void sceneAddBillboardPartDrawItem(Scene *scene, s32 model, ViewMatrix *matrix, s32 (*fixed)[4], s32 layer, s32 lastLayer, s32 frame, s32 player);
```

Queue the parts of a model for one view, with the last part in a layer of its own.

Parameters:

- `scene`: the scene
- `model`: the model, or -1
- `matrix`: its matrix, or NULL
- `fixed`: its packed matrix when matrix is NULL
- `layer`: the draw layer
- `lastLayer`: the draw layer of the last part
- `frame`: the frame of an animated part, -1 or -2 for the running ones
- `player`: which view

### sceneAddModelMasked

```c
static inline void sceneAddModelMasked(Scene *scene, s32 model, ViewMatrix *matrix, s32 layer, s32 frame, u8 mask, s32 players);
```

Queue the parts of a model for each view a mask names.

Parameters:

- `scene`: the scene
- `model`: the model
- `matrix`: its matrix
- `layer`: the draw layer
- `frame`: the frame of an animated part, -1 or -2 for the running ones
- `mask`: one bit for each view
- `players`: how many views there are

### sceneQueueModelPartsMasked

```c
void sceneQueueModelPartsMasked(Scene *scene, s32 model, ViewMatrix *matrix, s32 layer, s32 frame, u8 mask, Gfx *source, s32 count, Gfx *override);
```

Queue the parts of a model for each view a mask names, after a list of commands that sets its colors.

Parameters:

- `scene`: the scene
- `model`: the model, or -1
- `matrix`: its matrix
- `layer`: the draw layer
- `frame`: the frame of an animated part, -1 or -2 for the running ones
- `mask`: one bit for each view
- `source`: the commands in front of each part, or NULL for the plain model
- `count`: how many commands there are
- `override`: the picture of all parts, or NULL for the picture of each part

### sceneQueueModelPartsForViews

```c
void sceneQueueModelPartsForViews(Scene *scene, s32 model, ViewMatrix *matrix, s32 (*fixed)[4], s32 layer, s32 frame, Gfx *source, s32 count, s32 mask);
```

Queue the parts of a model for the views of a mask, with commands of the caller in front of each part when there are any.

Parameters:

- `scene`: the scene
- `model`: the model, or -1
- `matrix`: its matrix, or NULL
- `fixed`: its packed matrix when matrix is NULL
- `layer`: the draw layer
- `frame`: the frame of an animated part, -1 or -2 for the running ones
- `source`: the commands of the caller
- `count`: how many
- `mask`: one bit for each view

### sceneQueueBillboardParts

```c
void sceneQueueBillboardParts(Scene *scene, s32 model, Vec3f *position, f32 scaleX, f32 scaleY, u16 angle, Gfx *source, s32 count, s32 layer, u8 mask);
```

Queue the parts of a flat model for the views of a mask, turned to each view.

Parameters:

- `scene`: the scene
- `model`: the model, or -1
- `position`: where it stands
- `scaleX`: the width scale
- `scaleY`: the height scale
- `angle`: the angle around the line of sight
- `source`: the commands of the caller
- `count`: how many
- `layer`: the draw layer
- `mask`: one bit for each view

### pointInsideRadius

```c
s32 pointInsideRadius(s32 base, s32 index, f32 x, f32 z);
```

No docblock yet.

---

## Related

- Uses: [abi](../../../include/PR/abi.md), [billboard](../../../include/game/billboard.md), [data_records](../../../include/game/data_records.md), [include/game/frame_lists](../../../include/game/frame_lists.md), [sys_80076000](../../../include/game/sys_80076000.md), [bt_common_types_d507c48987bb](../../../include/shared/bt_common_types_d507c48987bb.md), [bt_gfx](../../../include/shared/bt_gfx.md), [bt_navigation_mesh](../../../include/shared/bt_navigation_mesh.md), [bt_player](../../../include/shared/bt_player.md), [bt_records](../../../include/shared/bt_records.md), [bt_span_1000_code_80078e30](../../../include/shared/bt_span_1000_code_80078e30.md), [bt_span_1000_code_8007a470](../../../include/shared/bt_span_1000_code_8007a470.md), [bt_span_1000_code_8007c700](../../../include/shared/bt_span_1000_code_8007c700.md), [bt_span_1000_code_80091a60](../../../include/shared/bt_span_1000_code_80091a60.md), [bt_span_1000_code_80094704](../../../include/shared/bt_span_1000_code_80094704.md)
- Used By: none
- Related Blobs: none
