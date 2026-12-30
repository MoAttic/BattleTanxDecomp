<!-- cakeunbake:generated, do not edit by hand -->

[Prev](controller_read_mirrored.md) | [Up](../../../Home.md) | [Next](controller_system.md)

# controller_setup_screen

Source: `src/game/sys_80076000/controller_setup_screen.c`

## Data

None.

## Functions

### menuDrawResultsHeader

```c
static inline void menuDrawResultsHeader(s32 showCode, s32 level, s32 tanks, s32 score, s32 mode);
```

Draw the frame of the results screen, and the password for the next level.

Parameters:

- `showCode`: whether to show the password
- `level`: the level for it
- `tanks`: the tanks for it
- `score`: the score for it
- `mode`: the mode for it

### menuDrawLabel800D153C

```c
inline void menuDrawLabel800D153C(void);
```

Draw the label of the score.

### menuDrawLabel800D158C

```c
inline void menuDrawLabel800D158C(void);
```

Draw the label of the kills.

### menuDrawLabel800D15DC

```c
inline void menuDrawLabel800D15DC(void);
```

Draw the label of the par time.

### menuDrawLabel800D162C

```c
inline void menuDrawLabel800D162C(void);
```

Draw the line above the tanks the player starts with.

### menuDrawLabel800D167C

```c
inline void menuDrawLabel800D167C(void);
```

Draw the line above the tanks the player has.

### menuDrawLabel800D16CC

```c
inline void menuDrawLabel800D16CC(void);
```

Draw the line above the bonus tanks.

### menuDrawLabel800D171C

```c
inline void menuDrawLabel800D171C(void);
```

Say that there are no bonus tanks.

### menuDrawValueWhite6A

```c
inline void menuDrawValueWhite6A(s32 value);
```

Draw the number of tanks.

Parameters:

- `value`: the number

### menuDrawLabel800D17D4

```c
inline void menuDrawLabel800D17D4(void);
```

Draw the line above the lost tanks.

### menuDrawLabel800D1824

```c
inline void menuDrawLabel800D1824(void);
```

Say that no tank was lost.

### menuDrawLabel800D1874

```c
inline void menuDrawLabel800D1874(void);
```

Draw the label of the time the player took.

### menuDrawRowLabel

```c
inline void menuDrawRowLabel(s32 arg0, void *arg1);
```

Draw a line of text in green.

Parameters:

- `arg0`: the row
- `arg1`: the text

### menuDrawValueYellow3A

```c
inline void menuDrawValueYellow3A(s32 value);
```

Draw the score.

Parameters:

- `value`: the score

### menuDrawValueWhite46

```c
inline void menuDrawValueWhite46(s32 value);
```

Draw the kills.

Parameters:

- `value`: the kills

### menuDrawTimeLineA

```c
inline void menuDrawTimeLineA(s32 ticks);
```

Draw the par time as minutes and seconds.

Parameters:

- `ticks`: the time

### menuDrawTimeLineB

```c
inline void menuDrawTimeLineB(s32 ticks);
```

Draw the time the player took as minutes and seconds.

Parameters:

- `ticks`: the time

### hudSetupResultsRenderState

```c
void hudSetupResultsRenderState(s32 count);
```

Draw a row of marks on the results screen, three in a line.

Parameters:

- `count`: how many |

### soundPlayForKind

```c
void soundPlayForKind(u32 kind);
```

No docblock yet.

### rowSection

```c
static inline s32 rowSection(s32 row, s32 first, s32 header, s32 base, s32 *isFirst, s32 *offset, s32 section);
```

No docblock yet.

### rowSectionForIndex

```c
s32 rowSectionForIndex(s32 row, s32 count1, s32 count2, s32 count3, s32 count4, s32 *isFirst, s32 *offset);
```

No docblock yet.

### hudDrawLevelResults

```c
void hudDrawLevelResults(s32 tick, s32 score, s32 kills, s32 time, s32 parTime, s32 timeBonus, s32 startTanks, s32 bonusTanks, s32 lostTanks, s32 showCode, s32 level, s32 mode);
```

Draw the results of a level, one part after the other: the score, the kills, both times, the time bonus and the tanks.

Parameters:

- `tick`: how long it runs
- `score`: the score
- `kills`: the kills
- `time`: the time the player took
- `parTime`: the par time
- `timeBonus`: the points for the time left
- `startTanks`: the tanks the player starts with
- `bonusTanks`: the bonus tanks
- `lostTanks`: the lost tanks
- `showCode`: whether to show the password
- `level`: the level for it
- `mode`: the mode for it

### menuDrawLevelCounter

```c
void menuDrawLevelCounter(s32 level, s32 value);
```

No docblock yet.

### menuSetListBounds

```c
inline void menuSetListBounds(s32 arg0, s32 arg1);
```

Set the ticks at which the parts of the bonus tally begin.

Parameters:

- `arg0`: the tanks the player started with
- `arg1`: the bonus tanks

### rangeTableFind

```c
inline s32 rangeTableFind(s32 value, s32 arg1, s32 arg2, s32 *exact, s32 *offset);
```

Find the part of the tally that runs.

Parameters:

- `value`: the tick
- `arg1`: not read
- `arg2`: not read
- `exact`: receives whether the part begins at this tick
- `offset`: receives how far into it the tick is

Returns: the number of the part, 8 past the last one

### menuDrawTitledValue

```c
inline void menuDrawTitledValue(s32 arg0, s32 arg1, s32 arg2, s32 arg3);
```

Draw the title of the tally and the password for the next level.

Parameters:

- `arg0`: the level
- `arg1`: the tanks the player keeps
- `arg2`: the time
- `arg3`: the mode

### menuDrawNumber

```c
inline void menuDrawNumber(s32 value);
```

Draw the wave the player got killed in.

Parameters:

- `value`: the wave

### menuDrawLabel800D3CD4

```c
inline void menuDrawLabel800D3CD4(void);
```

Draw the heading of the rank.

### menuDrawKindText

```c
void menuDrawKindText(s32 kind);
```

No docblock yet.

### menuDrawArmyLabel

```c
static inline void menuDrawArmyLabel(void *text);
```

Draw the line above the row of tanks.

Parameters:

- `text`: the line

### hudDrawBonusTally

```c
void hudDrawBonusTally(s32 tick, s32 kind, s32 points, s32 bonus, s32 level, s32 time, s32 mode);
```

Draw the tally after a game over: the wave, the rank of the player, the tanks they started with and the bonus tanks, one after the other.

Parameters:

- `tick`: how long it runs
- `kind`: the wave
- `points`: the tanks they started with
- `bonus`: the bonus tanks
- `level`: the level for the password
- `time`: the time for it
- `mode`: the mode for it

### controllerInitBindings

```c
void controllerInitBindings(void);
```

No docblock yet.

### screenLoadImage5

```c
void screenLoadImage5(void);
```

No docblock yet.

### findSlot

```c
static inline u8 findSlot(s32 player, s32 n);
```

No docblock yet.

### lowestBit

```c
static inline u8 lowestBit(u32 bits);
```

The number of the lowest bit that is set, counted from 1.

Parameters:

- `bits`: the bits, not 0

Returns: the number

### beside

```c
static inline s32 beside(s32 base, s32 offset);
```

A place at an offset from another one.

### buttonNumber

```c
static inline u8 buttonNumber(u32 buttons);
```

The number of the lowest button that is held, counted from 1, and 0 for none.

### controllerSetupScreenDraw

```c
void controllerSetupScreenDraw(s32 unused);
```

No docblock yet.

### controllerSetupScreenRun

```c
s32 controllerSetupScreenRun(void);
```

Run the controller setup until it is left, then draw three more frames.

Returns: TODO

### menuAssignSlotValueSwap

```c
void menuAssignSlotValueSwap(s32 player, s32 n, u32 value);
```

No docblock yet.

### controllerApplyPreset

```c
static inline void controllerApplyPreset(s32 player, s32 step);
```

Give a player the next of the four saved control presets.

Parameters:

- `player`: which player
- `step`: how many presets to go on

### controllerRestorePreset

```c
static inline void controllerRestorePreset(s32 player);
```

Give a player the control preset it had picked back.

Parameters:

- `player`: which player

### controllerSetupHandleInput

```c
s32 controllerSetupHandleInput(void);
```

Read the pads on the controller setup screen: set buttons, pick or restore a preset and move the cursor.

Returns: TODO

### menuSelectionReset

```c
void menuSelectionReset(void);
```

No docblock yet.

### menuSetupPlayerSlotsA

```c
void menuSetupPlayerSlotsA(void);
```

No docblock yet.

### menuSetupPlayerSlotsB

```c
void menuSetupPlayerSlotsB(void);
```

No docblock yet.

### menuDrawPlayerSelectFrame

```c
s32 menuDrawPlayerSelectFrame(s32 unused);
```

No docblock yet.

### drawMenuFrame

```c
static inline void drawMenuFrame(s32 (*draw)(s32));
```

No docblock yet.

### menuRunPlayerSelect

```c
s32 menuRunPlayerSelect(void);
```

No docblock yet.

### playerSelectHandleInput

```c
s32 playerSelectHandleInput(void);
```

Read the pads on the player select screen: teams, tank kinds, computer players and ready marks.

Returns: TODO

### menuCountDistinctSlots

```c
s32 menuCountDistinctSlots(void);
```

No docblock yet.

---

## Related

- Uses: [rom_span](../../../include/game/rom_span.md), [saved_settings](../../../include/game/saved_settings.md), [sys_80076000](../../../include/game/sys_80076000.md), [bt_gfx](../../../include/shared/bt_gfx.md), [bt_records](../../../include/shared/bt_records.md), [bt_span_1000_code_8007a470](../../../include/shared/bt_span_1000_code_8007a470.md), [bt_span_1000_code_80094704](../../../include/shared/bt_span_1000_code_80094704.md)
- Used By: none
- Related Blobs: none
