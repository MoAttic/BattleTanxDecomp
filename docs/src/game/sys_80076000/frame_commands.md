<!-- cakeunbake:generated, do not edit by hand -->

[Prev](frame_blend_color.md) | [Up](../../../Home.md) | [Next](frame_env_color.md)

# frame_commands

Source: `src/game/sys_80076000/frame_commands.c`

## Data

None.

## Functions

### frameBuildFillCommands

```c
Gfx *frameBuildFillCommands(void *slot, Gfx *commands);
```

Write the first commands of a frame: segments, clear of the depth and color image, and fog.

Parameters:

- `slot`: the buffers of the frame
- `commands`: where the commands go

Returns: the next free command

---

## Related

- Uses: [include/game/frame_lists](../../../include/game/frame_lists.md), [sys_80076000](../../../include/game/sys_80076000.md)
- Used By: none
- Related Blobs: none
