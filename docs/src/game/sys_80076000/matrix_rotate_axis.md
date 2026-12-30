<!-- cakeunbake:generated, do not edit by hand -->

[Prev](list_node_unlink.md) | [Up](../../../Home.md) | [Next](member_getter.md)

# matrix_rotate_axis

Source: `src/game/sys_80076000/matrix_rotate_axis.c`

## Data

None.

## Functions

### matrixIdentity

```c
inline void matrixIdentity(f32 matrix[4][4]);
```

No docblock yet.

### vec3CopyToUnk30

```c
void vec3CopyToUnk30(ViewMatrix *dst, float *src);
```

No docblock yet.

### matrixSetYRotationScaled

```c
void matrixSetYRotationScaled(void *target, f32 x, f32 z, u16 heading);
```

No docblock yet.

### targetSetRotationBasis

```c
void targetSetRotationBasis(void *target, f32 x, f32 y, f32 z, u16 heading);
```

No docblock yet.

### matrixSetYRotationTranslation

```c
void matrixSetYRotationTranslation(f32 matrix[4][4], f32 x, f32 y, f32 z, f32 sine, f32 cosine);
```

No docblock yet.

### matrixFromEulerAngles16

```c
inline void matrixFromEulerAngles16(f32 matrix[4][4], u16 yaw, u16 pitch, u16 roll);
```

No docblock yet.

### matrixFromEulerRadians

```c
void matrixFromEulerRadians(f32 m[4][4], f32 *angles);
```

No docblock yet.

### matrixSetAxisAngle

```c
void matrixSetAxisAngle(f32 m[4][4], f32 x, f32 y, f32 z, f32 degrees);
```

No docblock yet.

### matrixRotateVector

```c
void matrixRotateVector(EffectMatrix16 *matrix, Vec3f *v, Vec3f *out);
```

No docblock yet.

### matrixRotateVectorArray

```c
void matrixRotateVectorArray(f32 matrix[4][4], f32 v[3], f32 out[3]);
```

No docblock yet.

### matrixTransformPoint

```c
inline void matrixTransformPoint(f32 m[4][4], Vec3f *in, Vec3f *out);
```

No docblock yet.

### matrixTransformPointProjected

```c
f32 matrixTransformPointProjected(void *matrix, void *in, void *out);
```

No docblock yet.

### matrixScaleRotationPart

```c
void matrixScaleRotationPart(f32 src[4][4], f32 dst[4][4], f32 scale);
```

No docblock yet.

### matrixMultiply4x4

```c
void matrixMultiply4x4(f32 first[4][4], f32 second[4][4], f32 output[4][4]);
```

No docblock yet.

### matrixMultiply3x3

```c
void matrixMultiply3x3(f32 first[4][4], f32 second[4][4], f32 output[4][4]);
```

No docblock yet.

### matrixViewFromModel

```c
void matrixViewFromModel(f32 src[4][4], f32 view[4][4], f32 eye[3], f32 at[3]);
```

No docblock yet.

### matrixTranspose3x3

```c
void matrixTranspose3x3(float src[][4], float dst[][4]);
```

No docblock yet.

### matrixScaleRows

```c
void matrixScaleRows(f32 matrix[4][4], f32 x, f32 y, f32 z);
```

No docblock yet.

### matrixRotateZByAngle

```c
void matrixRotateZByAngle(EffectMatrix16 *target, EffectMatrix16 *matrix, u16 angle);
```

No docblock yet.

### matrixRotateYByAngle

```c
void matrixRotateYByAngle(f32 src[4][4], f32 dst[4][4], u16 angle);
```

No docblock yet.

### matrixRotateXByAngle

```c
void matrixRotateXByAngle(f32 source[4][4], f32 output[4][4], u16 angle);
```

No docblock yet.

### matrixPlace

```c
static inline void matrixPlace(f32 (*matrix)[4], Vec3f *point);
```

Move a matrix to a point.

Parameters:

- `matrix`: the matrix
- `point`: the point

### objectBuildTransformSinCos

```c
void objectBuildTransformSinCos(ViewMatrix *out, Vec3f *pivot, Vec3f *position, u16 yaw, u16 pitch, u16 roll);
```

Build the matrix that turns an object about its pivot and puts it in its place.

Parameters:

- `out`: receives the matrix
- `pivot`: the point of the model it turns about
- `position`: where that point stands
- `yaw`: the turn to the side
- `pitch`: the turn up and down
- `roll`: the tilt

---

## Related

- Uses: [ai_commands](../../../include/game/ai_commands.md), [sys_80076000](../../../include/game/sys_80076000.md), [bt_gfx](../../../include/shared/bt_gfx.md), [bt_span_1000_code_8008b1f0](../../../include/shared/bt_span_1000_code_8008b1f0.md)
- Used By: none
- Related Blobs: none
