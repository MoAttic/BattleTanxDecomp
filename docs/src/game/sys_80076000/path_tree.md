<!-- cakeunbake:generated, do not edit by hand -->

[Prev](path_history.md) | [Up](../../../Home.md) | [Next](pickup_effect.md)

# path_tree

Source: `src/game/sys_80076000/path_tree.c`

## Data

### struct PathWork

```c
struct PathWork
```

No docblock yet.

### struct PathEdge

```c
struct PathEdge
```

No docblock yet.

### struct Record800E0790A

```c
struct Record800E0790A
```

No docblock yet.

### struct Record800E0870A

```c
struct Record800E0870A
```

No docblock yet.

## Functions

### meshCellCostClass

```c
s32 meshCellCostClass(u16 id);
```

No docblock yet.

### pathStepCost

```c
f32 pathStepCost(PathWork *work, PathSearchNode *next, u16 id);
```

No docblock yet.

### pathNodeInit

```c
void pathNodeInit(PathWork *work, u16 id, u16 parent);
```

No docblock yet.

### pathTreeInsert

```c
void pathTreeInsert(void *tree, u16 item);
```

No docblock yet.

### pathNodeLeftmostLink

```c
u16 *pathNodeLeftmostLink(PathSearchNode *pool, PathSearchNode *record);
```

No docblock yet.

### pathNodeAllocate

```c
Unknown800DF58C *pathNodeAllocate(Unknown800DF58C *pool, u16 *freeHead);
```

No docblock yet.

### pathTreeRemove

```c
s32 pathTreeRemove(PathSearch *tree, u16 id);
```

No docblock yet.

### spliceRightSubtree

```c
static inline void spliceRightSubtree(Unknown800DF6F4Part1 *tree, u16 *parentSlot, u16 right, u16 left);
```

No docblock yet.

### pathTreePopMin

```c
u16 pathTreePopMin(Unknown800DF6F4Part1 *tree);
```

No docblock yet.

### meshPathBuildFromParents

```c
void meshPathBuildFromParents(PathWork *work);
```

No docblock yet.

### meshPathSearchRun

```c
u16 meshPathSearchRun(s32 arg0,s32 arg1,s32 arg2,s32 arg3);
```

No docblock yet.

### meshPathFindCrossingEdge

```c
s32 meshPathFindCrossingEdge(u16 id, f32 *point, s32 checkFirst, s32 checkSecond, u16 *first, u16 *second);
```

No docblock yet.

### meshPathBuildStraightRoute

```c
s32 meshPathBuildStraightRoute(U16HistoryQueue *queue, f32 *start, f32 *target);
```

No docblock yet.

### meshSelectCell

```c
void meshSelectCell(s16 arg0);
```

No docblock yet.

### meshFindNearestCell

```c
s32 meshFindNearestCell(f32 *point);
```

No docblock yet.

### meshCellFirstBlockedEdge

```c
s32 meshCellFirstBlockedEdge(s32 arg0);
```

No docblock yet.

### meshCountOpenTrianglesNearPoint

```c
s32 meshCountOpenTrianglesNearPoint(void *point);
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

- Uses: [ai_commands](../../../include/game/ai_commands.md), [mapped_data](../../../include/game/mapped_data.md), [sys_80076000](../../../include/game/sys_80076000.md), [bt_navigation_mesh](../../../include/shared/bt_navigation_mesh.md), [bt_path_search](../../../include/shared/bt_path_search.md), [bt_records](../../../include/shared/bt_records.md), [bt_span_1000_code_800d1ad0](../../../include/shared/bt_span_1000_code_800d1ad0.md), [code_800e0b00](../../../include/span_1000/code_800e0b00.md), [code_800e9538](../../../include/span_1000/code_800e9538.md)
- Used By: none
- Related Blobs: none
