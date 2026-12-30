<!-- cakeunbake:generated, do not edit by hand -->

[Prev](mesh_edges.md) | [Up](../../../Home.md) | [Next](model_vertex_blend.md)

# mesh_load_level

Source: `src/game/sys_80076000/mesh_load_level.c`

## Data

None.

## Functions

### effectSpawnKind0A

```c
EffectKind0A *effectSpawnKind0A(f32 *pos, s32 arg);
```

No docblock yet.

### stateCompleteResult

```c
void stateCompleteResult(struct EffectKind0A *state, s32 *result);
```

No docblock yet.

### noopStub800DDA00

```c
void noopStub800DDA00(void);
```

No docblock yet.

### meshRelocate

```c
static inline void meshRelocate(u32 size);
```

Turn the offsets of a loaded navigation mesh into pointers and set where its memory ends.

Parameters:

- `size`: the size of the memory the mesh stands in

### meshLoadForLevel

```c
void meshLoadForLevel(u32 size, NavigationMesh *mesh, s32 index);
```

Load and unpack the navigation mesh of a level into the given memory. A level without one clears the mesh.

Parameters:

- `size`: the size of the memory in bytes
- `mesh`: the memory the mesh is loaded to
- `index`: the level

### counterNextId

```c
u32 counterNextId(void);
```

No docblock yet.

### meshDisableKinds9To14

```c
void meshDisableKinds9To14(void);
```

No docblock yet.

### forwardCallEC644

```c
void forwardCallEC644(void);
```

No docblock yet.

---

## Related

- Uses: [sys_80076000](../../../include/game/sys_80076000.md), [bt_navigation_mesh](../../../include/shared/bt_navigation_mesh.md), [bt_rom_assets](../../../include/shared/bt_rom_assets.md), [bt_span_1000_code_8008b1f0](../../../include/shared/bt_span_1000_code_8008b1f0.md), [bt_span_1000_code_80091a60](../../../include/shared/bt_span_1000_code_80091a60.md), [bt_span_1000_code_800dad5c](../../../include/shared/bt_span_1000_code_800dad5c.md)
- Used By: none
- Related Blobs: none
