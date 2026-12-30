<!-- cakeunbake:generated, do not edit by hand -->

[Prev](frame_system_init.md) | [Up](../../../Home.md) | [Next](frame_timing.md)

# frame_texture_load

Source: `src/game/sys_80076000/frame_texture_load.c`

## Data

None.

## Functions

### textureLoadBlockFromTable

```c
void textureLoadBlockFromTable(u32 table, u16 index);
```

No docblock yet.

### loadTile4b

```c
static inline void loadTile4b(RenderFrame *frame, TextureInfo *info, void *texture, s32 tmem, s32 rtile);
```

No docblock yet.

### loadTile8b

```c
static inline void loadTile8b(RenderFrame *frame, TextureInfo *info, void *texture, s32 tmem, s32 rtile);
```

No docblock yet.

### textureLoadTileFromTable

```c
void textureLoadTileFromTable(u32 table, u16 index, s32 tile);
```

No docblock yet.

### frameSetViewportScale

```c
void frameSetViewportScale(f32 scaleX, f32 scaleY);
```

No docblock yet.

### frameAppendPipeSync

```c
void frameAppendPipeSync(void);
```

No docblock yet.

### frameAllocateSlot

```c
Gfx *frameAllocateSlot(void);
```

No docblock yet.

### frameTerminateDisplayList

```c
void frameTerminateDisplayList(void);
```

No docblock yet.

---

## Related

- Uses: [sys_80076000](../../../include/game/sys_80076000.md), [bt_records](../../../include/shared/bt_records.md), [bt_span_1000_code_800a9fc4](../../../include/shared/bt_span_1000_code_800a9fc4.md)
- Used By: none
- Related Blobs: none
