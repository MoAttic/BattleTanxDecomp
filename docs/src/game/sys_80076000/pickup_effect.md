<!-- cakeunbake:generated, do not edit by hand -->

[Prev](path_tree.md) | [Up](../../../Home.md) | [Next](player_camera.md)

# pickup_effect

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

- Uses: [mapped_data](../../../include/game/mapped_data.md), [sys_80076000](../../../include/game/sys_80076000.md), [bt_span_1000_code_8008f248](../../../include/shared/bt_span_1000_code_8008f248.md), [bt_span_1000_code_80091a60](../../../include/shared/bt_span_1000_code_80091a60.md), [code_80077930](../../../include/span_1000/code_80077930.md), [code_8008f4ec](../../../include/span_1000/code_8008f4ec.md), [code_800e9538](../../../include/span_1000/code_800e9538.md)
- Used By: none
- Related Blobs: none
