<!-- cakeunbake:generated, do not edit by hand -->

[Prev](mesh_load_level.md) | [Up](../../../Home.md) | [Next](music_screen_select.md)

# model_vertex_blend

Source: `src/game/sys_80076000/model_vertex_blend.c`

## Data

None.

## Functions

### fadeParabolaWeight

```c
inline s32 fadeParabolaWeight(s32 elapsed, s32 duration);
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
inline void recordCopyUnk8UnkA(FrameVertex *src, FrameVertex *dst);
```

No docblock yet.

### pairArrayCopy

```c
inline void pairArrayCopy(int n, FrameVertex *src, FrameVertex *dst);
```

No docblock yet.

### displayListCopyVertexTexCoords

```c
inline void displayListCopyVertexTexCoords(Gfx *from, Gfx *to);
```

No docblock yet.

### colorPointLerp

```c
inline void colorPointLerp(s32 t, FrameVertex *start, FrameVertex *end, FrameVertex *out);
```

No docblock yet.

### colorPointLerpArray

```c
inline void colorPointLerpArray(s32 t, s32 count, FrameVertex *start, FrameVertex *end, FrameVertex *out);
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
inline EffectKind13 *effectKind13Create(s32 model, s32 transform, s32 point);
```

No docblock yet.

### effectFinishReturn2

```c
int effectFinishReturn2(void *unused, int *out);
```

No docblock yet.

### sceneStartEffectFromRecord

```c
void sceneStartEffectFromRecord(EffectKind13 *arg0);
```

No docblock yet.

### effectSpawnKind09

```c
EffectKind09 *effectSpawnKind09(s32 index, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6, u16 heading, u8 flags);
```

No docblock yet.

### effectSpawnKind05Sprite

```c
EffectKind05 *effectSpawnKind05Sprite(s32 group, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6, u16 arg7, s32 flags, u8 arg9);
```

No docblock yet.

### modelGroup

```c
static inline SceneModelRange *modelGroup(Scene *scene, s32 model);
```

No docblock yet.

### effectKind09Update

```c
void effectKind09Update(EffectKind09 *effect, s32 *result);
```

No docblock yet.

### quadScaleAboutCenter

```c
void quadScaleAboutCenter(PlayerPoint *point);
```

No docblock yet.

### effectScaleExtents

```c
void effectScaleExtents(QueryBox *effect);
```

No docblock yet.

### objectQueryRunCallbacks

```c
void objectQueryRunCallbacks(QueryObject *object);
```

Run the callbacks of every result near a query object.

Behavior:

- Scale the query box, collect nearby results and dispatch their callbacks.

### sceneShakeUnits

```c
static inline void sceneShakeUnits(s32 x, s32 z);
```

Shakes the unit each player drives, the more the nearer it is to a place. 1000 units away nothing is felt.

Parameters:

- `x`: the place
- `z`: the place on the other axis

### playerCountWall

```c
static inline void playerCountWall(u8 player);
```

Counts one more broken wall of a player's bunker.

Parameters:

- `player`: the player

### effectKind05Update

```c
void effectKind05Update(void *target, s32 *result);
```

Collapses a scene object: blends its model into the next one of the series, and ends with a prop or nothing.

Parameters:

- `target`: the effect of the object
- `result`: gets 1 to go on and 2 at the end

### playerWarnWallHit

```c
static inline void playerWarnWallHit(u8 player);
```

Tells a player that a wall of the bunker is hit.

Parameters:

- `player`: the player

### playerRewardWall

```c
static inline void playerRewardWall(u8 player, HitReport *hit);
```

Gives a player of another team 1000 points for a wall of a bunker.

Parameters:

- `player`: the player that owns the bunker
- `hit`: the report of the hit

### sequenceDamageHandleEvent

```c
void sequenceDamageHandleEvent(EffectKind05 *effect, EffectContact *sender, HitReport *hit, s32 *result);
```

Takes a hit on a collapsing object. When it holds no more, the next step of the collapse starts.

Parameters:

- `effect`: the effect of the object
- `sender`: the effect that hits
- `hit`: the report of the hit
- `result`: gets what the hitting effect does next

### effectReportNodePosition

```c
void effectReportNodePosition(void *arg0, s32 unused1, s32 unused2, void *arg3);
```

No docblock yet.

### sequenceEffectAdvanceStepFlagged

```c
void sequenceEffectAdvanceStepFlagged(EffectKind05 *effect);
```

No docblock yet.

### sequenceEffectAdvanceStep

```c
void sequenceEffectAdvanceStep(EffectKind05 *effect);
```

No docblock yet.

### effectSequenceReport

```c
void effectSequenceReport(void *arg0, EffectContact *sender, u32 event, void *arg3, void *arg4);
```

Answer a contact or position report for a sequence effect.

Behavior:

- Forward event 0 to the damage handler. For event 2, while steps remain, set the report flag and write the position of the followed scene object into the report. Other events and finished sequences fall through to the remaining cases.

### sequenceAtLastStep

```c
static inline s32 sequenceAtLastStep(EffectKind09 *effect);
```

Whether a collapsing object shows its last model. The first flag keeps one model back.

Parameters:

- `effect`: the effect

Returns: 1 at the last model

### sequenceContactHandleEvent

```c
void sequenceContactHandleEvent(EffectKind09 *effect, EffectContact *sender, void *unused, s32 *result);
```

No docblock yet.

### effectReportNodePositionUnlessFlag

```c
inline void effectReportNodePositionUnlessFlag(void *arg0, s32 unused1, s32 unused2, void *arg3);
```

No docblock yet.

### sequenceContactMarkNearA

```c
inline void sequenceContactMarkNearA(EffectKind09 *contact, s32 unused1, f32 *point);
```

Push a scripted object over, away from a point, unless it lies already.

Parameters:

- `contact`: the object
- `unused1`: not read
- `point`: the point it falls away from

### sequenceContactMarkNearB

```c
inline void sequenceContactMarkNearB(EffectKind09 *contact, s32 unused1, f32 *point);
```

Push a scripted object over, away from a point, unless it lies already.

Parameters:

- `contact`: the object
- `unused1`: not read
- `point`: the point it falls away from

### sequenceContactDispatch

```c
void sequenceContactDispatch(EffectKind09 *contact, EffectContact *sender, u32 event, void *data, void *result);
```

Hand an event sent to a scripted object to the part that answers it.

Parameters:

- `contact`: the object
- `sender`: the effect that sends the event
- `event`: the event number
- `data`: the report of the event
- `result`: where the answer goes

---

## Related

- Uses: [sys_80076000](../../../include/game/sys_80076000.md), [bt_navigation_mesh](../../../include/shared/bt_navigation_mesh.md), [bt_player](../../../include/shared/bt_player.md), [bt_records](../../../include/shared/bt_records.md), [bt_span_1000_code_800824e4](../../../include/shared/bt_span_1000_code_800824e4.md), [bt_span_1000_code_8008f248](../../../include/shared/bt_span_1000_code_8008f248.md), [bt_span_1000_code_80091a60](../../../include/shared/bt_span_1000_code_80091a60.md), [bt_unit](../../../include/shared/bt_unit.md)
- Used By: none
- Related Blobs: none
