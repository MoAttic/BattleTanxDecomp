<!-- cakeunbake:generated, do not edit by hand -->

[Prev](controller_read_mirrored.md) | [Up](../../../Home.md) | [Next](controller_system.md)

# controller_setup_screen

Source: `src/game/sys_80076000/controller_setup_screen.c`

## Data

None.

## Functions

### menuDrawKindText

```c
void menuDrawKindText(s32 kind);
```

No docblock yet.

### hudDrawBonusTally

```c
void hudDrawBonusTally(s32 tick, s32 kind, s32 points, s32 bonus, s32 level, s32 time, s32 mode);
```

No docblock yet.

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

### controllerSetupScreenDraw

```c
s32 controllerSetupScreenDraw(s32 unused);
```

No docblock yet.

### controllerSetupScreenRun

```c
s32 controllerSetupScreenRun(void);
```

No docblock yet.

### findSlot

```c
static inline u8 findSlot(s32 player, s32 n);
```

No docblock yet.

### menuAssignSlotValueSwap

```c
void menuAssignSlotValueSwap(s32 player, s32 n, u32 value);
```

No docblock yet.

### controllerApplyPreset

```c
static void controllerApplyPreset(s32 player, s32 step);
```

No docblock yet.

### controllerSetupHandleInput

```c
s32 controllerSetupHandleInput(void);
```

No docblock yet.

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

No docblock yet.

### menuCountDistinctSlots

```c
s32 menuCountDistinctSlots(void);
```

No docblock yet.

---

## Related

- Uses: [mapped_data](../../../include/game/mapped_data.md), [sys_80076000](../../../include/game/sys_80076000.md), [bt_records](../../../include/shared/bt_records.md), [bt_span_1000_code_8007a470](../../../include/shared/bt_span_1000_code_8007a470.md), [bt_span_1000_code_80094704](../../../include/shared/bt_span_1000_code_80094704.md), [code_800e9538](../../../include/span_1000/code_800e9538.md)
- Used By: none
- Related Blobs: none
