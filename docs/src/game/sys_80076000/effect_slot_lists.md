<!-- cakeunbake:generated, do not edit by hand -->

[Prev](effect_shots.md) | [Up](../../../Home.md) | [Next](effect_spawn_point.md)

# effect_slot_lists

Source: `src/game/sys_80076000/effect_slot_lists.c`

## Data

None.

## Functions

### effectTakeFreeSlot

```c
void *effectTakeFreeSlot(void);
```

No docblock yet.

### effectFreeListPush

```c
void effectFreeListPush(EffectSlot *node);
```

No docblock yet.

### effectWalkLists

```c
void effectWalkLists(void);
```

No docblock yet.

### effectListsRecycle

```c
void effectListsRecycle(void);
```

No docblock yet.

### effectLinkMove

```c
static inline void effectLinkMove(s16 *link, s16 *list);
```

Move the effect a link holds to the front of another list.

Parameters:

- `link`: the link that holds the effect
- `list`: the head of the other list

### effectUpdateAllLists

```c
void effectUpdateAllLists(s32 mode);
```

No docblock yet.

### effectDrawAllLists

```c
void effectDrawAllLists(void);
```

No docblock yet.

### effectNotifyAllLists

```c
void effectNotifyAllLists(void);
```

Tell every effect in the four lists that the level ends.

### effectMoveToFreeList

```c
void effectMoveToFreeList(void *object);
```

No docblock yet.

### effectTablesInit

```c
void effectTablesInit(void);
```

No docblock yet.

### effectSwapEntries

```c
static inline void effectSwapEntries(EffectSortEntry *a, EffectSortEntry *b);
```

Swap two entries.

Parameters:

- `a`: the first entry
- `b`: the second entry

### effectSortEntries

```c
void effectSortEntries(EffectSortEntry *entries, s32 count);
```

Sort the draw entries by their key, the smallest first.

Parameters:

- `entries`: the entries
- `count`: how many

### value802C13F0Set

```c
void value802C13F0Set(s32 arg0);
```

No docblock yet.

### effectProfile40BuildEntries

```c
void effectProfile40BuildEntries(Vec3f *position, s32 radius);
```

No docblock yet.

### effectProfile40NotifyEntries

```c
void effectProfile40NotifyEntries(s32 radius);
```

Tell each effect that a growing blast has newly reached of it.

Parameters:

- `radius`: how far the blast has come |

### effectSpawnKind01

```c
inline void effectSpawnKind01(f32 x, f32 z, s16 angle);
```

No docblock yet.

### effectKind01Update

```c
void effectKind01Update(void *arg0, s32 *arg1);
```

Move a drifting effect one step. It wraps around at the edge of the ground, and by chance it splits into two that turn apart.

Parameters:

- `arg0`: the effect
- `arg1`: gets 1 when it ends and 2 when it split

### effectPlaceRotatedModel

```c
void effectPlaceRotatedModel(void *arg0);
```

No docblock yet.

### effectContactCancel

```c
void effectContactCancel(EffectKind01 *effect, EffectHeader *contact, s32 unused, s32 *result);
```

No docblock yet.

### effectEventContactCancel

```c
void effectEventContactCancel(EffectKind01 *effect, EffectHeader *contact, s32 event, s32 data, s32 *result);
```

No docblock yet.

---

## Related

- Uses: [abi](../../../include/PR/abi.md), [sys_80076000](../../../include/game/sys_80076000.md), [bt_records](../../../include/shared/bt_records.md), [bt_span_1000_code_8008b1f0](../../../include/shared/bt_span_1000_code_8008b1f0.md)
- Used By: none
- Related Blobs: none
