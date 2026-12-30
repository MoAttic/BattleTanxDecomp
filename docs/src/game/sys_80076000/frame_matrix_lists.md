<!-- cakeunbake:generated, do not edit by hand -->

[Prev](frame_lists.md) | [Up](../../../Home.md) | [Next](frame_prim_color.md)

# frame_matrix_lists

Source: `src/game/sys_80076000/frame_matrix_lists.c`

## Data

None.

## Functions

### frameFinishAndSendTask

```c
void *frameFinishAndSendTask(s32 *arg0, void *arg1);
```

No docblock yet.

### frameLoadMatrixMain

```c
u32 frameLoadMatrixMain(s32 source, u8 flags, u16 perspNorm);
```

No docblock yet.

### frameLoadMatrixOverlay

```c
u32 frameLoadMatrixOverlay(u32 source, u8 flags, u16 perspNorm);
```

No docblock yet.

### matrixAppendCachedList0

```c
void matrixAppendCachedList0(ViewMatrix *source, u8 flags);
```

No docblock yet.

### matrixAppendCachedList1

```c
void matrixAppendCachedList1(ViewMatrix *matrix, u8 params);
```

No docblock yet.

### matrixAppendCachedList0Alt

```c
void matrixAppendCachedList0Alt(ViewMatrix *source, u8 flags);
```

No docblock yet.

### matrixAppendCachedList1Alt

```c
void matrixAppendCachedList1Alt(ViewMatrix *matrix, u8 params);
```

No docblock yet.

### frameLoadProjectionMain

```c
void frameLoadProjectionMain(void *view, u16 perspNorm);
```

No docblock yet.

### frameLoadProjectionOverlay

```c
void frameLoadProjectionOverlay(ViewMatrix *proj, u16 perspNorm);
```

No docblock yet.

### gfxAppendSlotMatrixList0

```c
s32 gfxAppendSlotMatrixList0(s32 params);
```

No docblock yet.

### gfxAppendSlotMatrixList1

```c
s32 gfxAppendSlotMatrixList1(s32 params);
```

No docblock yet.

### gfxAppendMatrixAddressList0

```c
void gfxAppendMatrixAddressList0(u32 address, s32 params);
```

No docblock yet.

### gfxAppendMatrixAddressList0Alt

```c
void gfxAppendMatrixAddressList0Alt(u32 address, s32 params);
```

No docblock yet.

### gfxAppendPerspNormMatrix

```c
void gfxAppendPerspNormMatrix(u32 matrix, u8 flags, u16 perspNorm);
```

No docblock yet.

### matrixPackAppendList0

```c
u32 matrixPackAppendList0(u32 source, u8 flags);
```

No docblock yet.

### matrixPackAppendList1

```c
u32 matrixPackAppendList1(s32 source, s32 flags);
```

No docblock yet.

### matrixPackAppendList0Alt

```c
u32 matrixPackAppendList0Alt(s32 source, s32 flags);
```

No docblock yet.

### matrixPackAppendList1Alt

```c
u32 matrixPackAppendList1Alt(u32 source, u8 flags);
```

No docblock yet.

### frameCallList0

```c
void frameCallList0(Gfx *displayList);
```

No docblock yet.

### frameCallList1

```c
void frameCallList1(void *displayList);
```

No docblock yet.

### frameCallList2

```c
void frameCallList2(void *displayList);
```

No docblock yet.

### frameCopyCommands

```c
void frameCopyCommands(u32 count, const Gfx *commands);
```

No docblock yet.

### frameAppendCommands

```c
void frameAppendCommands(s32 count, Gfx *commands);
```

No docblock yet.

### frameCurrentSlot

```c
FrameSlot *frameCurrentSlot(void);
```

No docblock yet.

### frameListsOffsetD8Get

```c
void *frameListsOffsetD8Get(void);
```

No docblock yet.

### frameFlipLists

```c
s32 frameFlipLists(void);
```

No docblock yet.

### frameGetState

```c
void *frameGetState(void);
```

No docblock yet.

### frameFindPixelBufferInline

```c
static __inline__ s16 frameFindPixelBufferInline(u16 *pixels);
```

No docblock yet.

### frameSetBuffer

```c
void frameSetBuffer(s32 slot, void *pixels);
```

No docblock yet.

### frameGetBuffer

```c
void *frameGetBuffer(s32 slot);
```

No docblock yet.

---

## Related

- Uses: [abi](../../../include/PR/abi.md), [billboard](../../../include/game/billboard.md), [include/game/frame_lists](../../../include/game/frame_lists.md), [sys_80076000](../../../include/game/sys_80076000.md), [bt_common_types_d507c48987bb](../../../include/shared/bt_common_types_d507c48987bb.md), [bt_records](../../../include/shared/bt_records.md), [bt_span_1000_code_80078e30](../../../include/shared/bt_span_1000_code_80078e30.md), [bt_span_1000_code_8007c700](../../../include/shared/bt_span_1000_code_8007c700.md)
- Used By: none
- Related Blobs: none
