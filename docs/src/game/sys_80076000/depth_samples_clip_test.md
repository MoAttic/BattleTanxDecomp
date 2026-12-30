<!-- cakeunbake:generated, do not edit by hand -->

[Prev](demo_camera_arith.md) | [Up](../../../Home.md) | [Next](depth_samples_rect.md)

# depth_samples_clip_test

Source: `src/game/sys_80076000/depth_samples_clip_test.c`

## Data

None.

## Functions

### lookupAndResolveEntry

```c
inline s32 lookupAndResolveEntry(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 key);
```

Whether a wall between two points shows in a view: whether some part of it is nearer than what the depth samples hold.

Parameters:

- `arg0`: the ground x of its start
- `arg1`: the ground z of its start
- `arg2`: the ground x of its end
- `arg3`: the ground z of its end
- `arg4`: the row of samples
- `key`: the view

Returns: 1 when it shows

### depthSamplesClipRectTest

```c
s32 depthSamplesClipRectTest(s32 minX, s32 minZ, s32 maxX, s32 maxZ, s32 rows, s32 view);
```

Whether a box shows in a view: test the one or two sides that face the camera.

Parameters:

- `minX`: its smallest x
- `minZ`: its smallest z
- `maxX`: its largest x
- `maxZ`: its largest z
- `rows`: the row of samples
- `view`: the view

Returns: 1 when a side shows or the camera stands in the box

### depthSamplesClipRectTestFlipped

```c
s32 depthSamplesClipRectTestFlipped(s32 minX, s32 minZ, s32 maxX, s32 maxZ, s32 rows, s32 view, s32 sideRange, s32 cornerRange);
```

Whether a box shows in a view and is near enough.

Parameters:

- `minX`: its smallest x
- `minZ`: its smallest z
- `maxX`: its largest x
- `maxZ`: its largest z
- `rows`: the row of samples
- `view`: the view
- `sideRange`: how far a side may be from the camera
- `cornerRange`: how far a corner may be, squared

Returns: 1 when a side shows or the camera stands in the box

---

## Related

- Uses: [sys_80076000](../../../include/game/sys_80076000.md)
- Used By: none
- Related Blobs: none
