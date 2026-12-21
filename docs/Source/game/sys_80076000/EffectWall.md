<!-- cakeunbake:generated, do not edit by hand -->

[Prev](EffectSlotLists) | [Up](Home) | [Next](FontInitTable)

# EffectWall

Source: `src/game/sys_80076000/effect_wall.c`

## Data

### struct Record800F2044A

```c
struct Record800F2044A
```

No docblock yet.

### struct WallHit

```c
struct WallHit
```

No docblock yet.

### struct Record800F29F0A

```c
struct Record800F29F0A
```

No docblock yet.

### struct BouncingEffect

```c
struct BouncingEffect
```

No docblock yet.

### struct FadeEffect

```c
struct FadeEffect
```

No docblock yet.

### struct Record800F3344A

```c
struct Record800F3344A
```

No docblock yet.

### struct Record800F3344B

```c
struct Record800F3344B
```

No docblock yet.

## Functions

### effectKind20Update

```c
void effectKind20Update(EffectKind20 *arg0, s32 *arg1);
```

No docblock yet.

### effectSpawnKind17

```c
void *effectSpawnKind17(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4);
```

No docblock yet.

### callbackStateClear

```c
void callbackStateClear(struct CallbackState *arg0);
```

No docblock yet.

### effectWallSyncBox

```c
void effectWallSyncBox(EffectKind17 *effect, void *sender, s32 *index);
```

No docblock yet.

### effectWallHandleHit

```c
s32 effectWallHandleHit(EffectKind17 *wall, void *sender, WallHit *hit, void *output);
```

No docblock yet.

### effectWallHandleEvent

```c
void effectWallHandleEvent(EffectKind17 *effect, void *sender, u32 event, s32 *index, void *output);
```

No docblock yet.

### effectKind18Update

```c
int effectKind18Update(EffectKind18 *arg0, s32 *arg1);
```

No docblock yet.

### effectSpawnKind18

```c
void effectSpawnKind18(EffectHeader *owner, Vec3f *position, u16 angle);
```

No docblock yet.

### effectKind18Draw

```c
void effectKind18Draw(QueryObject *arg0);
```

No docblock yet.

### effectSpawnKind0E

```c
s32 effectSpawnKind0E(f32 *origin, u16 heading, u8 player, s32 owner);
```

No docblock yet.

### effectKind0EUpdate

```c
void effectKind0EUpdate(BouncingEffect *effect, s32 *state);
```

No docblock yet.

### effectDrawRotatedModel

```c
void effectDrawRotatedModel(void *arg0);
```

No docblock yet.

### effectSpawnKind19

```c
void effectSpawnKind19(u8 red, u8 green, u8 blue, s32 value10, s32 value18);
```

No docblock yet.

### effectKind19Update

```c
void effectKind19Update(EffectKind19 *effect, s32 *state);
```

No docblock yet.

### effectDrawFadeOverlay

```c
void effectDrawFadeOverlay(void *arg0);
```

No docblock yet.

### effectSpawnKind20

```c
void effectSpawnKind20(s8 arg0, s8 arg1, s8 arg2, s8 arg3, u8 arg4, u8 arg5, s32 arg6, s32 arg7);
```

No docblock yet.

### effectUpdateColorFade

```c
void effectUpdateColorFade(Unknown800F30C8 *effect, s32 *state);
```

No docblock yet.

### videoInterpolateFadeColor

```c
void videoInterpolateFadeColor(Unknown800F3234 *fade);
```

No docblock yet.

### effectSpawnKind0F

```c
s32 effectSpawnKind0F(void *arg0, u16 arg1, s8 arg2, s32 arg3);
```

No docblock yet.

---

## Related

- Uses: [BtCallbackState](BtCallbackState), [BtRecords](BtRecords), [BtSpan1000Code8008B1F0](BtSpan1000Code8008B1F0), [Code8008F4Ec](Code8008F4Ec), [Code800A6864](Code800A6864), [Code800E9538](Code800E9538), [MappedData](MappedData), [Sys80076000](Sys80076000)
- Used By: none
- Related Blobs: none
