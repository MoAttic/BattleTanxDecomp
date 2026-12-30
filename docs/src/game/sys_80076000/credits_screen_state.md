<!-- cakeunbake:generated, do not edit by hand -->

[Prev](credits_screen_draw.md) | [Up](../../../Home.md) | [Next](credits_scroll.md)

# credits_screen_state

Source: `src/game/sys_80076000/credits_screen_state.c`

## Data

None.

## Functions

### menuValuesReset800C0880

```c
void menuValuesReset800C0880(void);
```

No docblock yet.

### creditsScreenUpdateState

```c
void creditsScreenUpdateState(void);
```

Load the picture of the credits page that comes next and set the times at which it fades in, moves and leaves.

### creditsScreenDrawState1

```c
void creditsScreenDrawState1(void);
```

No docblock yet.

### creditsScreenDrawState2

```c
void creditsScreenDrawState2(void);
```

No docblock yet.

### creditsScreenDrawState3

```c
void creditsScreenDrawState3(void);
```

Draw a credits page of three pictures that fade in one after another, with the text of the current one.

### creditsScreenDrawState4

```c
void creditsScreenDrawState4(void);
```

Draw a credits page where a second picture fades in over the first, with its text.

### creditsScreenDrawState6

```c
void creditsScreenDrawState6(void);
```

Draw a credits page of three pictures that fade in one after another, with the text of the current one.

### creditsScreenDrawState7

```c
void creditsScreenDrawState7(void);
```

Draw the frame of the credits screen in state 7.

---

## Related

- Uses: [sys_80076000](../../../include/game/sys_80076000.md)
- Used By: none
- Related Blobs: none
