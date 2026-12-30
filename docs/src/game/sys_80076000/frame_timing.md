<!-- cakeunbake:generated, do not edit by hand -->

[Prev](frame_texture_load.md) | [Up](../../../Home.md) | [Next](frame_triangles.md)

# frame_timing

Source: `src/game/sys_80076000/frame_timing.c`

## Data

None.

## Functions

### gameTimersInit

```c
void gameTimersInit(void);
```

No docblock yet.

### frameTimingUpdate

```c
void frameTimingUpdate(void);
```

No docblock yet.

### gameGetTick

```c
s32 gameGetTick(void);
```

No docblock yet.

### gameSecondsToTicks

```c
s32 gameSecondsToTicks(f32 arg0);
```

No docblock yet.

### rangeFraction

```c
f32 rangeFraction(s32 *r, s32 value);
```

No docblock yet.

### value801257A0Get

```c
u64 value801257A0Get(void);
```

No docblock yet.

### gameRunStageRequest

```c
void gameRunStageRequest(s32 stage, s32 level, s32 score, s16 reserves);
```

Play the stages of the campaign one after the other, from the asked one until the player loses.

Parameters:

- `stage`: the first stage
- `level`: the level to start at instead, or -1
- `score`: the score the player brings
- `reserves`: the tanks the player brings

### gameStartStageFromMode

```c
s32 gameStartStageFromMode(u16 mode);
```

Start the game the menu asked for: the campaign, or one stage set up from the menu's choices.

Parameters:

- `mode`: 2 for the demo

Returns: 0

### gameRunScoreRampStage

```c
void gameRunScoreRampStage(StageRecord *state, StageResult *results);
```

Play a stage. A bonus stage starts again with faster and stronger tanks each time the player wins it.

Parameters:

- `state`: the stage
- `results`: what each player brings home

### debugHandleScreenshot

```c
void debugHandleScreenshot(StageRecord *state, StageResult *results);
```

Load a stage and run it frame by frame until it ends or starts again.

Parameters:

- `state`: the stage
- `results`: what each player brings home

### noopStub8007C298

```c
void noopStub8007C298(void);
```

No docblock yet.

### gameSetupHudSizeForMode

```c
void gameSetupHudSizeForMode(void *arg0);
```

No docblock yet.

### returnEleven

```c
int returnEleven(void);
```

No docblock yet.

### gameRunScreenStateMachine

```c
s32 gameRunScreenStateMachine(s32 mode);
```

Run the menu screens one after the other until a game starts or the player leaves.

Parameters:

- `mode`: not read

Returns: 1 for a new game, 2 for the demo, 0 for the end

---

## Related

- Uses: [abi](../../../include/PR/abi.md), [saved_settings](../../../include/game/saved_settings.md), [screenshot_data](../../../include/game/screenshot_data.md), [sys_80076000](../../../include/game/sys_80076000.md), [bt_player](../../../include/shared/bt_player.md), [bt_span_1000_code_8007a470](../../../include/shared/bt_span_1000_code_8007a470.md)
- Used By: none
- Related Blobs: none
