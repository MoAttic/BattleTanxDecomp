<!-- cakeunbake:generated, do not edit by hand -->

[Prev](frame_lists.md) | [Up](../../Home.md) | [Next](horizontal_length.md)

# frame_state

Source: `include/game/frame_state.h`

## Data

None.

## Functions

### gameLoadStageAssets

```c
void gameLoadStageAssets(void);
```

Load the asset set of the current stage.

Behavior:

- Reset the stage state from the current settings, start the demo camera and read the stage asset blocks from the cartridge when they fit the load buffer.

---

## Related

- Uses: none
- Used By: [arith_decode](../../src/game/sys_80076000/arith_decode.md), [demo_camera_arith](../../src/game/sys_80076000/demo_camera_arith.md)
- Related Blobs: none
