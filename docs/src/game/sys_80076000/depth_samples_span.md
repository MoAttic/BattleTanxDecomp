<!-- cakeunbake:generated, do not edit by hand -->

[Prev](depth_samples_rect.md) | [Up](../../../Home.md) | [Next](digit_screen.md)

# depth_samples_span

Source: `src/game/sys_80076000/depth_samples_span.c`

## Data

None.

## Functions

### sceneDrawRectEdgesForView

```c
void sceneDrawRectEdgesForView(s32 x0, s32 z0, s32 x1, s32 z1, s32 arg4, s32 arg5, s32 key);
```

Write depth samples along the rectangle edges that face a view.

Behavior:

- Compare the view position with the rectangle, clip each facing edge to the view and write the clipped span as depth samples.

### depthSamplesClipRectWrite

```c
void depthSamplesClipRectWrite(s32 x0, s32 z0, s32 x1, s32 z1, s32 rows, s32 owner, s32 key, s32 range, s32 rangeSquared);
```

Write the depth samples of the rectangle sides that face a view, when the rectangle is near enough.

Parameters:

- `x0`: the lower x
- `z0`: the lower z
- `x1`: the upper x
- `z1`: the upper z
- `rows`: how many height rows
- `owner`: what stands there
- `key`: which view
- `range`: the longest distance straight ahead
- `rangeSquared`: the longest distance to a corner, squared |

### sceneCollectUniqueIds

```c
s32 sceneCollectUniqueIds(s32 *ids, s32 view);
```

No docblock yet.

### depthSamplesTestSpan

```c
s32 depthSamplesTestSpan(s32 x0, s32 y0, s32 x1, s32 y1, s32 group, s32 view);
```

Whether a wall shows in a view: whether some part of it is nearer than what a row of depth samples holds. A narrow wall is tested in the middle only.

Parameters:

- `x0`: its first column
- `y0`: the depth there
- `x1`: its last column
- `y1`: the depth there
- `group`: the row of samples, from 1
- `view`: the view

Returns: 1 when it shows

---

## Related

- Uses: [sys_80076000](../../../include/game/sys_80076000.md), [bt_span_1000_code_800824e4](../../../include/shared/bt_span_1000_code_800824e4.md)
- Used By: none
- Related Blobs: none
