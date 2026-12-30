<!-- cakeunbake:generated, do not edit by hand -->

[Prev](effect_gate_events.md) | [Up](../../../Home.md) | [Next](effect_grenade.md)

# effect_gate_kind21

Source: `src/game/sys_80076000/effect_gate_kind21.c`

## Data

None.

## Functions

### effectSwapObjectModel

```c
inline void effectSwapObjectModel(EffectKind21 *effect);
```

No docblock yet.

### effectClearObjectFlags

```c
inline void effectClearObjectFlags(EffectKind21 *effect);
```

No docblock yet.

### effectDrawGateKind21

```c
void effectDrawGateKind21(EffectKind21 *effect);
```

No docblock yet.

### effectKind21Update

```c
void effectKind21Update(void *arg0, s32 *arg1);
```

Move a gate one step: a broken gate bursts into debris, any other one sinks and is taken out when its count ends.

Parameters:

- `arg0`: the gate
- `arg1`: gets 2 when it is broken and 1 when it has sunk

### effectSpawnKind21Gate

```c
s32 effectSpawnKind21Gate(f32 x, f32 y, s32 slot, u16 id, s32 minX, s32 maxX, s32 minY, s32 maxY);
```

No docblock yet.

---

## Related

- Uses: [sys_80076000](../../../include/game/sys_80076000.md), [bt_records](../../../include/shared/bt_records.md), [bt_span_1000_code_8008b1f0](../../../include/shared/bt_span_1000_code_8008b1f0.md)
- Used By: none
- Related Blobs: none
