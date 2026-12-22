<!-- cakeunbake:generated, do not edit by hand -->

[Prev](scene_visibility.md) | [Up](../../../Home.md) | [Next](screen_transition.md)

# scheduler_loop

Source: `src/game/sys_80076000/scheduler_loop.c`

## Data

None.

## Functions

### scratchBufferGet

```c
unsigned char *scratchBufferGet(void);
```

No docblock yet.

### schedulerMessageLoop

```c
void schedulerMessageLoop(Scheduler *scheduler);
```

No docblock yet.

### recordResetState1E8

```c
void recordResetState1E8(Unknown8007902C *record);
```

No docblock yet.

### cartWaitReady

```c
void cartWaitReady(void);
```

No docblock yet.

### schedulerHandleRetrace

```c
void schedulerHandleRetrace(void *state);
```

No docblock yet.

### schedulerHandleTaskDone

```c
void schedulerHandleTaskDone(void *state);
```

No docblock yet.

### schedulerHandleFrameSwap

```c
void schedulerHandleFrameSwap(Scheduler *scheduler);
```

No docblock yet.

### schedulerRequestGraphics

```c
void schedulerRequestGraphics(void *state);
```

No docblock yet.

### flag801502E0Set

```c
void flag801502E0Set(void);
```

No docblock yet.

### schedulerStartGraphics

```c
void schedulerStartGraphics(void *state);
```

No docblock yet.

### schedulerSwapBuffer

```c
void schedulerSwapBuffer(void *state);
```

No docblock yet.

---

## Related

- Uses: [mapped_data](../../../include/game/mapped_data.md), [sys_80076000](../../../include/game/sys_80076000.md), [bt_records](../../../include/shared/bt_records.md), [bt_span_1000_code_80078e30](../../../include/shared/bt_span_1000_code_80078e30.md)
- Used By: none
- Related Blobs: none
