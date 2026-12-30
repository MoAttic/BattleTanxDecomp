<!-- cakeunbake:generated, do not edit by hand -->

[Prev](scheduler_loop.md) | [Up](../../../Home.md) | [Next](segment_intersect.md)

# screen_transition

Source: `src/game/sys_80076000/screen_transition.c`

## Data

None.

## Functions

### screenTransitionSetup

```c
void screenTransitionSetup(s32 previous, s32 next);
```

No docblock yet.

### screenSelectBuffer

```c
static inline void screenSelectBuffer(u32 index);
```

Make one of the five screen buffers the one that is drawn from.

Parameters:

- `index`: which buffer |

### screenTransitionRunFrame

```c
void screenTransitionRunFrame(s32 previous, s32 next);
```

Slide from one screen to the next in steps of 8 pixels, and draw both.

Parameters:

- `previous`: the screen that leaves
- `next`: the screen that comes |

### soundPlaySlot26

```c
void soundPlaySlot26(void);
```

No docblock yet.

### soundSlot26Volume4AAA

```c
void soundSlot26Volume4AAA(void);
```

No docblock yet.

### soundSlot26Volume6200

```c
void soundSlot26Volume6200(void);
```

No docblock yet.

### noopStub800ABFA0

```c
void noopStub800ABFA0(void);
```

No docblock yet.

---

## Related

- Uses: [sys_80076000](../../../include/game/sys_80076000.md), [bt_span_1000_code_800a9fc4](../../../include/shared/bt_span_1000_code_800a9fc4.md), [code_800aa098](../../../include/span_1000/code_800aa098.md)
- Used By: none
- Related Blobs: none
