<!-- cakeunbake:generated, do not edit by hand -->

[Prev](random_seed.md) | [Up](../../../Home.md) | [Next](scene_clip_edge.md)

# save_screen

Source: `src/game/sys_80076000/save_screen.c`

## Data

None.

## Functions

### probePak

```c
static inline void probePak(void);
```

Look for a Controller Pak and read its notes and its free space. D_80328160 tells how it went, 0 for well.

### screenLoadImage8

```c
inline void screenLoadImage8(void);
```

No docblock yet.

### saveScreenDraw

```c
void saveScreenDraw(void);
```

No docblock yet.

### saveScreenRun

```c
u16 saveScreenRun(void);
```

No docblock yet.

### savePakProbe

```c
inline s32 savePakProbe(void);
```

No docblock yet.

### saveFindSlotByName

```c
s32 saveFindSlotByName(void);
```

No docblock yet.

### saveScreenHandleInput

```c
s32 saveScreenHandleInput(void);
```

No docblock yet.

### saveScreenDrawEntries

```c
void saveScreenDrawEntries(u8 highlight);
```

No docblock yet.

### saveSettingsInitDefaults

```c
void saveSettingsInitDefaults(void);
```

No docblock yet.

### controllerPakFindSaveEntry

```c
s32 controllerPakFindSaveEntry(void);
```

No docblock yet.

### gameStageRequestInit

```c
s32 gameStageRequestInit(s8 arg0, s32 arg1, s32 arg2, s16 arg3, u8 arg4, SavedPreset *arg5);
```

No docblock yet.

### cartWaitCommandDone

```c
void cartWaitCommandDone(void);
```

No docblock yet.

### controllerPakFindSaveEntryAlt

```c
s32 controllerPakFindSaveEntryAlt(void);
```

No docblock yet.

### saveSettingsApplyLoaded

```c
s32 saveSettingsApplyLoaded(void);
```

No docblock yet.

### savePakProbeHasController

```c
s32 savePakProbeHasController(void);
```

No docblock yet.

### menuMoveCursorClamped

```c
void menuMoveCursorClamped(s32 arg0);
```

No docblock yet.

---

## Related

- Uses: [saved_settings](../../../include/game/saved_settings.md), [sys_80076000](../../../include/game/sys_80076000.md), [bt_span_1000_code_8007a470](../../../include/shared/bt_span_1000_code_8007a470.md)
- Used By: none
- Related Blobs: none
