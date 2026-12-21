<!-- cakeunbake:generated, do not edit by hand -->

[Prev](PathTree) | [Up](Home) | [Next](PlayerCamera)

# PickupEffect

Source: `src/game/sys_80076000/pickup_effect.c`

## Data

### struct PickupEffect

```c
struct PickupEffect
```

No docblock yet.

## Functions

### stringBuffer802D5BA0Clear

```c
void stringBuffer802D5BA0Clear(void);
```

No docblock yet.

### weightedRandomIndex

```c
int weightedRandomIndex(void);
```

No docblock yet.

### effectDrawTargetModel

```c
void effectDrawTargetModel(void *object);
```

No docblock yet.

### quadOffsetFromOrigin

```c
void quadOffsetFromOrigin(struct PolygonPoint *origin, struct PolygonPoint *out);
```

No docblock yet.

### pickupEffectSpawn

```c
s32 pickupEffectSpawn(struct PolygonPoint *position, s32 kind, s32 duration, s32 owner);
```

No docblock yet.

### effectKind03Update

```c
void effectKind03Update(void *arg0, s32 *arg1);
```

No docblock yet.

### effectPickupHandlerA

```c
void effectPickupHandlerA(HandlerEffect *arg0, HandlerSender *arg1, void *arg2, HandlerReply *arg3);
```

No docblock yet.

### effectPickupHandlerB

```c
void effectPickupHandlerB(HandlerEffect *arg0, HandlerSender *arg1, s32 arg2, void *arg3, HandlerReply *arg4);
```

No docblock yet.

---

## Related

- Uses: [BtSpan1000Code8008F248](BtSpan1000Code8008F248), [BtSpan1000Code80091A60](BtSpan1000Code80091A60), [Code80077930](Code80077930), [Code8008F4Ec](Code8008F4Ec), [Code800E9538](Code800E9538), [MappedData](MappedData), [Sys80076000](Sys80076000)
- Used By: none
- Related Blobs: none
