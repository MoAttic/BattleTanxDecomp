<!-- cakeunbake:generated, do not edit by hand -->

[Prev](bt_span_1000_code_800824e4.md) | [Up](../../Home.md) | [Next](bt_span_1000_code_8008f248.md)

# bt_span_1000_code_8008b1f0

Source: `include/shared/bt_span_1000_code_8008b1f0.h`

## Data

### struct EffectHeader

```c
struct EffectHeader
```

No docblock yet.

### struct EffectContact

```c
struct EffectContact
```

No docblock yet.

### struct GrenadeEffect

```c
struct GrenadeEffect
```

No docblock yet.

### struct PointZX

```c
struct PointZX
```

No docblock yet.

### struct SegmentHit

```c
struct SegmentHit
```

No docblock yet.

### struct EffectMatrix16

```c
struct EffectMatrix16
```

No docblock yet.

### struct Vec3f

```c
struct Vec3f
```

No docblock yet.

### struct EffectKind16

```c
struct EffectKind16
```

No docblock yet.

### struct EffectKind2B

```c
struct EffectKind2B
```

No docblock yet.

### struct EffectKind2BParams

```c
struct EffectKind2BParams
```

No docblock yet.

### struct ScriptedEffect

```c
struct ScriptedEffect
```

No docblock yet.

### struct EffectScriptStep

```c
struct EffectScriptStep
```

No docblock yet.

### struct EffectKind2DTriple

```c
struct EffectKind2DTriple
```

No docblock yet.

### struct EffectKind2DParams

```c
struct EffectKind2DParams
```

No docblock yet.

### struct EffectKind2D

```c
struct EffectKind2D
```

No docblock yet.

### struct EffectKind0D

```c
struct EffectKind0D
```

No docblock yet.

### struct EffectKind0A

```c
struct EffectKind0A
```

No docblock yet.

### struct EffectSlot

```c
struct EffectSlot
```

No docblock yet.

### struct EffectKind

```c
struct EffectKind
```

No docblock yet.

### struct EffectKind08

```c
struct EffectKind08
```

No docblock yet.

### struct EffectKind18

```c
struct EffectKind18
```

No docblock yet.

### struct ShotEffect

```c
struct ShotEffect
```

No docblock yet.

### struct PositionReport

```c
struct PositionReport
```

No docblock yet.

### struct EffectKind19

```c
struct EffectKind19
```

No docblock yet.

### struct EffectKind21

```c
struct EffectKind21
```

No docblock yet.

### struct EffectKind17

```c
struct EffectKind17
```

No docblock yet.

### struct EffectKind11

```c
struct EffectKind11
```

No docblock yet.

### struct EffectKind12

```c
struct EffectKind12
```

No docblock yet.

### struct EffectKind1F

```c
struct EffectKind1F
```

No docblock yet.

### struct EffectKind20

```c
struct EffectKind20
```

No docblock yet.

### struct EffectKind1D

```c
struct EffectKind1D
```

No docblock yet.

### struct SequenceEffect

```c
struct SequenceEffect
```

An effect that plays a counted series of steps.

Behavior:

- Hold the step counter and its count after the effect header, and the index of the scene object the effect follows.

### struct EffectKind0C

```c
struct EffectKind0C
```

No docblock yet.

### struct EffectKind23

```c
struct EffectKind23
```

No docblock yet.

### struct EffectKind1E

```c
struct EffectKind1E
```

No docblock yet.

### struct EffectKind04

```c
struct EffectKind04
```

No docblock yet.

### struct EffectKind10

```c
struct EffectKind10
```

No docblock yet.

### struct EffectKind14

```c
struct EffectKind14
```

No docblock yet.

### struct EffectKind15

```c
struct EffectKind15
```

No docblock yet.

### struct EffectKind1B

```c
struct EffectKind1B
```

No docblock yet.

### struct EffectMessage

```c
struct EffectMessage
```

No docblock yet.

### struct EffectSortEntry

```c
struct EffectSortEntry
```

No docblock yet.

## Functions

None.

---

## Related

- Uses: none
- Used By: [offset_effect](../game/offset_effect.md), [sys_80076000](../game/sys_80076000.md), [bt_camera](bt_camera.md), [bt_span_1000_code_8008f248](bt_span_1000_code_8008f248.md), [bt_span_1000_code_800e21e4](bt_span_1000_code_800e21e4.md), [code_800a6864](../span_1000/code_800a6864.md), [ai_player_dispatch](../../src/game/sys_80076000/ai_player_dispatch.md), [effect_allocate](../../src/game/sys_80076000/effect_allocate.md), [effect_child_release](../../src/game/sys_80076000/effect_child_release.md), [effect_contact](../../src/game/sys_80076000/effect_contact.md), [effect_debris_burst](../../src/game/sys_80076000/effect_debris_burst.md), [effect_gate_events](../../src/game/sys_80076000/effect_gate_events.md), [effect_gate_kind21](../../src/game/sys_80076000/effect_gate_kind21.md), [effect_grenade](../../src/game/sys_80076000/effect_grenade.md), [effect_kind10](../../src/game/sys_80076000/effect_kind10.md), [effect_kind1b_target](../../src/game/sys_80076000/effect_kind1b_target.md), [effect_kind1d_marker](../../src/game/sys_80076000/effect_kind1d_marker.md), [effect_kind2b_spawn](../../src/game/sys_80076000/effect_kind2b_spawn.md), [effect_kind2d_lines](../../src/game/sys_80076000/effect_kind2d_lines.md), [effect_overlay_quad](../../src/game/sys_80076000/effect_overlay_quad.md), [effect_profile39](../../src/game/sys_80076000/effect_profile39.md), [effect_profile40](../../src/game/sys_80076000/effect_profile40.md), [effect_profile41](../../src/game/sys_80076000/effect_profile41.md), [effect_profile42](../../src/game/sys_80076000/effect_profile42.md), [effect_profile_sprite](../../src/game/sys_80076000/effect_profile_sprite.md), [effect_slot_lists](../../src/game/sys_80076000/effect_slot_lists.md), [effect_wall](../../src/game/sys_80076000/effect_wall.md), [matrix_transform](../../src/game/sys_80076000/matrix_transform.md), [mesh_load_level](../../src/game/sys_80076000/mesh_load_level.md), [shot_effect](../../src/game/sys_80076000/shot_effect.md), [team_ref_counts](../../src/game/sys_80076000/team_ref_counts.md), [unit_ai_state](../../src/game/sys_80076000/unit_ai_state.md), [unit_damage_events](../../src/game/sys_80076000/unit_damage_events.md)
- Related Blobs: none
