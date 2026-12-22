<!-- cakeunbake:generated, do not edit by hand -->

[Prev](AudioDmaReclaim) | [Up](Home) | [Next](AudioDriverInit)

# AudioDmaState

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

- Uses: [Sys80076000](Sys80076000)
- Used By: none
- Related Blobs: none
