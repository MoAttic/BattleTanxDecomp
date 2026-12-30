<!-- cakeunbake:generated, do not edit by hand -->

[Prev](path_tree.md) | [Up](../../../Home.md) | [Next](player_index_tables.md)

# pickup_effect

Source: `src/game/sys_80076000/pickup_effect.c`

## Data

None.

## Functions

### stringBuffer802D5BA0Clear

```c
void stringBuffer802D5BA0Clear(void);
```

No docblock yet.

### weightedRandomIndex

```c
inline int weightedRandomIndex(void);
```

Pick a pickup kind at random, weighted by how many of each kind the level holds.

Returns: TODO

### effectDrawTargetModel

```c
void effectDrawTargetModel(void *object);
```

No docblock yet.

### quadOffsetFromOrigin

```c
inline void quadOffsetFromOrigin(struct PolygonPoint *origin, struct PolygonPoint *out);
```

No docblock yet.

### pickupInsertRecord

```c
static inline void pickupInsertRecord(EffectKind03 *effect);
```

Put a pickup into the spatial index at its position.

Parameters:

- `effect`: the pickup

### pickupEffectSpawn

```c
s32 pickupEffectSpawn(struct PolygonPoint *position, s32 kind, s32 duration, s32 team);
```

Create a pickup and put it into the spatial index.

Parameters:

- `position`: the ground point
- `kind`: the pickup kind
- `duration`: how many ticks it stays, or 0 for good
- `team`: the team it belongs to, or -1

Returns: 0, or -1 when no effect is free

### effectKind03Update

```c
void effectKind03Update(EffectKind03 *effect, s32 *state);
```

Take a pickup away once it is taken or its time is over, or bring it back as a new kind.

Parameters:

- `effect`: the pickup
- `state`: where the new state of the effect goes |

### effectPickupHandlerA

```c
void effectPickupHandlerA(EffectKind03 *arg0, EffectKind00 *arg1, void *arg2, HandlerReply *arg3);
```

No docblock yet.

### effectPickupHandlerB

```c
void effectPickupHandlerB(EffectKind03 *arg0, EffectKind00 *arg1, s32 arg2, void *arg3, HandlerReply *arg4);
```

No docblock yet.

---

## Related

- Uses: [sys_80076000](../../../include/game/sys_80076000.md), [bt_span_1000_code_8008f248](../../../include/shared/bt_span_1000_code_8008f248.md), [bt_span_1000_code_80091a60](../../../include/shared/bt_span_1000_code_80091a60.md)
- Used By: none
- Related Blobs: none
