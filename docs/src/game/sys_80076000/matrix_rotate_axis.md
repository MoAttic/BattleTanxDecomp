<!-- cakeunbake:generated, do not edit by hand -->

[Prev](matrix_identity.md) | [Up](../../../Home.md) | [Next](matrix_transform.md)

# matrix_rotate_axis

Source: `src/game/sys_80076000/matrix_rotate_axis.c`

## Data

None.

## Functions

### setIdentity

```c
static inline void setIdentity(f32 matrix[4][4]);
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

### objectBuildTransformSinCos

```c
void objectBuildTransformSinCos(void *arg0, void *arg1, void *arg2, s32 arg3, u16 arg4, u16 arg5);
```

No docblock yet.

---

## Related

- Uses: [mapped_data](../../../include/game/mapped_data.md), [sys_80076000](../../../include/game/sys_80076000.md), [code_800e9538](../../../include/span_1000/code_800e9538.md)
- Used By: none
- Related Blobs: none
