<!-- cakeunbake:generated, do not edit by hand -->

[Prev](scene_model_queue.md) | [Up](../../../Home.md) | [Next](scheduler_loop.md)

# scene_visibility

Source: `src/game/sys_80076000/scene_visibility.c`

## Data

None.

## Functions

### drawSceneObject

```c
static inline void drawSceneObject(Scene *scene, SceneObject *object, s32 view);
```

No docblock yet.

### sceneSweepVisibleBounds

```c
void sceneSweepVisibleBounds(Scene *scene);
```

No docblock yet.

### submitLevelObject

```c
static inline void submitLevelObject(Scene *level, SceneObject *obj, s32 view);
```

No docblock yet.

### sceneDispatchViewZones

```c
void sceneDispatchViewZones(Scene *level);
```

No docblock yet.

### levelPointInRadius

```c
static inline s32 levelPointInRadius(f32 y, f32 x, SceneCamera *view);
```

No docblock yet.

### viewReachesPoint

```c
static inline s32 viewReachesPoint(f32 px, f32 py, f32 x, f32 y);
```

Whether a ground point is inside the view distance of a camera.

Parameters:

- `px`: the ground z of the point
- `py`: the ground x of the point
- `x`: the ground z of the camera
- `y`: the ground x of the camera

Returns: 1 when it is inside

### quadInRadius

```c
static inline s32 quadInRadius(f32 (*corners)[2], SceneCamera *view);
```

Whether one of the corners of a quad is near enough to a view.

Parameters:

- `corners`: the ground corners, z first
- `view`: the view

Returns: 1 when one is

### sceneQueueQuadForVisibleViews

```c
void sceneQueueQuadForVisibleViews(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, void *arg5, s32 arg6);
```

Queue a model for each view that is near a ground quad and sees it.

Parameters:

- `arg0`: the scene
- `arg1`: which model
- `arg2`: the matrix
- `arg3`: the draw layer
- `arg4`: the animation frame
- `arg5`: the corners of the quad
- `arg6`: the height of the quad

### withinRadius

```c
static inline s32 withinRadius(f32 px, f32 py, f32 x, f32 y);
```

No docblock yet.

### sceneQuadVisibleMask

```c
s32 sceneQuadVisibleMask(Scene *scene, f32 (*quad)[2]);
```

No docblock yet.

### sceneSphereVisibleMask

```c
u8 sceneSphereVisibleMask(Scene *table, f32 x, f32 y, f32 radius);
```

No docblock yet.

### sceneSpawnForMaskedPlayers

```c
void sceneSpawnForMaskedPlayers(Scene *level, s32 arg1, void *arg2, s32 arg3, s32 arg4, u8 mask);
```

No docblock yet.

### sceneDrawModelIfVisible

```c
void sceneDrawModelIfVisible(s32 scene, s32 model, s32 matrix, s32 layer, s32 phase, void *point);
```

No docblock yet.

### sceneDrawModelIfVisibleMasked

```c
void sceneDrawModelIfVisibleMasked(s32 scene, s32 model, s32 matrix, s32 layer, s32 phase, void *point, u8 enabled);
```

No docblock yet.

### sceneDrawModelIfSphereVisible

```c
void sceneDrawModelIfSphereVisible(Scene *scene, s32 model, void *matrix, void *anchor, s32 layer, s32 phase, f32 *pos, f32 radius);
```

No docblock yet.

### sceneQueueDrawForVisibleViews

```c
void sceneQueueDrawForVisibleViews(s32 scene, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6, s32 arg7, void *point, f32 radius);
```

No docblock yet.

### tableInsertDefaultLimit

```c
void tableInsertDefaultLimit(void *table, s32 model, s32 view, s32 fixed, s32 layer, s32 frame, s32 source, s32 count);
```

Queue model parts for every view with the default view mask.

Behavior:

- Forward the arguments to sceneQueueModelPartsForViews with the mask 0xF.

### sceneQueueBillboardParts

```c
static inline void sceneQueueBillboardParts(Scene *level, s32 model, f32 *point, s32 layer, f32 scaleX, f32 scaleY, u16 angle, Gfx *commands, s32 count, u8 mask);
```

Queue the parts of a model that always face the camera, for some views.

Parameters:

- `level`: the scene
- `model`: which model, or -1 for none
- `point`: where it stands
- `layer`: the draw layer
- `scaleX`: the width scale
- `scaleY`: the height scale
- `angle`: the angle around the line of sight
- `commands`: the commands to run before the part, copied in front of it
- `count`: how many commands
- `mask`: one bit for each view

### sceneQueueSphereForVisibleViews

```c
void sceneQueueSphereForVisibleViews(void *scene, s32 model, void *point, s32 layer, f32 scaleX, f32 scaleY, u16 angle, Gfx *commands, s32 count, f32 radius);
```

Queue a model that always faces the camera for each view that sees its sphere.

Parameters:

- `scene`: the scene
- `model`: which model, or -1 for none
- `point`: where it stands
- `layer`: the draw layer
- `scaleX`: the width scale
- `scaleY`: the height scale
- `angle`: the angle around the line of sight
- `commands`: commands to copy in front of each part
- `count`: how many commands
- `radius`: the radius of the sphere |

### gfxRelocateVertexCommands

```c
void gfxRelocateVertexCommands(Gfx *list, s32 count, s32 offset);
```

No docblock yet.

### gfxRelocateTextureCommands

```c
void gfxRelocateTextureCommands(Gfx *commands, s32 count, s32 offset);
```

No docblock yet.

### gfxListPatchApply

```c
void gfxListPatchApply(void *list, s32 count);
```

No docblock yet.

### gfxListPatchRevert

```c
void gfxListPatchRevert(void *list, s32 count);
```

No docblock yet.

### noopStub80085460

```c
void noopStub80085460(void);
```

No docblock yet.

### noopStub80085468

```c
void noopStub80085468(void);
```

No docblock yet.

### objectComputeBoundingCorners

```c
void objectComputeBoundingCorners(Scene *scene, SceneObject *object, s32 record);
```

Put the box of an object's model on the grid, at the place and heading of the object.

Parameters:

- `scene`: the scene
- `object`: the object
- `record`: its record on the grid |

### viewReaches

```c
static inline s32 viewReaches(f32 x, f32 z, SceneCamera *view);
```

Whether a ground point is inside the view distance of a view.

Parameters:

- `x`: the point along x
- `z`: the point along z
- `view`: the view

Returns: 1 when it is inside, else 0

### partFrame

```c
static inline s32 partFrame(SceneModelPart *part, s32 frame);
```

The display list of a part of a model at one of its frames.

Parameters:

- `part`: the part
- `frame`: the frame, or -1 to run through them and -2 to do so at half the speed

Returns: the number of the display list

### sceneQueuePointForVisibleViews

```c
void sceneQueuePointForVisibleViews(Scene *scene, SceneModelPart *part, ViewMatrix *matrix, Vec3f *point, s32 frame);
```

Queue a part of a model at a point for every view that is near and sees it.

Parameters:

- `scene`: the scene
- `part`: the part
- `matrix`: the matrix
- `point`: the point
- `frame`: the frame, or -1 to run through them and -2 to do so at half the speed |

### soundSetVolumeByNearestPlayer

```c
s32 soundSetVolumeByNearestPlayer(s32 soundId, f32 x, f32 z);
```

No docblock yet.

### soundPlayEffectByNearestPlayerDistance

```c
void soundPlayEffectByNearestPlayerDistance(s32 soundId, f32 x, f32 z, f32 scale);
```

No docblock yet.

### pointInsideBounds

```c
s32 pointInsideBounds(f32 arg0, f32 arg1);
```

No docblock yet.

### sceneMarkModelRef

```c
inline void sceneMarkModelRef(s32 arg0);
```

Mark a model as used.

Parameters:

- `arg0`: which model, or -1 for none |

### sceneMarkPlayerModelRefs

```c
void sceneMarkPlayerModelRefs(void);
```

Mark the models that players bring along as used, so that they stay loaded.

### viewDistanceStepDown

```c
void viewDistanceStepDown(void);
```

No docblock yet.

### viewDistanceStepUp

```c
void viewDistanceStepUp(void);
```

No docblock yet.

---

## Related

- Uses: [sys_80076000](../../../include/game/sys_80076000.md), [bt_gfx](../../../include/shared/bt_gfx.md), [bt_records](../../../include/shared/bt_records.md), [bt_span_1000_code_8007a470](../../../include/shared/bt_span_1000_code_8007a470.md), [bt_span_1000_code_800824e4](../../../include/shared/bt_span_1000_code_800824e4.md)
- Used By: none
- Related Blobs: none
