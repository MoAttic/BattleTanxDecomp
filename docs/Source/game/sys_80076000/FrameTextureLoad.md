<!-- cakeunbake:generated, do not edit by hand -->

[Prev](FrameSystemInit) | [Up](Home) | [Next](FrameTiming)

# FrameTextureLoad

Source: `src/game/sys_80076000/frame_texture_load.c`

## Data

### struct Record800AB1A0A

```c
struct Record800AB1A0A
```

No docblock yet.

### struct Record800AB1A0B

```c
struct Record800AB1A0B
```

No docblock yet.

### struct Record800AB1A0C

```c
struct Record800AB1A0C
```

No docblock yet.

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
Unknown800AB15C *frameAllocateSlot(void);
```

No docblock yet.

### frameTerminateDisplayList

```c
void frameTerminateDisplayList(void);
```

No docblock yet.

---

## Related

- Uses: [BtRecords](BtRecords), [BtSpan1000Code800A9Fc4](BtSpan1000Code800A9Fc4), [Sys80076000](Sys80076000)
- Used By: none
- Related Blobs: none
