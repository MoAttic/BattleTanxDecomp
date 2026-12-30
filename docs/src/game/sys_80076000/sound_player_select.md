<!-- cakeunbake:generated, do not edit by hand -->

[Prev](shot_effect.md) | [Up](../../../Home.md) | [Next](sound_stop.md)

# sound_player_select

Source: `src/game/sys_80076000/sound_player_select.c`

## Data

None.

## Functions

### soundPlayerSelectAndCheck

```c
s32 soundPlayerSelectAndCheck(s16 value);
```

No docblock yet.

### soundPlayEffectSlot

```c
s32 soundPlayEffectSlot(s32 arg0, s32 arg1);
```

Play a sound effect. When all slots are taken, the first idle one is freed for it.

Parameters:

- `arg0`: the number of the sound
- `arg1`: the priority

Returns: the slot that plays it, or -1

---

## Related

- Uses: [sys_80076000](../../../include/game/sys_80076000.md), [sys_8011c210](../../../include/game/sys_8011c210.md)
- Used By: none
- Related Blobs: none
