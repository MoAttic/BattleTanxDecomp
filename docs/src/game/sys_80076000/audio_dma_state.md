<!-- cakeunbake:generated, do not edit by hand -->

[Prev](audio_dma_reclaim.md) | [Up](../../../Home.md) | [Next](audio_driver_init.md)

# audio_dma_state

Source: `src/game/sys_80076000/audio_dma_state.c`

## Data

None.

## Functions

### audioDriverStateInit

```c
void *audioDriverStateInit(u8 **state);
```

No docblock yet.

### audioDmaGetBuffer

```c
u32 audioDmaGetBuffer(u32 address, u32 length);
```

Find or load the DMA buffer that holds a cartridge address range.

Behavior:

- Walk the used DMA buffers in address order and return the physical address inside the first buffer that covers the range after stamping its last frame. When none covers it, take a free buffer, read the range into it and return its physical address.

---

## Related

- Uses: [sys_80076000](../../../include/game/sys_80076000.md)
- Used By: none
- Related Blobs: none
