<!-- cakeunbake:generated, do not edit by hand -->

[Prev](warning_screen_overlay.md) | [Up](../../../Home.md) | Next

# warning_screen_state

Source: `src/game/sys_80076000/warning_screen_state.c`

## Data

None.

## Functions

### menuValuesReset800BD1F0

```c
void menuValuesReset800BD1F0(void);
```

No docblock yet.

### warningScreenUpdateState

```c
void warningScreenUpdateState(void);
```

Load the pictures of the warning screen and set the times of the part that begins. |

### warningScreenDrawState2

```c
void warningScreenDrawState2(void);
```

Draw a warning page of three pictures that fade in one after another, with the text of the current one.

### warningScreenDrawState3

```c
void warningScreenDrawState3(void);
```

Draw a warning page of three pictures that fade in one after another, with the text of the current one, under two fades.

### warningScreenDrawState4

```c
void warningScreenDrawState4(void);
```

Draw the last warning page: the picture and the text of the current part.

---

## Related

- Uses: [sys_80076000](../../../include/game/sys_80076000.md)
- Used By: none
- Related Blobs: none
