<!-- cakeunbake:generated, do not edit by hand -->

[Prev](billboard.md) | [Up](../../Home.md) | [Next](depth_samples.md)

# data_records

Source: `include/game/data_records.h`

## Data

### struct RuleTerm

```c
struct RuleTerm
```

No docblock yet.

Behavior:

- One condition or weight of an AI rule. aiSelectRuleAction reads a list until key is 0.

### struct Rule

```c
struct Rule
```

No docblock yet.

Behavior:

- An AI rule. aiSelectRuleAction reads rules until action is 0, at most 5 of them.

### struct AiPlay

```c
struct AiPlay
```

No docblock yet.

Behavior:

- An AI play. aiScorePlayerOptions reads a list of plays until the next action is 0.

### struct StageRecord

```c
struct StageRecord
```

No docblock yet.

Behavior:

- One game stage of 0x220 bytes. gameRunStageRequest copies it into the running state. The per player arrays are indexed by player number, and layers by the color group and the player.

### struct EffectProfileRecord

```c
struct EffectProfileRecord
```

No docblock yet.

Behavior:

- The stored form of EffectProfile (game/offset_effect.h) from its offset 4. D_80137940 names the profile, and nothing reads the 4 bytes before timing. The effect code reads timing as u16 duration or u32 period.

### struct SelectionEntry

```c
struct SelectionEntry
```

No docblock yet.

Behavior:

- One entry of the 72 byte table tableEntry72Get indexes.

### struct HudIcon

```c
struct HudIcon
```

No docblock yet.

Behavior:

- One HUD map of 40 bytes. The HUD code loads the image from the ROM range, centers it by width and height, scales world positions by the spans and draws the marker at the position of the split screen layout.

### struct StageImage

```c
struct StageImage
```

No docblock yet.

Behavior:

- A stage image. gameLoadStageAssets loads the ROM range and hudDrawAll draws it at this size.

### struct TextBlock

```c
struct TextBlock
```

No docblock yet.

Behavior:

- One text block. textDrawLinesLeft gets the line list and its count.

### struct CreditLine

```c
struct CreditLine
```

No docblock yet.

Behavior:

- One credits line. creditsDrawScroll selects the font, sets the color and centers the text.

## Functions

None.

---

## Related

- Uses: [bt_ai_team](../shared/bt_ai_team.md), [bt_span_1000_code_8007c700](../shared/bt_span_1000_code_8007c700.md)
- Used By: [ai_queue_run](../../src/game/sys_80076000/ai_queue_run.md)
- Related Blobs: none
