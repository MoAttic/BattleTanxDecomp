<!-- cakeunbake:generated, do not edit by hand -->

[Prev](ai_player_dispatch.md) | [Up](../../../Home.md) | [Next](ai_rule_ops.md)

# ai_queue_run

Source: `src/game/sys_80076000/ai_queue_run.c`

## Data

### struct AiPlay

```c
struct AiPlay
```

No docblock yet.

### struct AiCandidate

```c
struct AiCandidate
```

No docblock yet.

### struct RuleTerm

```c
struct RuleTerm
```

No docblock yet.

### struct Rule

```c
struct Rule
```

No docblock yet.

## Functions

### aiScoreNearOrigin

```c
f32 aiScoreNearOrigin(AiScoreContext *context);
```

No docblock yet.

### aiScorePlayerOptions

```c
void aiScorePlayerOptions(struct ResetState *context);
```

No docblock yet.

### slotClear

```c
void slotClear(int *slot);
```

No docblock yet.

### callbackStackPush

```c
void callbackStackPush(Unknown800E26DCPart1 *stack, s32 play);
```

No docblock yet.

### counterDecrement

```c
void counterDecrement(s32 *arg0);
```

No docblock yet.

### aiQueueRunUntil

```c
void aiQueueRunUntil(AiUnitContext *arg0, u32 arg1);
```

No docblock yet.

### aiChooseAction

```c
s32 aiChooseAction(AiUnitContext *context);
```

No docblock yet.

### aiPushAction

```c
void aiPushAction(AiUnitContext *context);
```

No docblock yet.

### aiRunQueuedActions

```c
void aiRunQueuedActions(void *data);
```

No docblock yet.

### aiRunOpWithTargetMode2

```c
void aiRunOpWithTargetMode2(s32 arg0, void *arg1, u16 arg2, s32 arg3);
```

No docblock yet.

### aiRunOpForPlayer

```c
void aiRunOpForPlayer(u16 arg0);
```

No docblock yet.

### aiSelectRuleAction

```c
s32 aiSelectRuleAction(void *context, struct Rule *rules);
```

No docblock yet.

---

## Related

- Uses: [ai_commands](../../../include/game/ai_commands.md), [mapped_data](../../../include/game/mapped_data.md), [sys_80076000](../../../include/game/sys_80076000.md), [bt_ai_team](../../../include/shared/bt_ai_team.md), [bt_callback_queue](../../../include/shared/bt_callback_queue.md), [bt_unit](../../../include/shared/bt_unit.md), [code_800e9538](../../../include/span_1000/code_800e9538.md)
- Used By: none
- Related Blobs: none
