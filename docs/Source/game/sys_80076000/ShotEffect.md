<!-- cakeunbake:generated, do not edit by hand -->

[Prev](SettingsSelection) | [Up](Home) | [Next](SoundPlayerSelect)

# ShotEffect

Source: `src/game/sys_80076000/shot_effect.c`

## Data

None.

## Functions

### effectSpawnShot

```c
s32 effectSpawnShot(u32 kind, f32 *position, u16 volume, s8 player, s32 motion, u8 alternate);
```

No docblock yet.

### objectReleaseChild

```c
void objectReleaseChild(Obj80137A3C *arg0, s32 *arg1);
```

No docblock yet.

### shotEffectSoundForKind

```c
s32 shotEffectSoundForKind(ShotEffect *object);
```

No docblock yet.

### effectKind1ADraw

```c
void effectKind1ADraw(void *arg0);
```

No docblock yet.

### shotRelease

```c
static void shotRelease(ShotEffect *shot);
```

No docblock yet.

### effectDetonateByKind

```c
void effectDetonateByKind(ShotEffect *shot, s32 source, s32 unused, PositionReport *report);
```

No docblock yet.

### objectReportPosition

```c
void objectReportPosition(Unknown800A0908 *object, s32 arg1, s32 arg2, Unknown800A0908Part1 *report);
```

No docblock yet.

### effectDetonateSpawnDebris

```c
void effectDetonateSpawnDebris(ShotEffect *arg0, s32 arg1, s32 arg2, s32 arg3);
```

No docblock yet.

### effectDetonateObject

```c
void effectDetonateObject(Unknown800A0AD4 *object);
```

No docblock yet.

### effectShotReport

```c
void effectShotReport(ShotEffect *effect, s32 arg1, u32 message, s32 arg3, PositionReport *report);
```

No docblock yet.

---

## Related

- Uses: [BtPlayer](BtPlayer), [BtRecords](BtRecords), [BtSpan1000Code8008B1F0](BtSpan1000Code8008B1F0), [Code8008F4Ec](Code8008F4Ec), [Code800E9538](Code800E9538), [MappedData](MappedData), [Sys80076000](Sys80076000)
- Used By: none
- Related Blobs: none
