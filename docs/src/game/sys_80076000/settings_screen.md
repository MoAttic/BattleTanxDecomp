<!-- cakeunbake:generated, do not edit by hand -->

[Prev](segment_intersect_point.md) | [Up](../../../Home.md) | [Next](settings_selection.md)

# settings_screen

Source: `src/game/sys_80076000/settings_screen.c`

## Data

None.

## Functions

### screenLoadImage3

```c
void screenLoadImage3(void);
```

No docblock yet.

### sliderPlace

```c
static inline s32 sliderPlace(s32 value, s32 left);
```

No docblock yet.

### settingsScreenDraw

```c
s32 settingsScreenDraw(s32 unused);
```

No docblock yet.

### settingsScreenRun

```c
s32 settingsScreenRun(void);
```

Run the settings screen until it is left, then draw three more frames. The result is the next screen.

Returns: the number of the screen to show next

### menuHandleSettingsInput

```c
s32 menuHandleSettingsInput(void);
```

No docblock yet.

---

## Related

- Uses: [rom_span](../../../include/game/rom_span.md), [saved_settings](../../../include/game/saved_settings.md), [sys_80076000](../../../include/game/sys_80076000.md), [bt_span_1000_code_8007a470](../../../include/shared/bt_span_1000_code_8007a470.md)
- Used By: none
- Related Blobs: none
