<!-- cakeunbake:generated, do not edit by hand -->

[Prev](camera_effect_mode.md) | [Up](../../../Home.md) | [Next](cart_boot.md)

# camera_view

Source: `src/game/sys_80076000/camera_view.c`

## Data

None.

## Functions

### queryObjectInit

```c
void queryObjectInit(QueryObject *arg0, s32 arg1, QueryResult *arg2, s32 arg3);
```

No docblock yet.

### queryRayBlocked

```c
void queryRayBlocked(void *sender, Vec3f *target, Vec3f *result, f32 *start, f32 *fraction);
```

No docblock yet.

### cameraRebuildViewMatrix

```c
s32 cameraRebuildViewMatrix(void *camera);
```

No docblock yet.

### cameraSetAnchor

```c
s32 cameraSetAnchor(AttachedCamera *camera, EffectHeader *anchor);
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
void cameraSetTargetOffset(Unknown800786B0 *record, s32 value);
```

No docblock yet.

### cameraSetAnchorMode

```c
void cameraSetAnchorMode(AttachedCamera *camera, s32 mode);
```

No docblock yet.

### planePointFromBasis

```c
void planePointFromBasis(Unknown800786F4Raw2 *arg0, Unknown800786F4Raw1 *arg1, f32 arg2, f32 arg3, Unknown800786F4Raw0 *arg4);
```

No docblock yet.

### cameraSetLookAt

```c
void cameraSetLookAt(Unknown80078764 *camera, f32 eyeX, f32 eyeY, f32 eyeZ, f32 atX, f32 atY, f32 atZ);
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

### queryObjectUpdateByKind

```c
void queryObjectUpdateByKind(QueryObject *arg0, s32 *arg1);
```

No docblock yet.

### cameraApplyAnchorTarget

```c
void cameraApplyAnchorTarget(Unknown80078CF8 *record, s32 unused, Unknown80078CF8Part1 *source, void *target);
```

No docblock yet.

### cameraApplyAnchorTargetIfEnabled

```c
void cameraApplyAnchorTargetIfEnabled(Unknown80078CF8 *record, s32 unused, s32 enabled, Unknown80078CF8Part1 *source, void *target);
```

No docblock yet.

### videoSchedulerStart

```c
void videoSchedulerStart(s32 threadId, s32 priority, u8 mode, u8 retraceCount, s32 bufferCount);
```

No docblock yet.

---

## Related

- Uses: [mapped_data](../../../include/game/mapped_data.md), [sys_80076000](../../../include/game/sys_80076000.md), [bt_camera](../../../include/shared/bt_camera.md), [bt_records](../../../include/shared/bt_records.md), [code_800e9538](../../../include/span_1000/code_800e9538.md)
- Used By: none
- Related Blobs: none
