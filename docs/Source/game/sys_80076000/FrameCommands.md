<!-- cakeunbake:generated, do not edit by hand -->

[Prev](FrameBlendColor) | [Up](Home) | [Next](FrameEnvColor)

# FrameCommands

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

- Uses: [Code800E9538](Code800E9538), [GameFrameLists](GameFrameLists), [MappedData](MappedData), [Sys80076000](Sys80076000)
- Used By: none
- Related Blobs: none
