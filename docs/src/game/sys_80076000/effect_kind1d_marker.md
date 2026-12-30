<!-- cakeunbake:generated, do not edit by hand -->

[Prev](effect_kind1b_target.md) | [Up](../../../Home.md) | [Next](effect_kind2b_spawn.md)

# effect_kind1d_marker

Source: `src/game/sys_80076000/effect_kind1d_marker.c`

## Data

None.

## Functions

### playerDecayVelocityScale

```c
void playerDecayVelocityScale(void);
```

No docblock yet.

### counter803C4D70Increment

```c
void counter803C4D70Increment(void);
```

No docblock yet.

### counter803C4D70Clear

```c
void counter803C4D70Clear(void);
```

No docblock yet.

### effectKind1DDraw

```c
void effectKind1DDraw(EffectKind1D *effect);
```

No docblock yet.

### effectSpawnKind1DMarker

```c
s32 effectSpawnKind1DMarker(PointZX *pos, s32 tag);
```

No docblock yet.

### effectKind1DTick

```c
void effectKind1DTick(EffectKind1D *effect, s32 *state);
```

No docblock yet.

### effectKind1DHandler

```c
inline void effectKind1DHandler(EffectKind1D *arg0, EffectKind00 *arg1, s32 arg2, EffectMessage *arg3);
```

No docblock yet.

### effectReportDeadline

```c
inline void effectReportDeadline(EffectKind1D *effect, void *unused1, void *unused2, PositionReport *report);
```

No docblock yet.

### effectForwardCall8B89C

```c
void effectForwardCall8B89C(void *effect);
```

No docblock yet.

### effectForwardTo8B89C

```c
void effectForwardTo8B89C(void *effect);
```

No docblock yet.

### effectKind1DHandleEvent

```c
void effectKind1DHandleEvent(EffectKind1D *effect, EffectKind00 *sender, u32 action, void *unused, EffectMessage *result);
```

No docblock yet.

### effectSpawnKind1E

```c
void effectSpawnKind1E(PointZX *a, PointZX *b, PointZX *c, s32 param, u16 angle, u8 useEntity);
```

No docblock yet.

---

## Related

- Uses: [sys_80076000](../../../include/game/sys_80076000.md), [bt_player](../../../include/shared/bt_player.md), [bt_records](../../../include/shared/bt_records.md), [bt_span_1000_code_8008b1f0](../../../include/shared/bt_span_1000_code_8008b1f0.md), [bt_span_1000_code_8008f248](../../../include/shared/bt_span_1000_code_8008f248.md), [bt_unit](../../../include/shared/bt_unit.md)
- Used By: none
- Related Blobs: none
