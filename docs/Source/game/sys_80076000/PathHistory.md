<!-- cakeunbake:generated, do not edit by hand -->

[Prev](ObjectLink) | [Up](Home) | [Next](PathTree)

# PathHistory

Source: `src/game/sys_80076000/path_history.c`

## Data

None.

## Functions

### historyQueueDropOldest

```c
s32 historyQueueDropOldest(U16HistoryQueue *queue, s32 amount);
```

No docblock yet.

### u16QueueRemoveLast

```c
void u16QueueRemoveLast(U16HistoryQueue *queue);
```

No docblock yet.

### historyTruncate

```c
void historyTruncate(void *data, u16 length);
```

No docblock yet.

### historyQueuePush

```c
s32 historyQueuePush(U16HistoryQueue *queue, u16 value);
```

No docblock yet.

### historyQueuePop

```c
u16 historyQueuePop(U16HistoryQueue *queue);
```

No docblock yet.

### meshPointInCell

```c
s32 meshPointInCell(struct PolygonPoint *point, u16 id);
```

No docblock yet.

### meshPathHistoryRebuild

```c
s16 meshPathHistoryRebuild(U16HistoryQueue *queue, struct PolygonPoint *point);
```

No docblock yet.

### meshPathStepCell

```c
s32 meshPathStepCell(void *arg0, struct PolygonPoint *arg1, struct PolygonPoint *arg2, s32 arg3, s32 arg4);
```

No docblock yet.

### bufferClearBB8

```c
void bufferClearBB8(void);
```

No docblock yet.

### counterSlotUpdate

```c
void counterSlotUpdate(u8 *workspace, u16 index, s32 arg2, u16 increment);
```

No docblock yet.

### aiClearVisibleSlots

```c
void aiClearVisibleSlots(u8 *slots, CombatUnit *skip, AiGroup *group);
```

No docblock yet.

### meshPathScoreUnitsNearCell

```c
void meshPathScoreUnitsNearCell(s32 arg0, s32 arg1, void *arg2);
```

No docblock yet.

### meshPathSearchExpand

```c
void meshPathSearchExpand(void *arg0, s32 unused1, void *arg2, s32 unused3, void *arg4, s32 arg5);
```

No docblock yet.

---

## Related

- Uses: [BtAiTeam](BtAiTeam), [BtNavigationMesh](BtNavigationMesh), [BtSpan1000Code8007A470](BtSpan1000Code8007A470), [BtSpan1000Code800D1Ad0](BtSpan1000Code800D1Ad0), [BtSpan1000Code800Dad5C](BtSpan1000Code800Dad5C), [BtUnit](BtUnit), [Code800E9538](Code800E9538), [MappedData](MappedData), [Sys80076000](Sys80076000)
- Used By: none
- Related Blobs: none
