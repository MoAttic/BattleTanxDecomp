<!-- cakeunbake:generated, do not edit by hand -->

[Prev](object_link.md) | [Up](../../../Home.md) | [Next](path_tree.md)

# path_history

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

- Uses: [mapped_data](../../../include/game/mapped_data.md), [sys_80076000](../../../include/game/sys_80076000.md), [bt_ai_team](../../../include/shared/bt_ai_team.md), [bt_navigation_mesh](../../../include/shared/bt_navigation_mesh.md), [bt_span_1000_code_8007a470](../../../include/shared/bt_span_1000_code_8007a470.md), [bt_span_1000_code_800d1ad0](../../../include/shared/bt_span_1000_code_800d1ad0.md), [bt_span_1000_code_800dad5c](../../../include/shared/bt_span_1000_code_800dad5c.md), [bt_unit](../../../include/shared/bt_unit.md), [code_800e9538](../../../include/span_1000/code_800e9538.md)
- Used By: none
- Related Blobs: none
