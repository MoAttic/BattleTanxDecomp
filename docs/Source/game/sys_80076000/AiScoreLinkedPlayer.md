<!-- cakeunbake:generated, do not edit by hand -->

[Prev](AiScoreElapsed) | [Up](Home) | [Next](AiScoreMemberKind)

# AiScoreLinkedPlayer

Source: `src/game/sys_80076000/ai_score_linked_player.c`

## Data

### struct Record800E90E8A

```c
struct Record800E90E8A
```

No docblock yet.

### struct Record800E90E8B

```c
struct Record800E90E8B
```

No docblock yet.

### struct Record800E90E8C

```c
struct Record800E90E8C
```

No docblock yet.

### struct Record800E9148A

```c
struct Record800E9148A
```

No docblock yet.

### struct Record800E9148B

```c
struct Record800E9148B
```

No docblock yet.

### struct Record800E9148C

```c
struct Record800E9148C
```

No docblock yet.

### struct Record800E91ACA

```c
struct Record800E91ACA
```

No docblock yet.

### struct Record800E91ACB

```c
struct Record800E91ACB
```

No docblock yet.

## Functions

### entityProbeUnitPointSign

```c
s32 entityProbeUnitPointSign(void *entity, s16 unitId);
```

No docblock yet.

### aiScoreHasLinkedPlayer

```c
f32 aiScoreHasLinkedPlayer(struct ResetState *context);
```

No docblock yet.

### aiScoreNoLinkedPlayer

```c
f32 aiScoreNoLinkedPlayer(AiUnitContext *context);
```

No docblock yet.

### aiScoreLinkedAlly

```c
f32 aiScoreLinkedAlly(struct ResetState *context);
```

No docblock yet.

### aiScoreLinkedOpponent

```c
f32 aiScoreLinkedOpponent(struct ResetState *context);
```

No docblock yet.

### aiScoreLinkedHeading

```c
f32 aiScoreLinkedHeading(struct ResetState *context);
```

No docblock yet.

### aiScoreLinkedUnitAhead

```c
f32 aiScoreLinkedUnitAhead(struct ResetState *context);
```

No docblock yet.

### aiScoreInvertEval1000

```c
f32 aiScoreInvertEval1000(struct ResetState *context);
```

No docblock yet.

### aiScoreInvertEval1001

```c
f32 aiScoreInvertEval1001(struct ResetState *context);
```

No docblock yet.

### aiScoreProgress

```c
f32 aiScoreProgress(void *arg0);
```

No docblock yet.

### aiScoreProgressInverse

```c
f32 aiScoreProgressInverse(void *arg0);
```

No docblock yet.

### aiScoreSecondaryIsState1

```c
f32 aiScoreSecondaryIsState1(void *arg0);
```

No docblock yet.

### aiScoreSecondaryIsState1Inverse

```c
f32 aiScoreSecondaryIsState1Inverse(struct ResetState *context);
```

No docblock yet.

### aiScoreLinkCountA

```c
f32 aiScoreLinkCountA(CombatUnit *unit);
```

No docblock yet.

### aiScoreLinkCountB

```c
f32 aiScoreLinkCountB(AiUnitContext *context);
```

No docblock yet.

### aiScoreLinkCountInverted

```c
f32 aiScoreLinkCountInverted(AiUnitContext *context);
```

No docblock yet.

---

## Related

- Uses: [AiCommands](AiCommands), [BtPlayer](BtPlayer), [BtUnit](BtUnit), [Code800E9538](Code800E9538), [MappedData](MappedData), [Sys80076000](Sys80076000)
- Used By: none
- Related Blobs: none
