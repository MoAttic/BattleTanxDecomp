<!-- cakeunbake:generated, do not edit by hand -->

[Prev](menu_scenes.md) | [Up](../../../Home.md) | [Next](mesh_load_level.md)

# mesh_edges

Source: `src/game/sys_80076000/mesh_edges.c`

## Data

None.

## Functions

### edgeLength

```c
static inline f32 edgeLength(f32 *a, f32 *b);
```

No docblock yet.

### edgeNormalizeScaled

```c
void edgeNormalizeScaled(f32 *from, f32 *to, f32 scale, f32 *out);
```

No docblock yet.

### meshEdgeVertices

```c
void meshEdgeVertices(s32 index, u16 *first, u16 *second);
```

No docblock yet.

### meshVertex

```c
static inline struct PolygonPoint *meshVertex(u16 *index);
```

No docblock yet.

### meshCornerEdgeVertices

```c
void meshCornerEdgeVertices(u16 corner, struct PolygonPoint **start, struct PolygonPoint **end);
```

No docblock yet.

### meshDisableKind

```c
void meshDisableKind(u8 kind);
```

No docblock yet.

### meshCellEnabled

```c
u8 meshCellEnabled(u16 cell);
```

No docblock yet.

### byteAnd

```c
s32 byteAnd(s32 arg0, s32 arg1);
```

No docblock yet.

---

## Related

- Uses: [abi](../../../include/PR/abi.md), [horizontal_length](../../../include/game/horizontal_length.md), [mapped_data](../../../include/game/mapped_data.md), [sys_80076000](../../../include/game/sys_80076000.md), [bt_navigation_mesh](../../../include/shared/bt_navigation_mesh.md), [bt_span_1000_code_80091a60](../../../include/shared/bt_span_1000_code_80091a60.md), [code_800e9538](../../../include/span_1000/code_800e9538.md)
- Used By: none
- Related Blobs: none
