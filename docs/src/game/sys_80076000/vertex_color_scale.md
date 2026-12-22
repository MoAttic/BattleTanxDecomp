<!-- cakeunbake:generated, do not edit by hand -->

[Prev](vector_distance.md) | [Up](../../../Home.md) | [Next](video_fade.md)

# vertex_color_scale

Source: `src/game/sys_80076000/vertex_color_scale.c`

## Data

### struct Record80086DC0A

```c
struct Record80086DC0A
```

No docblock yet.

### struct Record80086DC0B

```c
struct Record80086DC0B
```

No docblock yet.

### struct ModelSource

```c
struct ModelSource
```

No docblock yet.

### struct ModelRange

```c
struct ModelRange
```

No docblock yet.

### struct ModelCache

```c
struct ModelCache
```

No docblock yet.

### struct ModelList

```c
struct ModelList
```

No docblock yet.

## Functions

### colorScaleClamped

```c
void colorScaleClamped(u8 *arg0, f32 arg1);
```

Scale three colour bytes by a factor and clamp each to 255.

Behavior:

- Multiply the bytes at offsets 0xC, 0xD and 0xE by the scale, cap each product at 255 and store the results back in place.

### vertexColorsScale

```c
void vertexColorsScale(s32 arg0, FrameVertex *arg1, f32 arg2);
```

No docblock yet.

### displayListScaleVertexColors

```c
void displayListScaleVertexColors(s32 *arg0, f32 arg1);
```

No docblock yet.

### sceneRegisterKeyA

```c
s32 sceneRegisterKeyA(Unknown80086F3CPart2 *owner, s32 key, s32 value, s32 addRef);
```

No docblock yet.

### sceneRegisterKeyB

```c
s32 sceneRegisterKeyB(Unknown80086F3CPart2 *owner, s32 key, s32 value, s32 addRef);
```

No docblock yet.

### modelAddRange

```c
static s32 modelAddRange(ModelRange *ranges, s32 *count, s32 limit, s32 key, s32 size, s32 hold);
```

No docblock yet.

### modelCacheAddModel

```c
s32 modelCacheAddModel(Unknown800874F4Part1 *bank, s32 index, s32 hold);
```

No docblock yet.

### sceneLoadGroupRefCounted

```c
s32 sceneLoadGroupRefCounted(Unknown800874F4Part1 *bank, s32 group, s32 hold);
```

No docblock yet.

### sceneLoadGroupSetRefCounted

```c
s32 sceneLoadGroupSetRefCounted(Unknown80087634Part1 *bank, s32 set, s32 hold);
```

No docblock yet.

### sceneLoadGroup

```c
s32 sceneLoadGroup(Unknown80087798Part3 *bank, s32 group);
```

No docblock yet.

### sceneLoadResourceLayout

```c
s32 sceneLoadResourceLayout(Unknown80087634Part1 *arg0, s32 arg1);
```

No docblock yet.

### sceneSwapPlayerTextures

```c
void sceneSwapPlayerTextures(Unknown80087D30Part6 *ctx, s32 player, u32 *slots);
```

No docblock yet.

### tableFindIndexById9370

```c
s32 tableFindIndexById9370(Unknown80088004Part2 *owner, s32 id);
```

No docblock yet.

### tableFindIndexByKeyA378

```c
s32 tableFindIndexByKeyA378(Unknown8008805CPart2 *handle, s32 key);
```

No docblock yet.

### modelLoadFromCart

```c
s16 modelLoadFromCart(Unknown80088280Part2 *src, Unknown80088280Part3 *dst, s32 index);
```

No docblock yet.

### sceneCopyEntryChain

```c
s32 sceneCopyEntryChain(Unknown80088280Part2 *src, Unknown80088280Part3 *dst, s32 index);
```

No docblock yet.

### copyGroup

```c
static inline s32 copyGroup(Unknown80088280Part2 *src, Unknown80088280Part3 *dst, s32 index);
```

No docblock yet.

### sceneCopyGroupSet

```c
s32 sceneCopyGroupSet(Unknown80088280Part2 *src, Unknown80088280Part3 *dst, s32 index);
```

No docblock yet.

---

## Related

- Uses: [mapped_data](../../../include/game/mapped_data.md), [sys_80076000](../../../include/game/sys_80076000.md), [bt_records](../../../include/shared/bt_records.md), [bt_span_1000_code_8007a470](../../../include/shared/bt_span_1000_code_8007a470.md)
- Used By: none
- Related Blobs: none
