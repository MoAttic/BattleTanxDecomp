<!-- cakeunbake:generated, do not edit by hand -->

[Prev](image_screen_one.md) | [Up](../../../Home.md) | [Next](index_screen.md)

# impact_marker

Source: `src/game/sys_80076000/impact_marker.c`

## Data

### struct ImpactMarker

```c
struct ImpactMarker
```

No docblock yet.

### struct ImpactPoint

```c
struct ImpactPoint
```

No docblock yet.

## Functions

### impactMarkerHandleEvent

```c
void impactMarkerHandleEvent(ImpactMarker *marker, s32 *sender, u32 event, f32 *point, s32 *reply);
```

Handle an event sent to an impact marker.

Behavior:

- Answer the event kind for the sender kind. A type 34 hit is ignored when the marker has flag 4 and the point is not shielded. Other cases measure the distance and angle from the marker to the point.

---

## Related

- Uses: [mapped_data](../../../include/game/mapped_data.md), [sys_80076000](../../../include/game/sys_80076000.md), [code_8008f4ec](../../../include/span_1000/code_8008f4ec.md), [code_800e9538](../../../include/span_1000/code_800e9538.md)
- Used By: none
- Related Blobs: none
