<!-- cakeunbake:generated, do not edit by hand -->

[Prev](table_lookup_clamped.md) | [Up](../../../Home.md) | [Next](team_ref_counts.md)

# team_menu_screen

Source: `src/game/sys_80076000/team_menu_screen.c`

## Data

None.

## Functions

### screenLoad03Assets

```c
void screenLoad03Assets(void);
```

No docblock yet.

### screenDraw03Menu

```c
void screenDraw03Menu(f32 arg0);
```

No docblock yet.

### drawFrame

```c
static inline void drawFrame(f32 *value);
```

No docblock yet.

### menuRunSelectionScreen

```c
s32 menuRunSelectionScreen(void);
```

No docblock yet.

### menuWrap

```c
static inline s32 menuWrap(s32 value, s32 count);
```

No docblock yet.

### menuSelectionHandleInput

```c
u8 menuSelectionHandleInput(void);
```

Read the pads on the tank choice screen: pick a tank for each player and computer player and mark it ready.

Returns: TODO

### loadMenuAssetOnce

```c
void loadMenuAssetOnce(s32 index);
```

No docblock yet.

---

## Related

- Uses: [saved_settings](../../../include/game/saved_settings.md), [sys_80076000](../../../include/game/sys_80076000.md)
- Used By: none
- Related Blobs: none
