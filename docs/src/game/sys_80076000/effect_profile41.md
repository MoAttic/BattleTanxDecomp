<!-- cakeunbake:generated, do not edit by hand -->

[Prev](effect_profile39.md) | [Up](../../../Home.md) | [Next](effect_profile42.md)

# effect_profile41

Source: `src/game/sys_80076000/effect_profile41.c`

## Data

### struct PulseEffect

```c
struct PulseEffect
```

No docblock yet.

### struct EffectResponse

```c
struct EffectResponse
```

No docblock yet.

## Functions

### effectSpawnProfile40

```c
s32 effectSpawnProfile40(void *source, u32 indexX, u32 yz);
```

No docblock yet.

### effectUpdateProfile40

```c
void effectUpdateProfile40(OffsetEffect *effect, s32 *result);
```

No docblock yet.

### effectDrawProfile40

```c
void effectDrawProfile40(OffsetEffect *effect);
```

Draw a shock wave ring, colored by its age.

Parameters:

- `effect`: the ring |

### values8033B630Clear

```c
void values8033B630Clear(void);
```

No docblock yet.

### effectSpawnProfile41Pulse

```c
s32 effectSpawnProfile41Pulse(void *source, u32 indexX, u32 yz);
```

No docblock yet.

### effectUpdateProfile41Pulse

```c
void effectUpdateProfile41Pulse(PulseEffect *effect);
```

No docblock yet.

### effectDrawProfile41

```c
void effectDrawProfile41(PulseEffect *effect);
```

Draw a pulsing ring that turns around three axes.

Parameters:

- `effect`: the ring |

### effectCollisionHandlerA

```c
void effectCollisionHandlerA(void *arg0, void *arg1, s32 unused2, void *arg3);
```

No docblock yet.

### effectCollisionHandlerB

```c
void effectCollisionHandlerB(void *arg0, void *arg1, s32 arg2, s32 unused3, void *arg4);
```

No docblock yet.

### effectSpawnProfile42Muzzle

```c
void effectSpawnProfile42Muzzle(void *data, s32 unused);
```

No docblock yet.

---

## Related

- Uses: [effect_colors](../../../include/game/effect_colors.md), [offset_effect](../../../include/game/offset_effect.md), [sys_80076000](../../../include/game/sys_80076000.md), [bt_span_1000_code_8008b1f0](../../../include/shared/bt_span_1000_code_8008b1f0.md)
- Used By: none
- Related Blobs: none
