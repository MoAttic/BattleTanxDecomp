<!-- cakeunbake:generated, do not edit by hand -->

[Prev](unit_sound_stop.md) | [Up](../../../Home.md) | [Next](video_fade.md)

# vertex_color_scale

Source: `src/game/sys_80076000/vertex_color_scale.c`

## Data

None.

## Functions

### colorScaleClamped

```c
inline void colorScaleClamped(u8 *arg0, f32 arg1);
```

Scale the three color bytes of a vertex and hold each at 255.

Parameters:

- `arg0`: the vertex
- `arg1`: the scale |

### vertexColorsScale

```c
inline void vertexColorsScale(s32 count, FrameVertex *vertices, f32 scale);
```

Scale the colors of some vertices.

Parameters:

- `count`: how many vertices
- `vertices`: the vertices
- `scale`: the scale |

### displayListScaleVertexColors

```c
void displayListScaleVertexColors(s32 *list, f32 scale);
```

Scale the colors of every vertex a display list loads.

Parameters:

- `list`: the display list
- `scale`: the scale |

### sceneRegisterKeyA

```c
inline s32 sceneRegisterKeyA(ResourceBank *owner, s32 key, s32 value, s32 addRef);
```

No docblock yet.

### sceneRegisterKeyB

```c
inline s32 sceneRegisterKeyB(ResourceBank *owner, s32 key, s32 value, s32 addRef);
```

No docblock yet.

### modelCacheAddModel

```c
s32 modelCacheAddModel(ResourceBank *bank, s32 index, s32 hold);
```

Count one more user of a model part and register its vertices and display list on the first use.

Parameters:

- `bank`: the resource bank
- `index`: which model part
- `hold`: nonzero to keep it loaded

Returns: 0, or -1 when the part or a table is out of range

### sceneLoadGroupRefCounted

```c
s32 sceneLoadGroupRefCounted(ResourceBank *bank, s32 group, s32 hold);
```

No docblock yet.

### sceneLoadGroupSetRefCounted

```c
s32 sceneLoadGroupSetRefCounted(ResourceBank *bank, s32 set, s32 hold);
```

No docblock yet.

### sceneLoadGroup

```c
inline s32 sceneLoadGroup(ResourceBank *bank, s32 group);
```

Count the use of a set of models, and of each group in it.

Parameters:

- `bank`: the resource tables
- `group`: which set

Returns: 0, or -1 when there is no such set or a group is missing

### sceneLoadResourceLayout

```c
s32 sceneLoadResourceLayout(ResourceBank *bank, s32 number);
```

Count what a level loads: each model set and model its placements use, then give every used resource its place and size in the scene.

Parameters:

- `bank`: the resources
- `number`: the level

Returns: how many placements it has, -1 when a resource does not fit

### sceneSwapPlayerTextures

```c
void sceneSwapPlayerTextures(ResourceBank *ctx, s32 player, u32 *slots);
```

No docblock yet.

### tableFindIndexById9370

```c
s32 tableFindIndexById9370(ResourceBank *owner, s32 id);
```

No docblock yet.

### tableFindIndexByKeyA378

```c
s32 tableFindIndexByKeyA378(ResourceBank *handle, s32 key);
```

No docblock yet.

### resourceFindShared

```c
static inline s32 resourceFindShared(ResourceBank *src, s32 key);
```

The place of a shared vertex block in the resource layout by its key, or 0.

Parameters:

- `src`: the resource bank
- `key`: the key of the vertex block

Returns: its index, or 0

### modelLoadFromCart

```c
s32 modelLoadFromCart(ResourceBank *src, Scene *dst, s32 index);
```

Load the display list of a model part from the cartridge, point it at its shared vertices and scale its colors.

Parameters:

- `src`: the resource bank
- `dst`: the scene that takes the part
- `index`: the part in the bank

Returns: the slot of the part in the scene

### sceneCopyEntryChain

```c
s32 sceneCopyEntryChain(ResourceBank *src, Scene *dst, s32 index);
```

No docblock yet.

### copyGroup

```c
static inline s32 copyGroup(ResourceBank *src, Scene *dst, s32 index);
```

No docblock yet.

### sceneCopyGroupSet

```c
s32 sceneCopyGroupSet(ResourceBank *src, Scene *dst, s32 index);
```

No docblock yet.

---

## Related

- Uses: [sys_80076000](../../../include/game/sys_80076000.md), [bt_records](../../../include/shared/bt_records.md), [bt_span_1000_code_8007a470](../../../include/shared/bt_span_1000_code_8007a470.md)
- Used By: none
- Related Blobs: none
