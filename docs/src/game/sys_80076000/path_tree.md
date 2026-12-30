<!-- cakeunbake:generated, do not edit by hand -->

[Prev](options_screen.md) | [Up](../../../Home.md) | [Next](pickup_effect.md)

# path_tree

Source: `src/game/sys_80076000/path_tree.c`

## Data

### struct PathEdge

```c
struct PathEdge
```

No docblock yet.

## Functions

### historyInit

```c
void historyInit(void);
```

No docblock yet.

### historyDistanceLimit

```c
f32 historyDistanceLimit(void);
```

How far apart two units may stand to see each other: 2000, or 95 percent of the view distance once that is above 1800.

Returns: the distance

### historyInitBuffer

```c
inline InlineBuffer *historyInitBuffer(InlineBuffer *buffer);
```

Set up an empty path of 248 edges in one block of memory.

Parameters:

- `buffer`: the block

Returns: the path

### historyAt

```c
s32 historyAt(U16HistoryQueue *ring, u16 index);
```

No docblock yet.

### historyPeekLast

```c
inline u16 historyPeekLast(U16HistoryQueue *queue);
```

No docblock yet.

### historyCheckBlocked

```c
inline void historyCheckBlocked(U16HistoryQueue *queue);
```

No docblock yet.

### historyQueueDropOldest

```c
s32 historyQueueDropOldest(U16HistoryQueue *queue, u16 amount);
```

Take the oldest edges out of a path, all but the last one at most, and look again whether an edge of it is blocked.

Parameters:

- `queue`: the path
- `amount`: how many

Returns: 0 when the path has no more than one edge

### u16QueueRemoveLast

```c
void u16QueueRemoveLast(U16HistoryQueue *queue);
```

No docblock yet.

### historyTruncate

```c
inline void historyTruncate(U16HistoryQueue *queue, u16 length);
```

No docblock yet.

### historyQueuePush

```c
inline s32 historyQueuePush(U16HistoryQueue *queue, u16 value);
```

Add an edge to the end of a path.

Parameters:

- `queue`: the path
- `value`: the edge

Returns: 1, or 0 when the path is full

### historyQueuePop

```c
u16 historyQueuePop(U16HistoryQueue *queue);
```

No docblock yet.

### meshPointInCell

```c
inline s32 meshPointInCell(struct PolygonPoint *point, u16 id);
```

Whether a point lies in a cell of the mesh.

Parameters:

- `point`: the point
- `id`: the cell

Returns: 1 when it does

### meshPathHistoryRebuild

```c
u16 meshPathHistoryRebuild(U16HistoryQueue *queue, struct PolygonPoint *point);
```

Start the path of a unit again from the cell it was found in last, and walk it to a point.

Parameters:

- `queue`: the path
- `point`: the point

Returns: the cell the path ends in

### meshPathStepCell

```c
s32 meshPathStepCell(U16HistoryQueue *queue, struct PolygonPoint *from, struct PolygonPoint *to, u8 stopBlocked, s32 known);
```

Walk through the mesh in a straight line, and put each edge it crosses on a path.

Parameters:

- `queue`: the path
- `from`: where the walk starts
- `to`: where it goes
- `stopBlocked`: whether to stop in front of a blocked cell
- `known`: whether the path is known to end in the cell of the start

Returns: the cell of the goal, or 0 when the walk did not get there

### bufferClearBB8

```c
void bufferClearBB8(void);
```

No docblock yet.

### counterSlotUpdate

```c
inline void counterSlotUpdate(u8 *workspace, u16 index, s32 arg2, u16 increment);
```

Raise the weight of a cell, or clear it.

Parameters:

- `workspace`: the weight of each cell
- `index`: the cell
- `arg2`: not read
- `increment`: 0 to clear the weight |

### aiClearVisibleSlots

```c
inline void aiClearVisibleSlots(u8 *slots, CombatUnit *skip, AiGroup *group);
```

Clear the weight of the cells the other units of a group stand on.

Parameters:

- `slots`: the weight of each cell
- `skip`: the unit to leave out
- `group`: the group, or NULL |

### meshPathScoreUnitsNearCell

```c
inline void meshPathScoreUnitsNearCell(u8 *weights, CombatUnit *unit, AiGroup *group);
```

Raise the weight of the cells where other units of the group stand near a unit, so that paths go around them.

Parameters:

- `weights`: the weight of each cell
- `unit`: the unit
- `group`: its group |

### meshPathSearchExpand

```c
void meshPathSearchExpand(PathWork *work, s32 unused1, struct PolygonPoint *from, s32 unused3, CombatUnit *unit, u8 *weights);
```

Start a path search from the target back to the unit.

Parameters:

- `work`: the search
- `unused1`: not read
- `from`: the point to reach
- `unused3`: not read
- `unit`: the unit
- `weights`: the weight of each cell |

### meshCellCostClass

```c
s32 meshCellCostClass(u16 id);
```

No docblock yet.

### pathStepCost

```c
inline f32 pathStepCost(PathWork *work, PathSearchNode *next, u16 id);
```

The cost of a cell when it is reached through another one.

Parameters:

- `work`: the search
- `next`: the cell to reach
- `id`: the cell before it

Returns: the cost

### pathNodeInit

```c
inline void pathNodeInit(PathWork *work, u16 id, u16 parent);
```

Add a cell to the search.

Parameters:

- `work`: the search
- `id`: the cell
- `parent`: the cell before it, or 0 for the start |

### pathTreeInsert

```c
inline void pathTreeInsert(PathWork *tree, u16 item);
```

Put a cell into the tree of open cells, ordered by total cost.

Parameters:

- `tree`: the search
- `item`: the cell |

### pathNodeLeftmostLink

```c
u16 *pathNodeLeftmostLink(PathSearchNode *pool, PathSearchNode *record);
```

No docblock yet.

### pathNodeAllocate

```c
PathSearchNode *pathNodeAllocate(PathSearchNode *pool, u16 *freeHead);
```

No docblock yet.

### pathTreeRemove

```c
s32 pathTreeRemove(PathWork *tree, u16 id);
```

No docblock yet.

### spliceRightSubtree

```c
static inline void spliceRightSubtree(PathWork *tree, u16 *parentSlot, u16 right, u16 left);
```

No docblock yet.

### pathTreePopMin

```c
u16 pathTreePopMin(PathWork *tree);
```

No docblock yet.

### meshPathBuildFromParents

```c
void meshPathBuildFromParents(PathWork *work);
```

Turn the result of a search into the path of the unit, one crossed edge for each step.

Parameters:

- `work`: the search |

### pathSearchVisit

```c
static inline void pathSearchVisit(PathWork *work, u16 id, u16 next);
```

Look at the next cell from a cell of the search: add it, or lead to it by the shorter way.

Parameters:

- `work`: the search
- `id`: the cell the search stands on
- `next`: the cell next to it

### meshPathSearchRun

```c
u16 meshPathSearchRun(u8 *path, f32 *from, f32 *to, CombatUnit *unit);
```

Find the cheapest path for a unit and write it into its route.

Parameters:

- `path`: not read
- `from`: not read
- `to`: the point to reach
- `unit`: the unit

Returns: the cell of the target, or 0 when there is no path

### meshPathFindCrossingEdge

```c
s32 meshPathFindCrossingEdge(u16 id, f32 *point, s32 checkFirst, s32 checkSecond, u16 *first, u16 *second);
```

Pick the edges a straight line enters and leaves a cell by, or the next best open ones.

Parameters:

- `id`: the cell
- `point`: the point the line leads to
- `checkFirst`: nonzero when the first edge has to be open
- `checkSecond`: nonzero when the second edge has to be open
- `first`: where the first edge goes
- `second`: where the second edge goes

Returns: 1 when both edges were found, else 0

### meshPathBuildStraightRoute

```c
s32 meshPathBuildStraightRoute(U16HistoryQueue *queue, f32 *start, f32 *target);
```

Fill a path with the edges a straight line to the target crosses, for the next three cells.

Parameters:

- `queue`: the path
- `start`: the ground point to start at
- `target`: the ground point to reach

Returns: the cell the route ends in, or 0 when the line leaves the mesh

### meshSelectCell

```c
void meshSelectCell(u16 arg0);
```

No docblock yet.

### meshFindNearestCell

```c
u16 meshFindNearestCell(f32 *point);
```

Find the open cell whose center is nearest to a point.

Parameters:

- `point`: the ground point

Returns: the cell

### meshCellFirstBlockedEdge

```c
inline u16 meshCellFirstBlockedEdge(u16 cell);
```

No docblock yet.

### meshCountOpenTrianglesNearPoint

```c
u16 meshCountOpenTrianglesNearPoint(f32 *point);
```

No docblock yet.

### meshArenaAllocate

```c
u8 *meshArenaAllocate(u32 size);
```

No docblock yet.

### meshSetField20

```c
void meshSetField20(s32 arg0);
```

No docblock yet.

### meshCornerClear

```c
void meshCornerClear(u16 index);
```

No docblock yet.

### meshTrianglesForCell

```c
s32 meshTrianglesForCell(s32 index);
```

No docblock yet.

### meshCornersForIndex

```c
s32 meshCornersForIndex(s32 index);
```

No docblock yet.

### meshVertexById

```c
struct PolygonPoint *meshVertexById(u32 id);
```

No docblock yet.

### meshLoadQuadVertices

```c
void meshLoadQuadVertices(u16 *indices, struct PolygonPoint *out);
```

No docblock yet.

---

## Related

- Uses: [ai_commands](../../../include/game/ai_commands.md), [sys_80076000](../../../include/game/sys_80076000.md), [bt_ai_team](../../../include/shared/bt_ai_team.md), [bt_navigation_mesh](../../../include/shared/bt_navigation_mesh.md), [bt_path_search](../../../include/shared/bt_path_search.md), [bt_records](../../../include/shared/bt_records.md), [bt_span_1000_code_8007a470](../../../include/shared/bt_span_1000_code_8007a470.md), [bt_span_1000_code_80091a60](../../../include/shared/bt_span_1000_code_80091a60.md), [bt_span_1000_code_800d1ad0](../../../include/shared/bt_span_1000_code_800d1ad0.md), [bt_span_1000_code_800dad5c](../../../include/shared/bt_span_1000_code_800dad5c.md), [bt_unit](../../../include/shared/bt_unit.md), [code_800dda08](../../../include/span_1000/code_800dda08.md)
- Used By: none
- Related Blobs: none
