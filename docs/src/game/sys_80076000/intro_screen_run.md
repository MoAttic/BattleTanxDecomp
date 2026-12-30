<!-- cakeunbake:generated, do not edit by hand -->

[Prev](intro_screen_overlay.md) | [Up](../../../Home.md) | [Next](key_lookup_store.md)

# intro_screen_run

Source: `src/game/sys_80076000/intro_screen_run.c`

## Data

None.

## Functions

### introScreenDrawFallTitle

```c
static inline void introScreenDrawFallTitle(void);
```

Draw the title of the first part, under one fade.

### introScreenDrawAftermathTitle

```c
static inline void introScreenDrawAftermathTitle(void);
```

Draw the title of the second part, under one fade.

### value803276E0Clear

```c
void value803276E0Clear(void);
```

No docblock yet.

### menuTimeUsec

```c
static inline u64 menuTimeUsec(void);
```

No docblock yet.

### menuStartMusic

```c
static inline void menuStartMusic(s32 music);
```

No docblock yet.

### introScreenUpdateState

```c
void introScreenUpdateState(void);
```

Get the current part of the intro ready: load its pictures, set the times of its fades and start its music.

### introScreenDrawState01

```c
void introScreenDrawState01(void);
```

Draw the first intro page: one full screen picture and its text, faded in and out.

### introScreenDrawState02

```c
void introScreenDrawState02(void);
```

Draw the second intro page: one picture in the frame and its text.

### introScreenDrawState03

```c
void introScreenDrawState03(void);
```

Draw an intro page of three pictures that fade in one after another, with the text of the current one.

### introScreenDrawState05

```c
void introScreenDrawState05(void);
```

Draw an intro page of three pictures that fade in one after another, with the text of the current one.

### introScreenDrawState06

```c
void introScreenDrawState06(void);
```

Draw an intro page of three pictures that fade in one after another, with the text of the current one.

### introScreenDrawState07

```c
void introScreenDrawState07(void);
```

Draw an intro page with one picture and one line of text, under a fade.

### introScreenDrawState08

```c
void introScreenDrawState08(void);
```

Draw an intro page of three pictures that fade in one after another, with the text of the current one.

### introScreenDrawState0A

```c
void introScreenDrawState0A(void);
```

Draw an intro page of three pictures that fade in one after another, with the text of the current one.

### introScreenDrawState0B

```c
void introScreenDrawState0B(void);
```

Draw an intro page of three pictures that fade in one after another, with the text of the current one, under a fade.

### introScreenDrawState0C

```c
void introScreenDrawState0C(void);
```

Draw an intro page of five pictures that fade over each other, with one white flash.

### introScreenDrawState0D

```c
void introScreenDrawState0D(void);
```

Draw an intro page with one full screen picture under two fades.

### introScreenDrawState0F

```c
void introScreenDrawState0F(void);
```

Draw an intro page of three pictures that fade in one after another, with the text of the current one.

### introScreenDrawState10

```c
void introScreenDrawState10(void);
```

Draw an intro page where a second picture fades in over the first, with its text.

### introScreenDrawState11

```c
void introScreenDrawState11(void);
```

Draw an intro page of three pictures that fade in one after another, with the text of the current one.

### introScreenDrawState12

```c
void introScreenDrawState12(void);
```

Draw the last intro page: one picture and the text of the current part, under two fades.

### introScreenDrawFrame

```c
void introScreenDrawFrame(f32 unused);
```

No docblock yet.

### introScreenRun

```c
s32 introScreenRun(void);
```

No docblock yet.

---

## Related

- Uses: [abi](../../../include/PR/abi.md), [sys_80076000](../../../include/game/sys_80076000.md), [bt_common_types_d507c48987bb](../../../include/shared/bt_common_types_d507c48987bb.md), [bt_gfx](../../../include/shared/bt_gfx.md), [bt_span_1000_code_800a9fc4](../../../include/shared/bt_span_1000_code_800a9fc4.md), [code_800aa098](../../../include/span_1000/code_800aa098.md)
- Used By: none
- Related Blobs: none
