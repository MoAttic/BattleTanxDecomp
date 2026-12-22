<!-- cakeunbake:generated, do not edit by hand -->

[Prev](effect_profile41.md) | [Up](../../../Home.md) | [Next](effect_profile_sprite.md)

# effect_profile42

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

- Uses: [mapped_data](../../../include/game/mapped_data.md), [offset_effect](../../../include/game/offset_effect.md), [sys_80076000](../../../include/game/sys_80076000.md), [bt_span_1000_code_8008b1f0](../../../include/shared/bt_span_1000_code_8008b1f0.md), [code_8008f4ec](../../../include/span_1000/code_8008f4ec.md), [code_800e9538](../../../include/span_1000/code_800e9538.md)
- Used By: none
- Related Blobs: none
