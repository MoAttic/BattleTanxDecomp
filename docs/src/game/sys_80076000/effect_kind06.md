<!-- cakeunbake:generated, do not edit by hand -->

[Prev](effect_grenade.md) | [Up](../../../Home.md) | [Next](effect_kind10.md)

# effect_kind06

Source: `src/game/sys_80076000/effect_kind06.c`

## Data

### struct ModelEffect

```c
struct ModelEffect
```

No docblock yet.

### struct Kind06Effect

```c
struct Kind06Effect
```

The record of a destructible prop effect.

### struct Kind06Striker

```c
struct Kind06Striker
```

The object that struck the prop.

### struct Kind06Hit

```c
struct Kind06Hit
```

The hit event of a prop: a kind other than zero is refused.

### struct Kind06Impact

```c
struct Kind06Impact
```

Where the hit landed and the direction it came from.

### struct SceneMarker

```c
struct SceneMarker
```

No docblock yet.

## Functions

### effectModelPlaceObject

```c
void effectModelPlaceObject(void *arg0);
```

No docblock yet.

### effectModelDrawTilted

```c
void effectModelDrawTilted(ModelEffect *effect);
```

No docblock yet.

### effectKind06Update

```c
void effectKind06Update(QueryObject *arg0, s32 *arg1);
```

No docblock yet.

### effectSpawnKind06

```c
s32 effectSpawnKind06(f32 x, f32 z, s32 object, s16 angle, u16 range, s32 flags);
```

Place a destructible prop effect on a scene object.

Behavior:

- Take the models after the object model of the variant, register a spatial record around the position and return 0, or -1 when no effect slot is free.

### effectKind06EventHit

```c
void effectKind06EventHit(Kind06Effect *effect, Kind06Hit *hit, Kind06Impact *impact, s32 *reply);
```

Damage a destructible prop effect.

Behavior:

- Take the strength of the striker from the health of the prop. A prop without health breaks: it leaves the update list, throws debris when its variant has a broken model and drops its spatial record.

### effectReportValuesEFCA8

```c
void effectReportValuesEFCA8(Unknown800EFCA8 *effect, s32 arg1, s32 arg2, Unknown800EFCA8Part1 *report);
```

No docblock yet.

### effectHitFaceSource

```c
void effectHitFaceSource(Unknown800EFCD0 *effect, s32 arg1, Unknown800EFCD0Part3 *pos);
```

No docblock yet.

### effectHitFaceSourceAlt

```c
void effectHitFaceSourceAlt(Unknown800EFCD0 *effect, s32 arg1, Unknown800EFCD0Part3 *pos);
```

No docblock yet.

### effectKind06Event

```c
void effectKind06Event(SceneMarker *marker, s32 sender, u32 event, f32 *point, s32 *reply);
```

No docblock yet.

---

## Related

- Uses: [mapped_data](../../../include/game/mapped_data.md), [sys_80076000](../../../include/game/sys_80076000.md), [bt_records](../../../include/shared/bt_records.md), [bt_span_1000_code_800824e4](../../../include/shared/bt_span_1000_code_800824e4.md), [code_8008f4ec](../../../include/span_1000/code_8008f4ec.md), [code_800e9538](../../../include/span_1000/code_800e9538.md)
- Used By: none
- Related Blobs: none
