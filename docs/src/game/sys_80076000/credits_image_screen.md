<!-- cakeunbake:generated, do not edit by hand -->

[Prev](controller_system.md) | [Up](../../../Home.md) | [Next](credits_screen_draw.md)

# credits_image_screen

Source: `src/game/sys_80076000/credits_image_screen.c`

## Data

None.

## Functions

### soundStartWithVolumeC3EA4

```c
s32 soundStartWithVolumeC3EA4(s32 arg0, s16 arg1);
```

No docblock yet.

### value80327E50Clear

```c
void value80327E50Clear(void);
```

No docblock yet.

### creditsScreenLoadImage

```c
inline void creditsScreenLoadImage(void);
```

No docblock yet.

### creditsImageDrawPaletted

```c
void creditsImageDrawPaletted(void);
```

Draw the small credits picture in the lower right corner.

### creditsImageScreenDraw

```c
void creditsImageScreenDraw(f32 elapsed);
```

Draw one frame of the credits screen: roll the names up, then show the picture.

Parameters:

- `elapsed`: not read |

### creditsImageScreenRun

```c
s32 creditsImageScreenRun(void);
```

Show the credits picture until a button is pressed.

Returns: TODO

### menuReadConfirmButtonsB

```c
s32 menuReadConfirmButtonsB(void);
```

No docblock yet.

### loadingScreenDrawFrame

```c
void loadingScreenDrawFrame(Gfx **list);
```

Draw four black borders and one line of text that fades in and out.

Parameters:

- `list`: the display list to add to |

---

## Related

- Uses: [sys_80076000](../../../include/game/sys_80076000.md), [bt_gfx](../../../include/shared/bt_gfx.md)
- Used By: none
- Related Blobs: none
