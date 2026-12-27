<!-- cakeunbake:generated, do not edit by hand -->

[Prev](font_init_table.md) | [Up](../../../Home.md) | [Next](frame_alpha_dither.md)

# format_zero_padded

Source: `src/game/sys_80076000/format_zero_padded.c`

## Data

None.

## Functions

### intPower

```c
inline s32 intPower(s32 base, s32 exponent);
```

Raise an integer to a non negative integer power.

Behavior:

- Multiply a result of one by the base once for each step of the exponent and return it. An exponent of zero or less returns one.

Parameters:

- `base`: number to multiply by
- `exponent`: count of multiplications

Returns: base raised to the exponent

### formatZeroPadded

```c
char *formatZeroPadded(s32 value, s32 digits, char *out);
```

No docblock yet.

---

## Related

- Uses: [sys_80076000](../../../include/game/sys_80076000.md)
- Used By: none
- Related Blobs: none
