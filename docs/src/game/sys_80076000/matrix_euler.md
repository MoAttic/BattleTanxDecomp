<!-- cakeunbake:generated, do not edit by hand -->

[Prev](list_node_unlink.md) | [Up](../../../Home.md) | [Next](matrix_identity.md)

# matrix_euler

Source: `src/game/sys_80076000/matrix_euler.c`

## Data

### struct Record800A76BCA

```c
struct Record800A76BCA
```

No docblock yet.

### struct Record800A7744A

```c
struct Record800A7744A
```

No docblock yet.

## Functions

### matrixSetYRotationScaled

```c
void matrixSetYRotationScaled(void *arg0, s32 arg1, s32 arg2, s32 arg3);
```

No docblock yet.

### targetSetRotationBasis

```c
void targetSetRotationBasis(void *target, s32 value14, f32 height, s32 value10, u16 flags);
```

No docblock yet.

### matrixSetYRotationTranslation

```c
void matrixSetYRotationTranslation(f32 matrix[4][4], f32 x, f32 y, f32 z, f32 sine, f32 cosine);
```

No docblock yet.

### matrixFromEulerAngles16

```c
void matrixFromEulerAngles16(f32 matrix[4][4], u16 yaw, u16 pitch, u16 roll);
```

No docblock yet.

### matrixFromEulerRadians

```c
void matrixFromEulerRadians(f32 m[4][4], f32 *angles);
```

No docblock yet.

---

## Related

- Uses: [ai_commands](../../../include/game/ai_commands.md), [mapped_data](../../../include/game/mapped_data.md), [sys_80076000](../../../include/game/sys_80076000.md)
- Used By: none
- Related Blobs: none
