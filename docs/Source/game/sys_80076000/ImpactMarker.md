<!-- cakeunbake:generated, do not edit by hand -->

[Prev](ImageScreenOne) | [Up](Home) | [Next](IndexScreen)

# ImpactMarker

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

- Uses: [Code8008F4Ec](Code8008F4Ec), [Code800E9538](Code800E9538), [MappedData](MappedData), [Sys80076000](Sys80076000)
- Used By: none
- Related Blobs: none
