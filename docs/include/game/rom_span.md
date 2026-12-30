<!-- cakeunbake:generated, do not edit by hand -->

[Prev](offset_effect.md) | [Up](../../Home.md) | [Next](saved_settings.md)

# rom_span

Source: `include/game/rom_span.h`

## Data

None.

## Functions

### loadRomSpan

```c
static inline s32 loadRomSpan(u8 *start, u8 *end, u8 *dst);
```

Read the part of the cartridge from start to end into dst, and return its size.

---

## Related

- Uses: none
- Used By: [code_entry_screen](../../src/game/sys_80076000/code_entry_screen.md), [controller_setup_screen](../../src/game/sys_80076000/controller_setup_screen.md), [digit_screen](../../src/game/sys_80076000/digit_screen.md), [index_screen](../../src/game/sys_80076000/index_screen.md), [settings_screen](../../src/game/sys_80076000/settings_screen.md)
- Related Blobs: none
