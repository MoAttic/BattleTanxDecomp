<!-- cakeunbake:generated, do not edit by hand -->

[Prev](frame_texture_load.md) | [Up](../../../Home.md) | [Next](frame_triangles.md)

# frame_timing

Source: `src/game/sys_80076000/frame_timing.c`

## Data

### struct GameStateTail

```c
struct GameStateTail
```

No docblock yet.

### struct ScreenshotLayer

```c
struct ScreenshotLayer
```

No docblock yet.

### struct ScreenshotState

```c
struct ScreenshotState
```

No docblock yet.

### struct ScreenshotRequest

```c
struct ScreenshotRequest
```

No docblock yet.

### struct Record8007C2A0A

```c
struct Record8007C2A0A
```

No docblock yet.

## Functions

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
void gameRunStageRequest(s32 arg0, s32 arg1, s32 arg2, u16 arg3);
```

No docblock yet.

### gameStartStageFromMode

```c
s32 gameStartStageFromMode(s32 mode);
```

No docblock yet.

### gameRunScoreRampStage

```c
void gameRunScoreRampStage(ScreenshotState *state, ScreenshotRequest *request);
```

No docblock yet.

### debugHandleScreenshot

```c
void debugHandleScreenshot(ScreenshotState *state, ScreenshotRequest *request);
```

No docblock yet.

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

No docblock yet.

---

## Related

- Uses: [abi](../../../include/PR/abi.md), [mapped_data](../../../include/game/mapped_data.md), [sys_80076000](../../../include/game/sys_80076000.md), [bt_player](../../../include/shared/bt_player.md), [bt_span_1000_code_8007a470](../../../include/shared/bt_span_1000_code_8007a470.md)
- Used By: none
- Related Blobs: none
