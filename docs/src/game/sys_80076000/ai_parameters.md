<!-- cakeunbake:generated, do not edit by hand -->

[Prev](ai_parameter_address.md) | [Up](../../../Home.md) | [Next](ai_path_history.md)

# ai_parameters

Source: `src/game/sys_80076000/ai_parameters.c`

## Data

None.

## Functions

### aiSetUnitParameter

```c
void aiSetUnitParameter(struct AiUnitContext *context, u32 key, f32 value);
```

No docblock yet.

### aiUnitParameterAddress

```c
f32 *aiUnitParameterAddress(struct AiUnitContext *context, s32 parameter);
```

No docblock yet.

### aiStoreFloatGet

```c
f32 aiStoreFloatGet(CombatUnit *store, s32 key);
```

One number of a unit's AI parameters.

Parameters:

- `store`: the unit
- `key`: the parameter, its low byte counts

Returns: the number

### aiSetParameter

```c
void aiSetParameter(void *store, u32 key, f32 value);
```

No docblock yet.

---

## Related

- Uses: [sys_80076000](../../../include/game/sys_80076000.md), [bt_records](../../../include/shared/bt_records.md), [bt_unit](../../../include/shared/bt_unit.md)
- Used By: none
- Related Blobs: none
