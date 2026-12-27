<!-- cakeunbake:generated, do not edit by hand -->

[Prev](mesh_midpoint.md) | [Up](../../../Home.md) | [Next](music_screen_select.md)

# model_vertex_blend

Source: `src/game/sys_80076000/model_vertex_blend.c`

## Data

### struct Record80091814A

```c
struct Record80091814A
```

No docblock yet.

### struct Record80091814B

```c
struct Record80091814B
```

No docblock yet.

### struct SceneModelRef

```c
struct SceneModelRef
```

No docblock yet.

### struct SequenceDamage

```c
struct SequenceDamage
```

No docblock yet.

### struct SequenceHit

```c
struct SequenceHit
```

No docblock yet.

### struct SequenceContact

```c
struct SequenceContact
```

No docblock yet.

## Functions

### fadeParabolaWeight

```c
s32 fadeParabolaWeight(s32 elapsed, s32 duration);
```

Weigh a moment of a span on a parabola.

Behavior:

- Return 256 times one minus the square of the distance from the end over the square of the duration, so the weight is 0 at elapsed 0 and 256 when elapsed equals the duration.

Parameters:

- `elapsed`: time passed since the start of the span
- `duration`: length of the span, not zero

Returns: weight in 1/256 steps

### recordCopyUnk8UnkA

```c
void recordCopyUnk8UnkA(Unknown800917C4 *src, Unknown800917C4 *dst);
```

No docblock yet.

### pairArrayCopy

```c
void pairArrayCopy(int n, E *src, E *dst);
```

No docblock yet.

### displayListCopyVertexTexCoords

```c
void displayListCopyVertexTexCoords(s32 *arg0, s32 arg1);
```

No docblock yet.

### colorPointLerp

```c
void colorPointLerp(s32 t, Unknown8009189C *start, Unknown8009189C *end, Unknown8009189C *out);
```

No docblock yet.

### colorPointLerpArray

```c
void colorPointLerpArray(s32 t, s32 count, Unknown8009189C *start, Unknown8009189C *end, Unknown8009189C *out);
```

No docblock yet.

### sceneBlendComponent

```c
static s16 sceneBlendComponent(s32 from, s32 to, s32 weight);
```

No docblock yet.

### modelBlendVertices

```c
void modelBlendVertices(s32 weight, Gfx *start, Gfx *end, Gfx *output);
```

No docblock yet.

### effectKind13Create

```c
Unknown80091CA4 *effectKind13Create(s32 value0C, s32 value10, s32 value14);
```

No docblock yet.

### effectFinishReturn2

```c
int effectFinishReturn2(void *unused, int *out);
```

No docblock yet.

### sceneStartEffectFromRecord

```c
void sceneStartEffectFromRecord(Data80135834Ptr *arg0);
```

No docblock yet.

### effectSpawnKind09

```c
Unknown80091D6C *effectSpawnKind09(s32 index, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6, u16 flags, u8 value0C);
```

No docblock yet.

### effectSpawnKind05Sprite

```c
Unknown80091E98Part3 *effectSpawnKind05Sprite(s32 group, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6, u16 arg7, s32 flags, u8 arg9);
```

No docblock yet.

### effectKind09Update

```c
void effectKind09Update(Unknown80091D6C *effect, s32 *result);
```

No docblock yet.

### quadScaleAboutCenter

```c
void quadScaleAboutCenter(PlayerPoint *point);
```

No docblock yet.

### effectScaleExtents

```c
void effectScaleExtents(Unknown8009249C *effect);
```

No docblock yet.

### objectQueryRunCallbacks

```c
void objectQueryRunCallbacks(QueryObject *object);
```

Run the callbacks of every result near a query object.

Behavior:

- Scale the query box, collect nearby results and dispatch their callbacks.

### effectKind05Update

```c
void effectKind05Update(QueryObject *arg0, s32 *arg1);
```

No docblock yet.

### sequenceDamageHandleEvent

```c
void sequenceDamageHandleEvent(void *target, EffectContact *sender, void *data, s32 *result);
```

No docblock yet.

### effectReportNodePosition

```c
void effectReportNodePosition(void *arg0, s32 unused1, s32 unused2, void *arg3);
```

No docblock yet.

### sequenceEffectAdvanceStepFlagged

```c
void sequenceEffectAdvanceStepFlagged(SequenceEffect *effect);
```

No docblock yet.

### sequenceEffectAdvanceStep

```c
void sequenceEffectAdvanceStep(SequenceEffect *effect);
```

No docblock yet.

### effectSequenceReport

```c
void effectSequenceReport(void *arg0, EffectContact *sender, u32 event, void *arg3, void *arg4);
```

Answer a contact or position report for a sequence effect.

Behavior:

- Forward event 0 to the damage handler. For event 2, while steps remain, set the report flag and write the position of the followed scene object into the report. Other events and finished sequences fall through to the remaining cases.

### sequenceContactHandleEvent

```c
void sequenceContactHandleEvent(SequenceContact *contact, EffectContact *sender, void *unused, s32 *result);
```

No docblock yet.

### effectReportNodePositionUnlessFlag

```c
void effectReportNodePositionUnlessFlag(void *arg0, s32 unused1, s32 unused2, void *arg3);
```

No docblock yet.

### sequenceContactMarkNearA

```c
void sequenceContactMarkNearA(void *arg0, s32 unused1, void *arg2);
```

No docblock yet.

### sequenceContactMarkNearB

```c
void sequenceContactMarkNearB(void *arg0, s32 unused1, void *arg2);
```

No docblock yet.

### sequenceContactDispatch

```c
void sequenceContactDispatch(SequenceContact *contact, EffectContact *sender, u32 event, void *data, void *result);
```

No docblock yet.

---

## Related

- Uses: [mapped_data](../../../include/game/mapped_data.md), [sys_80076000](../../../include/game/sys_80076000.md), [bt_player](../../../include/shared/bt_player.md), [bt_records](../../../include/shared/bt_records.md), [bt_span_1000_code_800824e4](../../../include/shared/bt_span_1000_code_800824e4.md), [bt_span_1000_code_8008f248](../../../include/shared/bt_span_1000_code_8008f248.md), [bt_span_1000_code_80091a60](../../../include/shared/bt_span_1000_code_80091a60.md), [bt_unit](../../../include/shared/bt_unit.md), [code_8008f4ec](../../../include/span_1000/code_8008f4ec.md), [code_800e0b00](../../../include/span_1000/code_800e0b00.md), [code_800e9538](../../../include/span_1000/code_800e9538.md)
- Used By: none
- Related Blobs: none
