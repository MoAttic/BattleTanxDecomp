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
void depthSamplesClipRectWrite(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6, s32 arg7, s32 arg8);
```

No docblock yet.

### sceneCollectUniqueIds

```c
s32 sceneCollectUniqueIds(s32 *ids, s32 view);
```

No docblock yet.

### depthSamplesTestSpan

```c
s32 depthSamplesTestSpan(s32 x0, s32 y0, s32 x1, s32 y1, s32 group, s32 view);
```

No docblock yet.

---

## Related

- Uses: [sys_80076000](../../../include/game/sys_80076000.md), [bt_span_1000_code_800824e4](../../../include/shared/bt_span_1000_code_800824e4.md)
- Used By: none
- Related Blobs: none
