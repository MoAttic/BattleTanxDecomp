<!-- cakeunbake:generated, do not edit by hand -->

[Prev](EffectProfile41) | [Up](Home) | [Next](EffectProfileSprite)

# EffectProfile42

Source: `src/game/sys_80076000/effect_profile42.c`

## Data

None.

## Functions

### effectDrawProfile42Unit

```c
void effectDrawProfile42Unit(OffsetEffect *effect);
```

Draw the profile 42 glow of a unit.

Behavior:

- Blend the environment and primary colours of the profile by the elapsed fraction, build the colour commands and queue the unit model for every visible view at the saved matrix of its owner.

### effectSpawnProfile39Velocity

```c
s32 effectSpawnProfile39Velocity(Vec3f *position, Vec3f *velocity);
```

No docblock yet.

### effectStartKind23Return1

```c
s32 effectStartKind23Return1(s32 arg0);
```

No docblock yet.

### effectStartKind20Return1

```c
s32 effectStartKind20Return1(s32 arg0);
```

No docblock yet.

### effectSpawnProfile39Scatter

```c
s32 effectSpawnProfile39Scatter(s32 position, s32 index, s32 stage);
```

No docblock yet.

---

## Related

- Uses: [BtSpan1000Code8008B1F0](BtSpan1000Code8008B1F0), [Code8008F4Ec](Code8008F4Ec), [Code800E9538](Code800E9538), [MappedData](MappedData), [OffsetEffect](OffsetEffect), [Sys80076000](Sys80076000)
- Used By: none
- Related Blobs: none
