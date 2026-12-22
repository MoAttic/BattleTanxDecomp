<!-- cakeunbake:generated, do not edit by hand -->

[Prev](GameFrameLists) | [Up](Home) | [Next](HorizontalLength)

# FrameState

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
- Used By: [ArithDecode](ArithDecode), [DemoCameraArith](DemoCameraArith)
- Related Blobs: none
