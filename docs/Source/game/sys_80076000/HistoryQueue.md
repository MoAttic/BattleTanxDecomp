<!-- cakeunbake:generated, do not edit by hand -->

[Prev](GameTimersInit) | [Up](Home) | [Next](HudLevelResults)

# HistoryQueue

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

- Uses: [Code800Dda08](Code800Dda08), [Sys80076000](Sys80076000)
- Used By: none
- Related Blobs: none
