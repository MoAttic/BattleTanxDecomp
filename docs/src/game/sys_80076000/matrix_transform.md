<!-- cakeunbake:generated, do not edit by hand -->

[Prev](matrix_rotate_axis.md) | [Up](../../../Home.md) | [Next](member_getter.md)

# matrix_transform

Source: `src/game/sys_80076000/matrix_transform.c`

## Data

None.

## Functions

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
void matrixTransformPoint(f32 m[4][4], Vec3f *in, Vec3f *out);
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

### setIdentity

```c
static inline void setIdentity(f32 matrix[4][4], const f32 *one);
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

---

## Related

- Uses: [mapped_data](../../../include/game/mapped_data.md), [sys_80076000](../../../include/game/sys_80076000.md), [bt_span_1000_code_8008b1f0](../../../include/shared/bt_span_1000_code_8008b1f0.md), [code_800e9538](../../../include/span_1000/code_800e9538.md)
- Used By: none
- Related Blobs: none
