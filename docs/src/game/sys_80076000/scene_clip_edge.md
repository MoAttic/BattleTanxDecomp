<!-- cakeunbake:generated, do not edit by hand -->

[Prev](save_screen.md) | [Up](../../../Home.md) | [Next](scene_model_queue.md)

# scene_clip_edge

Source: `src/game/sys_80076000/scene_clip_edge.c`

## Data

None.

## Functions

### sceneClipEdgeToView

```c
s32 sceneClipEdgeToView(s32 a, s32 b, s32 c, s32 d, s32 view, s32 *x0, s32 *d0, s32 *x1, s32 *d1);
```

Clip one edge to the frustum of a view.

Behavior:

- Project both edge ends into the view, classify them against the side planes and return nonzero with the clipped span and depths when any part of the edge is visible.

---

## Related

- Uses: [bt_span_1000_code_800824e4](../../../include/shared/bt_span_1000_code_800824e4.md)
- Used By: none
- Related Blobs: none
