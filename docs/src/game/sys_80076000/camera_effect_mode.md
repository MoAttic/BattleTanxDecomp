<!-- cakeunbake:generated, do not edit by hand -->

[Prev](block_clear.md) | [Up](../../../Home.md) | [Next](camera_view.md)

# camera_effect_mode

Source: `src/game/sys_80076000/camera_effect_mode.c`

## Data

None.

## Functions

### playerOrderShuffle

```c
void playerOrderShuffle(void);
```

No docblock yet.

### playerInitCameraView

```c
void playerInitCameraView(PlayerRecord *player, PlayerSetup *setup);
```

Set up a player for a match: its units, its tuning, its first tanks in the map and its camera.

Parameters:

- `player`: the player
- `setup`: what the player starts with

### playerCameraAttachToUnit

```c
void playerCameraAttachToUnit(PlayerRecord *player);
```

No docblock yet.

### playerUpdateCameraControl

```c
s32 playerUpdateCameraControl(PlayerRecord *player);
```

Run a player for one frame: bring new tanks in, read the buttons for pause, tank choice and view, and see whether the player is still in the match.

Parameters:

- `player`: the player

Returns: nonzero while the player is in the match

### playerGetCamera

```c
AttachedCamera *playerGetCamera(PlayerRecord *player);
```

No docblock yet.

### angleFromTableSigned

```c
unsigned short angleFromTableSigned(PlayerRecord *a);
```

No docblock yet.

### playerGetValue0F4

```c
s32 playerGetValue0F4(PlayerRecord *player);
```

No docblock yet.

### callbackWordValueGet

```c
s32 callbackWordValueGet(PlayerRecord *player);
```

No docblock yet.

### valueSetter800A42BC

```c
void valueSetter800A42BC(struct PlayerRecord *self, int value);
```

Set the state of a player.

Parameters:

- `self`: the player
- `value`: the state: 0 lost, 1 playing, 2 won

### callbackWordFlagGet

```c
s32 callbackWordFlagGet(PlayerRecord *arg0);
```

No docblock yet.

### playerCameraSetUnitOffset

```c
void playerCameraSetUnitOffset(PlayerRecord *player, s32 unused, CombatUnit *unit);
```

No docblock yet.

### callbackControlSetFF

```c
void callbackControlSetFF(s32 arg0);
```

No docblock yet.

### makeUnitActive

```c
static inline CombatUnit *makeUnitActive(PlayerRecord *squad, CombatUnit *unit, s16 *slot);
```

No docblock yet.

### squadSetModesFromVisibility

```c
void *squadSetModesFromVisibility(PlayerRecord *squad, u8 mode);
```

Pick the unit a player drives next: first a free unit of the squad, then any unit that is not held back.

Parameters:

- `squad`: the player record
- `mode`: 2 for the unit marked to be taken, 0 to leave marked units while spares are left

Returns: the unit, or NULL

### squadFindActiveUnit

```c
CombatUnit *squadFindActiveUnit(PlayerRecord *squad);
```

No docblock yet.

### unitRouteSelectNextA

```c
s32 unitRouteSelectNextA(s16 *arg0);
```

No docblock yet.

### unitRouteSelectNextB

```c
s32 unitRouteSelectNextB(PlayerRecord *squad);
```

Hand the player the next unit of the squad: first one that waits for it, then any that is not held back.

Parameters:

- `squad`: the player record

Returns: 0, or -1 when there is no other unit

### unitResolveTargetRoute

```c
s32 unitResolveTargetRoute(void *arg0);
```

No docblock yet.

### playerAddPoint

```c
void playerAddPoint(s32 arg0, f32 *arg1, s32 arg2, s32 arg3);
```

No docblock yet.

### playerAddStation

```c
static inline void playerAddStation(s32 owner, f32 *point, Scene *scene, SceneObject *object);
```

Give a player the bunker an object marks, when the player takes part and has none yet.

Parameters:

- `owner`: the number of the player
- `point`: the place of the bunker
- `scene`: the scene
- `object`: the object

### effectSpawnStationsForPlayers

```c
void effectSpawnStationsForPlayers(void);
```

Make a bunker for each player from the marked objects of the scene.

### countdownIsActive

```c
s32 countdownIsActive(struct PlayerRecord *arg0);
```

No docblock yet.

### countdownTick

```c
void countdownTick(struct PlayerRecord *self);
```

Take one unit off those a player still has to bring in.

Parameters:

- `self`: the player

### entityResetValueF0SetAnchor

```c
void entityResetValueF0SetAnchor(PlayerRecord *entity, s32 value);
```

No docblock yet.

### unitEyeOffset

```c
static inline Vec3f *unitEyeOffset(PlayerRecord *player, EffectContact *contact);
```

The place of the eye for a unit: by the kind of the unit, the camera setting of the player and the number of views.

Parameters:

- `player`: the player record
- `contact`: the contact of the unit

Returns: the offset of the eye

### lookFromUnit

```c
static inline void lookFromUnit(PlayerRecord *player, CombatUnit *unit);
```

Look at a unit from the place the camera setting of the player asks for.

### cameraApplyModeFromRecord

```c
void cameraApplyModeFromRecord(void *arg0);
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
s32 playerCameraCycleTarget(PlayerRecord *player);
```

Bring the next tank of a player into the map. The tank kind comes from the roster of the player, the place from the starts of the mission or from the free starts of the map.

Parameters:

- `player`: the player

Returns: 0, or -1 when no start or no unit is free

### playerCameraFindTarget

```c
s32 playerCameraFindTarget(PlayerRecord *player);
```

Bring one helper tank of a player into the map, at a start of the mission that was not used for some time.

Parameters:

- `player`: the player

Returns: 0, or -1 when no start or no unit is free

### playerRecordAddScore

```c
void playerRecordAddScore(PlayerRecord *arg0, s32 arg1);
```

No docblock yet.

### playerAddScoreById

```c
void playerAddScoreById(s32 id, s32 amount);
```

No docblock yet.

### showEntityMessage

```c
static inline void showEntityMessage(PlayerRecord *entity, char *text0, char *text1);
```

No docblock yet.

### playerAdjustTeamCounter

```c
void playerAdjustTeamCounter(s32 index, s32 delta);
```

No docblock yet.

### squadCountActiveUnits

```c
void squadCountActiveUnits(PlayerRecord *squad);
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

Rebuild the projection of every player that has a view, for a new far plane. The aspect follows the split of the screen.

Parameters:

- `arg0`: the distance of the far plane

Returns: nothing is returned, the type is only declared

---

## Related

- Uses: [abi](../../../include/PR/abi.md), [ai_commands](../../../include/game/ai_commands.md), [data_records](../../../include/game/data_records.md), [saved_settings](../../../include/game/saved_settings.md), [sys_80076000](../../../include/game/sys_80076000.md), [bt_ai_team](../../../include/shared/bt_ai_team.md), [bt_camera](../../../include/shared/bt_camera.md), [bt_navigation_mesh](../../../include/shared/bt_navigation_mesh.md), [bt_player](../../../include/shared/bt_player.md), [bt_records](../../../include/shared/bt_records.md), [bt_span_1000_code_8007a470](../../../include/shared/bt_span_1000_code_8007a470.md), [bt_span_1000_code_800824e4](../../../include/shared/bt_span_1000_code_800824e4.md), [bt_span_1000_code_80091a60](../../../include/shared/bt_span_1000_code_80091a60.md), [bt_span_1000_code_80094704](../../../include/shared/bt_span_1000_code_80094704.md), [bt_unit](../../../include/shared/bt_unit.md)
- Used By: none
- Related Blobs: none
