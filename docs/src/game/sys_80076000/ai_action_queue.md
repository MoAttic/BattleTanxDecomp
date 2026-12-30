<!-- cakeunbake:generated, do not edit by hand -->

[Prev](../../../include/span_1000/code_800dda08.md) | [Up](../../../Home.md) | [Next](ai_context_init.md)

# ai_action_queue

Source: `src/game/sys_80076000/ai_action_queue.c`

## Data

None.

## Functions

### slotClear

```c
void slotClear(int *slot);
```

No docblock yet.

### callbackStackPush

```c
inline void callbackStackPush(CallbackStack *stack, s32 play);
```

Put a routine on a stack.

Parameters:

- `stack`: the stack
- `play`: the routine |

### counterDecrement

```c
inline void counterDecrement(s32 *arg0);
```

Take one off a counter.

Parameters:

- `arg0`: the counter |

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
inline void aiPushAction(AiUnitContext *context);
```

Choose what to do next, put it on the queue and enter it.

Parameters:

- `context`: the AI context |

### queueTop

```c
static inline u32 queueTop(CallbackStack *stack);
```

The routine on top of a stack.

Parameters:

- `stack`: the stack

Returns: the routine, 0 when the stack is empty

### aiQueueUnwind

```c
static inline void aiQueueUnwind(AiUnitContext *context, u32 left);
```

Leave the newest routines of a queue until some are left.

Parameters:

- `context`: the AI context
- `left`: how many stay

### aiPushStep

```c
static inline void aiPushStep(AiUnitContext *context, u32 kind);
```

Put a routine on a queue and enter it.

Parameters:

- `context`: the AI context
- `kind`: the routine

### aiRunQueuedActions

```c
void aiRunQueuedActions(void *data);
```

Run the routines on a unit's or player's queue, and step to what follows them.

Parameters:

- `data`: the AI context |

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

Pick the action of the rule that scores highest among those whose thresholds are met.

Parameters:

- `context`: the AI context
- `rules`: up to five rules

Returns: the action, or -1 when no rule fits

---

## Related

- Uses: [ai_commands](../../../include/game/ai_commands.md), [data_records](../../../include/game/data_records.md), [sys_80076000](../../../include/game/sys_80076000.md), [bt_ai_team](../../../include/shared/bt_ai_team.md), [bt_callback_queue](../../../include/shared/bt_callback_queue.md), [bt_unit](../../../include/shared/bt_unit.md)
- Used By: none
- Related Blobs: none
