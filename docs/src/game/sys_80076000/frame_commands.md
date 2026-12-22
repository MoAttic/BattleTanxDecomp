<!-- cakeunbake:generated, do not edit by hand -->

[Prev](frame_blend_color.md) | [Up](../../../Home.md) | [Next](frame_env_color.md)

# frame_commands

Source: `src/game/sys_80076000/frame_commands.c`

## Data

None.

## Functions

### frameBuildFillCommands

```c
void *frameBuildFillCommands(s32 frame, u32 *cmd);
```

Build the display commands that clear and fill the frame.

Behavior:

- Write the depth image, colour image and rectangle commands into the command list, with the image and frame addresses moved to the kernel segment, fill the frame with the 16 bit fade colour and return the cursor after the last command.

---

## Related

- Uses: [include/game/frame_lists](../../../include/game/frame_lists.md), [mapped_data](../../../include/game/mapped_data.md), [sys_80076000](../../../include/game/sys_80076000.md), [code_800e9538](../../../include/span_1000/code_800e9538.md)
- Used By: none
- Related Blobs: none
