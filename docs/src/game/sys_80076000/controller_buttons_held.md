<!-- cakeunbake:generated, do not edit by hand -->

[Prev](code_entry_screen.md) | [Up](../../../Home.md) | [Next](controller_preset.md)

# controller_buttons_held

Source: `src/game/sys_80076000/controller_buttons_held.c`

## Data

None.

## Functions

### controllerButtonsAllHeld

```c
int controllerButtonsAllHeld(s32 arg0);
```

No docblock yet.

### controllerReadRaw

```c
inline ButtonState *controllerReadRaw(s32 player);
```

No docblock yet.

### audioPlayerCallForwardA8EF8

```c
void audioPlayerCallForwardA8EF8(int a, int b);
```

No docblock yet.

### absInt

```c
static inline s32 absInt(s32 value);
```

The size of a number without its sign.

Parameters:

- `value`: the number

Returns: the size

### stickRest

```c
static inline void stickRest(s8 *stick);
```

Take a stick value that is too small for a real move back to 0.

Parameters:

- `stick`: the value

### menuRepeatUpdate

```c
s32 menuRepeatUpdate(s32 player, s32 ignoreCButtons);
```

No docblock yet.

### valueTableEntryDecode

```c
f32 valueTableEntryDecode(void *arg0, s32 arg1, s32 arg2);
```

Read one axis of a control preset: a stick axis past its dead zone, or the difference of two buttons.

Parameters:

- `arg0`: the resolved controller sample
- `arg1`: the button masks of the preset
- `arg2`: the entry of the preset

Returns: the value of the axis

---

## Related

- Uses: [sys_80076000](../../../include/game/sys_80076000.md), [view_input](../../../include/game/view_input.md), [bt_span_1000_code_80094704](../../../include/shared/bt_span_1000_code_80094704.md), [code_80094704](../../../include/span_1000/code_80094704.md)
- Used By: none
- Related Blobs: none
