<!-- cakeunbake:generated, do not edit by hand -->

[Prev](view_cone.md) | [Up](../../../Home.md) | [Next](warning_screen_overlay.md)

# view_quad_culling

Source: `src/game/sys_80076000/view_quad_culling.c`

## Data

None.

## Functions

### sceneViewQuadIsCulled

```c
s32 sceneViewQuadIsCulled(f32 (*points)[2], s32 count, SceneView *view);
```

No docblock yet.

### classifyViewSector

```c
static inline s32 classifyViewSector(f32 x, f32 y, SceneView *c);
```

No docblock yet.

### playerProjectPointToScreen

```c
s32 playerProjectPointToScreen(f32 *point, f32 *screen, s32 index);
```

No docblock yet.

### pointIsOffLine

```c
s32 pointIsOffLine(Unknown80094704 *a, Unknown80094704 *b, Unknown80094704 *point);
```

No docblock yet.

### quadContainsPoint

```c
s32 quadContainsPoint(f32 *arg0, f32 *arg1);
```

No docblock yet.

### playerDepthTablesReset

```c
void playerDepthTablesReset(void);
```

No docblock yet.

---

## Related

- Uses: [sys_80076000](../../../include/game/sys_80076000.md), [bt_player](../../../include/shared/bt_player.md), [bt_records](../../../include/shared/bt_records.md), [bt_span_1000_code_8007a470](../../../include/shared/bt_span_1000_code_8007a470.md), [bt_span_1000_code_80091a60](../../../include/shared/bt_span_1000_code_80091a60.md)
- Used By: none
- Related Blobs: none
