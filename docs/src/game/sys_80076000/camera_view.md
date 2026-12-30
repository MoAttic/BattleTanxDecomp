<!-- cakeunbake:generated, do not edit by hand -->

[Prev](camera_effect_mode.md) | [Up](../../../Home.md) | [Next](cart_boot.md)

# camera_view

Source: `src/game/sys_80076000/camera_view.c`

## Data

None.

## Functions

### queryObjectInit

```c
void queryObjectInit(AttachedCamera *camera, Vec3f *offset, EffectHeader *anchor, s32 mode);
```

Start a camera behind a thing.

Parameters:

- `camera`: the camera
- `offset`: where the eye is from the thing, and behind it where the camera looks
- `anchor`: the thing
- `mode`: what the thing is asked for

### queryRayBlocked

```c
void queryRayBlocked(AttachedCamera *camera, Vec3f *target, Vec3f *result, f32 *start, f32 *fraction);
```

Pull the eye of a camera in front of a wall that stands between it and what it follows.

Parameters:

- `camera`: the camera
- `target`: where the eye should be
- `result`: where the eye goes
- `start`: where the thing is
- `fraction`: where the part of the way that is free goes

### cameraRebuildViewMatrix

```c
void cameraRebuildViewMatrix(AttachedCamera *camera);
```

Move a camera with the thing it follows and build its view: it blends to a new place, stays in front of walls and spins when its unit teleports.

Parameters:

- `camera`: the camera

### cameraSetAnchor

```c
void cameraSetAnchor(AttachedCamera *camera, EffectHeader *anchor);
```

No docblock yet.

### cameraSetEyeOffset

```c
void cameraSetEyeOffset(AttachedCamera *camera, Vec3f *offset);
```

No docblock yet.

### cameraSetEyeOffsetBlended

```c
void cameraSetEyeOffsetBlended(AttachedCamera *camera, Vec3f *offset);
```

No docblock yet.

### cameraSetTargetOffset

```c
void cameraSetTargetOffset(AttachedCamera *record, s32 value);
```

No docblock yet.

### cameraSetAnchorMode

```c
void cameraSetAnchorMode(AttachedCamera *camera, s32 mode);
```

No docblock yet.

### planePointFromBasis

```c
void planePointFromBasis(AttachedCamera *arg0, Vec3f *arg1, f32 arg2, f32 arg3, Vec3f *arg4);
```

No docblock yet.

### cameraSetLookAt

```c
void cameraSetLookAt(AttachedCamera *camera, f32 eyeX, f32 eyeY, f32 eyeZ, f32 atX, f32 atY, f32 atZ);
```

No docblock yet.

### cameraResetMotion

```c
void cameraResetMotion(AttachedCamera *camera);
```

No docblock yet.

### cameraEffectCreate

```c
void *cameraEffectCreate(f32 x, f32 z, u16 angle, s8 mode, u8 index);
```

No docblock yet.

### cameraPickUnit

```c
static inline CombatUnit *cameraPickUnit(CameraEffect *camera, s32 mode);
```

The unit a watching player takes over: the first active one in mode 2, or by the visibility rules.

Parameters:

- `camera`: the camera
- `mode`: 2 for the first active unit, 0 for the rules

Returns: the unit, or NULL

### queryObjectUpdateByKind

```c
void queryObjectUpdateByKind(QueryObject *arg0, s32 *arg1);
```

Move the camera of an effect for this frame, by the camera kind.

Parameters:

- `arg0`: the camera effect
- `arg1`: where the new state of the effect goes |

### cameraApplyAnchorTarget

```c
void cameraApplyAnchorTarget(CameraEffect *record, s32 unused, AnchorFrame *source, void *target);
```

No docblock yet.

### cameraApplyAnchorTargetIfEnabled

```c
void cameraApplyAnchorTargetIfEnabled(CameraEffect *record, s32 unused, s32 enabled, AnchorFrame *source, void *target);
```

No docblock yet.

### videoSchedulerStart

```c
void videoSchedulerStart(s32 threadId, s32 priority, u8 mode, u8 retraceCount, s32 bufferCount);
```

No docblock yet.

---

## Related

- Uses: [sys_80076000](../../../include/game/sys_80076000.md), [bt_camera](../../../include/shared/bt_camera.md), [bt_records](../../../include/shared/bt_records.md), [bt_span_1000_code_8008b1f0](../../../include/shared/bt_span_1000_code_8008b1f0.md), [bt_span_1000_code_80091a60](../../../include/shared/bt_span_1000_code_80091a60.md), [bt_span_1000_code_80094704](../../../include/shared/bt_span_1000_code_80094704.md), [bt_unit](../../../include/shared/bt_unit.md)
- Used By: none
- Related Blobs: none
