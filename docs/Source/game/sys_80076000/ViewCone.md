<!-- cakeunbake:generated, do not edit by hand -->

[Prev](VideoFeatures) | [Up](Home) | [Next](ViewQuadCulling)

# ViewCone

Source: `src/game/sys_80076000/view_cone.c`

## Data

None.

## Functions

### viewConeSet

```c
void viewConeSet(ViewCone *cone, f32 arg1, f32 arg2, f32 arg3, f32 arg4, f32 arg5, s32 arg6);
```

No docblock yet.

### viewConeIsCulled

```c
s32 viewConeIsCulled(f32 z, f32 x, void *arg2);
```

No docblock yet.

### viewConeClassifySide

```c
s32 viewConeClassifySide(f32 x, f32 z, ViewCone *probe);
```

No docblock yet.

### sceneViewSphereIsCulled

```c
s32 sceneViewSphereIsCulled(f32 x, f32 y, f32 r, SceneView *c);
```

No docblock yet.

---

## Related

- Uses: [BtSpan1000Code80091A60](BtSpan1000Code80091A60), [Sys80076000](Sys80076000)
- Used By: none
- Related Blobs: none
