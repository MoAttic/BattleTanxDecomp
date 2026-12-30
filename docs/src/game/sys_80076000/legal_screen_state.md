<!-- cakeunbake:generated, do not edit by hand -->

[Prev](legal_screen_run.md) | [Up](../../../Home.md) | [Next](level_asset_ranges.md)

# legal_screen_state

Source: `src/game/sys_80076000/legal_screen_state.c`

## Data

None.

## Functions

### soundStartWithVolumeB9C34

```c
s32 soundStartWithVolumeB9C34(s32 arg0, s16 arg1);
```

No docblock yet.

### menuValuesReset800B9C80

```c
void menuValuesReset800B9C80(void);
```

No docblock yet.

### legalScreenUpdateState

```c
void legalScreenUpdateState(void);
```

Load the pictures of the legal screen and set the times of the part that begins. |

### legalScreenDrawState1

```c
void legalScreenDrawState1(void);
```

No docblock yet.

### legalScreenDrawState2

```c
void legalScreenDrawState2(void);
```

No docblock yet.

### legalScreenDrawState3

```c
void legalScreenDrawState3(void);
```

No docblock yet.

### legalScreenDrawState5

```c
void legalScreenDrawState5(void);
```

Draw a legal page of three pictures that fade in one after another, with the text of the current one.

### legalScreenDrawState7

```c
void legalScreenDrawState7(void);
```

Draw the frame of the legal screen in state 7.

### legalScreenDrawState9

```c
void legalScreenDrawState9(void);
```

Draw the last legal page: one picture and its text.

---

## Related

- Uses: [sys_80076000](../../../include/game/sys_80076000.md)
- Used By: none
- Related Blobs: none
