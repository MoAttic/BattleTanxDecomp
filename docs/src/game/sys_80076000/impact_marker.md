<!-- cakeunbake:generated, do not edit by hand -->

[Prev](image_screen_one.md) | [Up](../../../Home.md) | [Next](index_screen.md)

# impact_marker

Source: `src/game/sys_80076000/impact_marker.c`

## Data

None.

## Functions

### impactMarkerFace

```c
static inline void impactMarkerFace(EffectKind12 *marker, f32 *point);
```

Turn the marker away from a point, unless it stands on it.

Parameters:

- `marker`: the marker
- `point`: the ground point

### impactMarkerHandleEvent

```c
void impactMarkerHandleEvent(EffectKind12 *marker, s32 *sender, u32 event, f32 *point, s32 *reply);
```

Answer an event for a breakable map object: a hit, a position query, a blast or a crash.

Parameters:

- `marker`: the object
- `sender`: the effect that sends the event
- `event`: the event number
- `point`: the hit or the ground point of the event
- `reply`: where the answer goes |

---

## Related

- Uses: [sys_80076000](../../../include/game/sys_80076000.md)
- Used By: none
- Related Blobs: none
