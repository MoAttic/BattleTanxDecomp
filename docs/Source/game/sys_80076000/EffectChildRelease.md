<!-- cakeunbake:generated, do not edit by hand -->

[Prev](EffectBarrage) | [Up](Home) | [Next](EffectContact)

# EffectChildRelease

Source: `src/game/sys_80076000/effect_child_release.c`

## Data

### struct EffectChildNode

```c
struct EffectChildNode
```

No docblock yet.

## Functions

### values80125D40Clear

```c
void values80125D40Clear(void);
```

No docblock yet.

### effectKind04Spawn

```c
void effectKind04Spawn(void *arg0, f32 arg1, f32 arg2, s32 arg3, s32 arg4);
```

Spawn the trail child of an effect and chain it into the child list.

Behavior:

- Allocate a 0x2C byte child record, store the origin, the negated deltas and the lifetime in it, spawn the kind 2B effect that follows it, append the record to the child list and release the oldest record when more than ten are live.

### effectReleaseChild

```c
int effectReleaseChild(EffectKind04 *arg0, s32 *arg1);
```

No docblock yet.

### noopStub80093F34

```c
void noopStub80093F34(void);
```

No docblock yet.

### effectKind04ReleaseByOwner

```c
void effectKind04ReleaseByOwner(void *arg0);
```

No docblock yet.

---

## Related

- Uses: [BtSpan1000Code8008B1F0](BtSpan1000Code8008B1F0), [BtSpan1000Code80091A60](BtSpan1000Code80091A60), [Code8008F4Ec](Code8008F4Ec), [Code800A6864](Code800A6864), [Code800E9538](Code800E9538), [MappedData](MappedData), [Sys80076000](Sys80076000)
- Used By: none
- Related Blobs: none
