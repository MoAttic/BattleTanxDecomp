<!-- cakeunbake:generated, do not edit by hand -->

[Prev](depth_samples_clip_test.md) | [Up](../../../Home.md) | [Next](depth_samples_span.md)

# depth_samples_rect

Source: `src/game/sys_80076000/depth_samples_rect.c`

## Data

None.

## Functions

### depthSampleWrite

```c
static inline void depthSampleWrite(DepthSample *sample, s32 depth, s32 owner);
```

Keep a depth in a sample when it is nearer than what stands there.

Parameters:

- `sample`: the sample
- `depth`: the depth
- `owner`: who is seen there

### depthSamplesWriteRect

```c
void depthSamplesWriteRect(s32 left, s32 z0, s32 right, s32 z1, s32 rows, s32 owner, s32 view);
```

Draw a wall into the depth samples of a view, column by column.

Parameters:

- `left`: the first column
- `z0`: the depth there
- `right`: the last column
- `z1`: the depth there
- `rows`: how many rows it covers
- `owner`: who is seen there
- `view`: the view

---

## Related

- Uses: [depth_samples](../../../include/game/depth_samples.md)
- Used By: none
- Related Blobs: none
