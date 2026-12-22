<!-- cakeunbake:generated, do not edit by hand -->

[Prev](scene_clip_edge.md) | [Up](../../../Home.md) | [Next](scheduler_loop.md)

# scene_visibility

Source: `src/game/sys_80076000/scene_visibility.c`

## Data

### struct Record8008463CA

```c
struct Record8008463CA
```

No docblock yet.

### struct Record8008463CB

```c
struct Record8008463CB
```

No docblock yet.

### struct Record80085D84A

```c
struct Record80085D84A
```

No docblock yet.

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

### sceneQueueQuadForVisibleViews

```c
void sceneQueueQuadForVisibleViews(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, void *arg5, s32 arg6);
```

No docblock yet.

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
u8 sceneSphereVisibleMask(Unknown8008488CPart1 *table, f32 x, f32 y, f32 radius);
```

No docblock yet.

### sceneSpawnForMaskedPlayers

```c
void sceneSpawnForMaskedPlayers(Scene *level, s32 arg1, void *arg2, s32 arg3, s32 arg4, u8 mask);
```

No docblock yet.

### levelPointInRadius

```c
static inline s32 levelPointInRadius(f32 y, f32 x, SceneView *view);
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

### sceneQueueSphereForVisibleViews

```c
void sceneQueueSphereForVisibleViews(void *arg0, s32 arg1, void *arg2, s32 arg3, f32 arg4, f32 arg5, u16 arg6, Gfx *arg7, s32 arg8, f32 arg9);
```

No docblock yet.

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
void objectComputeBoundingCorners(void *arg0, void *arg1, s32 arg2);
```

No docblock yet.

### sceneQueuePointForVisibleViews

```c
void sceneQueuePointForVisibleViews(s32 session, s32 model, Unknown8008FC9C *xf, void *position, s32 frame);
```

Queue a model at a point for every view that sees it.

Behavior:

- For each active view, skip it when the point is out of its range or culled by its view cone. Otherwise pick the animation command list for the frame and add the draw item for that view.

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
void sceneMarkModelRef(s32 arg0);
```

No docblock yet.

### sceneMarkPlayerModelRefs

```c
void sceneMarkPlayerModelRefs(void);
```

No docblock yet.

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

- Uses: [mapped_data](../../../include/game/mapped_data.md), [sys_80076000](../../../include/game/sys_80076000.md), [bt_gfx](../../../include/shared/bt_gfx.md), [bt_records](../../../include/shared/bt_records.md), [bt_span_1000_code_8007a470](../../../include/shared/bt_span_1000_code_8007a470.md), [bt_span_1000_code_800824e4](../../../include/shared/bt_span_1000_code_800824e4.md), [code_800e9538](../../../include/span_1000/code_800e9538.md)
- Used By: none
- Related Blobs: none
