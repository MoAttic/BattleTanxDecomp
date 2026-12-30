<!-- cakeunbake:generated, do not edit by hand -->

[Prev](display_list_end.md) | [Up](../../../Home.md) | [Next](effect_barrage.md)

# effect_allocate

Source: `src/game/sys_80076000/effect_allocate.c`

## Data

None.

## Functions

### effectAllocate

```c
inline void *effectAllocate(u8 group, s32 kind, s32 size);
```

Give out a free effect: it goes to the head of its list and gets a kind and the next serial number.

Parameters:

- `group`: 0 for the standing effects, 1 for the moving ones
- `kind`: the kind
- `size`: the size of its record, not read

Returns: the effect, or NULL when none is free

### effectKindUsesDefault

```c
inline s32 effectKindUsesDefault(s32 arg0);
```

Whether an effect of a kind may be replaced when no effect is free.

Parameters:

- `arg0`: the kind

Returns: 0 for the kinds that stay

### effectSlotFree

```c
void *effectSlotFree(u8 group, s32 kind, s32 size);
```

Give out an effect: a free one, or else the first one of the list that may be replaced.

Parameters:

- `group`: 0 for the standing effects, 1 for the moving ones
- `kind`: the kind of the new effect
- `size`: the size of its record, not read

Returns: the effect, or NULL when none may be replaced

---

## Related

- Uses: [sys_80076000](../../../include/game/sys_80076000.md), [bt_span_1000_code_8008b1f0](../../../include/shared/bt_span_1000_code_8008b1f0.md)
- Used By: none
- Related Blobs: none
