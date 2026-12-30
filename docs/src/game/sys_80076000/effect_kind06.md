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

### objectTurn

```c
static inline void objectTurn(SceneObject *object, Kind06Effect *effect);
```

Put a scene object where a falling effect lies, turned as the effect.

Parameters:

- `object`: the object
- `effect`: the effect

### effectKind06Update

```c
void effectKind06Update(EffectHeader *header, s32 *state);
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
void effectKind06EventHit(Kind06Effect *effect, EffectContact *hit, HitReport *impact, s32 *reply);
```

Damage a destructible prop effect.

Behavior:

- Take the strength of the striker from the health of the prop. A prop without health breaks: it leaves the update list, throws debris when its variant has a broken model and drops its spatial record.

### effectReportValuesEFCA8

```c
void effectReportValuesEFCA8(Kind06Effect *effect, s32 arg1, s32 arg2, PositionReport *report);
```

No docblock yet.

### effectHitFaceSource

```c
void effectHitFaceSource(Kind06Effect *effect, s32 arg1, PointZX *pos);
```

No docblock yet.

### effectHitFaceSourceAlt

```c
void effectHitFaceSourceAlt(Kind06Effect *effect, s32 arg1, PointZX *pos);
```

No docblock yet.

### effectKind06Event

```c
void effectKind06Event(Kind06Effect *marker, s32 sender, u32 event, f32 *point, s32 *reply);
```

Answer an event sent to a sign: a hit, a question for its place, a push that lets it fall over, or a contact.

Parameters:

- `marker`: the sign
- `sender`: the effect that sends the event
- `event`: the event number
- `point`: the place or the report of the event
- `reply`: where the answer goes

---

## Related

- Uses: [sys_80076000](../../../include/game/sys_80076000.md), [bt_records](../../../include/shared/bt_records.md), [bt_span_1000_code_800824e4](../../../include/shared/bt_span_1000_code_800824e4.md), [bt_span_1000_code_8008f248](../../../include/shared/bt_span_1000_code_8008f248.md)
- Used By: none
- Related Blobs: none
