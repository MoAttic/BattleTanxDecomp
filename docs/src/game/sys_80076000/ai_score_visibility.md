<!-- cakeunbake:generated, do not edit by hand -->

[Prev](ai_score_unit_kind.md) | [Up](../../../Home.md) | [Next](ai_status.md)

# ai_score_visibility

Source: `src/game/sys_80076000/ai_score_visibility.c`

## Data

None.

## Functions

### aiScoreInvertEval2001

```c
f32 aiScoreInvertEval2001(struct ResetState *context);
```

No docblock yet.

### aiRangeFractionAtTick

```c
void aiRangeFractionAtTick(DmaRegion *arg0);
```

No docblock yet.

### visibleScore

```c
static inline f32 visibleScore(AiUnitContext *context, const f32 *weight);
```

No docblock yet.

### aiScoreVisibleA

```c
f32 aiScoreVisibleA(AiUnitContext *context);
```

No docblock yet.

### aiScoreVisibleBInverse

```c
f32 aiScoreVisibleBInverse(AiUnitContext *context);
```

No docblock yet.

### aiScoreEnemyUnitsNearby

```c
f32 aiScoreEnemyUnitsNearby(void *arg0);
```

No docblock yet.

### aiScorePointNodeCount

```c
f32 aiScorePointNodeCount(void *arg0);
```

No docblock yet.

### aiScorePointNodeCountInverse

```c
f32 aiScorePointNodeCountInverse(void *arg0);
```

No docblock yet.

### aiScorePointKindA

```c
f32 aiScorePointKindA(void *arg0);
```

No docblock yet.

### aiScorePointKindAInverse

```c
f32 aiScorePointKindAInverse(void *arg0);
```

No docblock yet.

### aiScorePointKindB

```c
f32 aiScorePointKindB(void *arg0);
```

No docblock yet.

### aiScorePointKindBInverse

```c
f32 aiScorePointKindBInverse(void *arg0);
```

No docblock yet.

### aiScoreUnitKindNot2

```c
f32 aiScoreUnitKindNot2(AiUnitContext *context);
```

No docblock yet.

### aiScoreUnitFlag4

```c
f32 aiScoreUnitFlag4(AiUnitContext *context);
```

No docblock yet.

### aiRailProgress

```c
f32 aiRailProgress(AiUnitContext *context);
```

No docblock yet.

### aiScoreRailProgress

```c
f32 aiScoreRailProgress(AiUnitContext *context);
```

No docblock yet.

---

## Related

- Uses: [ai_commands](../../../include/game/ai_commands.md), [mapped_data](../../../include/game/mapped_data.md), [sys_80076000](../../../include/game/sys_80076000.md), [bt_ai_team](../../../include/shared/bt_ai_team.md), [bt_player](../../../include/shared/bt_player.md), [bt_span_1000_code_8007a470](../../../include/shared/bt_span_1000_code_8007a470.md), [code_80097038](../../../include/span_1000/code_80097038.md), [code_800e9538](../../../include/span_1000/code_800e9538.md)
- Used By: none
- Related Blobs: none
