<!-- cakeunbake:generated, do not edit by hand -->

[Prev](effect_profile_sprite.md) | [Up](../../../Home.md) | [Next](effect_wall.md)

# effect_slot_lists

Source: `src/game/sys_80076000/effect_slot_lists.c`

## Data

### struct EffectRadius

```c
struct EffectRadius
```

No docblock yet.

### struct EffectKind01

```c
struct EffectKind01
```

No docblock yet.

### struct RayEffect

```c
struct RayEffect
```

No docblock yet.

## Functions

### effectKindUsesDefault

```c
s32 effectKindUsesDefault(s32 arg0);
```

No docblock yet.

### effectSlotFree

```c
void *effectSlotFree(s32 group, s32 kind, s32 size);
```

No docblock yet.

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

### effectNotifyList

```c
static void effectNotifyList(s16 id);
```

No docblock yet.

### effectNotifyAllLists

```c
void effectNotifyAllLists(void);
```

No docblock yet.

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

### effectSortEntries

```c
void effectSortEntries(EffectSortEntry *entries, s32 count);
```

No docblock yet.

### value802C13F0Set

```c
void value802C13F0Set(s32 arg0);
```

No docblock yet.

### effectCollectList

```c
static void effectCollectList(s16 id);
```

No docblock yet.

### effectProfile40BuildEntries

```c
void effectProfile40BuildEntries(void *position, s32 radius);
```

No docblock yet.

### effectNotifyRadius

```c
static void effectNotifyRadius(EffectSortEntry *entry, EffectRadius *area);
```

No docblock yet.

### effectProfile40NotifyEntries

```c
void effectProfile40NotifyEntries(s32 radius);
```

No docblock yet.

### effectSpawnKind01

```c
void effectSpawnKind01(f32 x, f32 z, s16 angle);
```

No docblock yet.

### effectKind01Update

```c
void effectKind01Update(void *arg0, s32 *arg1);
```

No docblock yet.

### effectPlaceRotatedModel

```c
void effectPlaceRotatedModel(void *arg0);
```

No docblock yet.

### effectContactCancel

```c
void effectContactCancel(Unknown8008CE9C *effect, Unknown8010DAA0Part1 *contact, s32 unused, s32 *result);
```

No docblock yet.

### effectEventContactCancel

```c
void effectEventContactCancel(Unknown8008CE9C *effect, Unknown8010DAA0Part1 *contact, s32 event, s32 data, s32 *result);
```

No docblock yet.

### sceneTableEntryResolve

```c
s32 sceneTableEntryResolve(void);
```

No docblock yet.

### effectKind02Update

```c
void effectKind02Update(QueryObject *arg0, s32 *arg1);
```

No docblock yet.

### effectPlaceModelKindA

```c
void effectPlaceModelKindA(void *arg0);
```

No docblock yet.

### effectSpawnKind02

```c
s32 effectSpawnKind02(f32 *pos, f32 *pairA, f32 *pairB, s16 value28, u8 value2D, u8 value2C, u16 value2E, u16 value30, s32 value34, u8 value32);
```

No docblock yet.

### effectKind16Update

```c
void effectKind16Update(QueryObject *arg0, s32 *arg1);
```

No docblock yet.

### effectDrawKind16Model

```c
void effectDrawKind16Model(void *object);
```

No docblock yet.

### effectSpawnKind16

```c
EffectKind16 *effectSpawnKind16(Vec3f *pos, f32 speed, u16 angle, s8 arg3, u8 arg4, u16 arg5, u8 useLocalPoints, Vec3f *start, Vec3f *end, s32 arg9, s16 arg10);
```

No docblock yet.

### recordBuildRotationMatrix

```c
void recordBuildRotationMatrix(Unknown8008E1BC *record, s32 unused1, s32 unused2, void *target);
```

No docblock yet.

### recordBuildRotationMatrixIfEnabled

```c
void recordBuildRotationMatrixIfEnabled(Unknown8008E1BC *record, s32 unused, s32 enabled, s32 unused3, void *target);
```

No docblock yet.

### effectSpawnRay

```c
s32 effectSpawnRay(f32 *origin, f32 *velocity, f32 speed, s16 angle, u8 value38, u8 value37, u16 value34, u16 value35, s32 owner, u8 enabled);
```

No docblock yet.

### effectKind22Update

```c
void effectKind22Update(QueryObject *arg0, s32 *arg1);
```

No docblock yet.

### effectPlaceModelKindB

```c
void effectPlaceModelKindB(void *arg0);
```

No docblock yet.

---

## Related

- Uses: [abi](../../../include/PR/abi.md), [mapped_data](../../../include/game/mapped_data.md), [sys_80076000](../../../include/game/sys_80076000.md), [bt_records](../../../include/shared/bt_records.md), [bt_span_1000_code_8008b1f0](../../../include/shared/bt_span_1000_code_8008b1f0.md), [code_8008f4ec](../../../include/span_1000/code_8008f4ec.md), [code_800e9538](../../../include/span_1000/code_800e9538.md)
- Used By: none
- Related Blobs: none
