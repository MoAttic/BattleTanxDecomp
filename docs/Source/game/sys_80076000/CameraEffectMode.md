<!-- cakeunbake:generated, do not edit by hand -->

[Prev](BlockClear) | [Up](Home) | [Next](CameraView)

# CameraEffectMode

Source: `src/game/sys_80076000/camera_effect_mode.c`

## Data

### struct Record800A4F44A

```c
struct Record800A4F44A
```

No docblock yet.

### struct Record800A4F44B

```c
struct Record800A4F44B
```

No docblock yet.

### struct Record800A4F44C

```c
struct Record800A4F44C
```

No docblock yet.

### struct Record800A4D58A

```c
struct Record800A4D58A
```

No docblock yet.

### struct Record800A4D58B

```c
struct Record800A4D58B
```

No docblock yet.

### struct Record800A4D58C

```c
struct Record800A4D58C
```

No docblock yet.

### struct SpawnPoint

```c
struct SpawnPoint
```

No docblock yet.

### struct Record800A5EB0A

```c
struct Record800A5EB0A
```

No docblock yet.

### struct Record800A5EB0B

```c
struct Record800A5EB0B
```

No docblock yet.

## Functions

### entityResetValueF0SetAnchor

```c
void entityResetValueF0SetAnchor(Unknown800A4D34 *entity, s32 value);
```

No docblock yet.

### cameraApplyModeFromRecord

```c
void cameraApplyModeFromRecord(void *arg0);
```

No docblock yet.

### unitEyeOffset

```c
static inline Vec3f *unitEyeOffset(PlayerRecord *player, EffectContact *contact);
```

No docblock yet.

### cameraAttachEffect

```c
void cameraAttachEffect(void *data, EffectHeader *effect);
```

No docblock yet.

### cameraAttachEffectOnce

```c
void cameraAttachEffectOnce(void *arg0);
```

No docblock yet.

### applyCameraOffsets

```c
static inline void applyCameraOffsets(PlayerRecord *player, AttachedCamera *camera);
```

No docblock yet.

### cameraUpdateEffectMode

```c
void cameraUpdateEffectMode(void *data);
```

No docblock yet.

### playerShowTimedMessage

```c
void playerShowTimedMessage(void *owner, s32 key, f32 seconds);
```

No docblock yet.

### playerSetTwoLineMessage

```c
void playerSetTwoLineMessage(PlayerRecord *owner, char *text0, char *text1, f32 seconds);
```

No docblock yet.

### playerCameraCycleTarget

```c
s32 playerCameraCycleTarget(s16 *units);
```

No docblock yet.

### playerCameraFindTarget

```c
s32 playerCameraFindTarget(s16 *arg0);
```

No docblock yet.

### playerRecordAddScore

```c
void playerRecordAddScore(FuncA59E8State_Shared800A59E8 *arg0, s32 arg1);
```

No docblock yet.

### playerAddScoreById

```c
void playerAddScoreById(u16 id, s32 amount);
```

No docblock yet.

### showEntityMessage

```c
static inline void showEntityMessage(PlayerRecord *entity, char *text0, char *text1);
```

No docblock yet.

### playerAdjustTeamCounter

```c
void playerAdjustTeamCounter(u16 index, s32 delta);
```

No docblock yet.

### squadCountActiveUnits

```c
void squadCountActiveUnits(Unknown800A5CD0Part1 *squad);
```

No docblock yet.

### playerSumValues22And208

```c
s32 playerSumValues22And208(void);
```

No docblock yet.

### setNoticeLines

```c
static inline void setNoticeLines(PlayerRecord *entity, char *text0, char *text1, s32 ticks);
```

No docblock yet.

### playerAddKill

```c
void playerAddKill(PlayerRecord *entity, s32 threshold);
```

No docblock yet.

### playerBuildPerspectiveMatrices

```c
s32 playerBuildPerspectiveMatrices(s32 arg0);
```

No docblock yet.

---

## Related

- Uses: [BtAiTeam](BtAiTeam), [BtCamera](BtCamera), [BtPlayer](BtPlayer), [BtRecords](BtRecords), [BtSpan1000Code8007A470](BtSpan1000Code8007A470), [BtSpan1000Code800A5050](BtSpan1000Code800A5050), [Code80097038](Code80097038), [Code800A27D0](Code800A27D0), [Code800E9538](Code800E9538), [MappedData](MappedData), [Sys80076000](Sys80076000)
- Used By: none
- Related Blobs: none
