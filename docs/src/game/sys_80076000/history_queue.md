<!-- cakeunbake:generated, do not edit by hand -->

[Prev](game_timers_init.md) | [Up](../../../Home.md) | [Next](hud_level_results.md)

# history_queue

Source: `src/game/sys_80076000/history_queue.c`

## Data

None.

## Functions

### historyInit

```c
void historyInit(void);
```

No docblock yet.

### historyDistanceLimit

```c
float historyDistanceLimit(void);
```

No docblock yet.

### historyInitBuffer

```c
InlineBuffer *historyInitBuffer(InlineBuffer *buffer);
```

No docblock yet.

### historyAt

```c
u16 historyAt(U16HistoryQueue *ring, u16 index);
```

No docblock yet.

### historyPeekLast

```c
u16 historyPeekLast(U16HistoryQueue *queue);
```

No docblock yet.

### historyCheckBlocked

```c
void historyCheckBlocked(U16HistoryQueue *queue);
```

No docblock yet.

---

## Related

- Uses: [sys_80076000](../../../include/game/sys_80076000.md), [code_800dda08](../../../include/span_1000/code_800dda08.md)
- Used By: none
- Related Blobs: none
