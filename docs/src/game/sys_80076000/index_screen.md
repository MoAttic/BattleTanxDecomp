<!-- cakeunbake:generated, do not edit by hand -->

[Prev](impact_marker.md) | [Up](../../../Home.md) | [Next](intro_screen_draw.md)

# index_screen

Source: `src/game/sys_80076000/index_screen.c`

## Data

### struct PasswordProgress

```c
struct PasswordProgress
```

No docblock yet.

## Functions

### screenLoadImage9

```c
void screenLoadImage9(void);
```

No docblock yet.

### indexScreenDraw

```c
s32 indexScreenDraw(s32 unused);
```

No docblock yet.

### indexScreenRun

```c
s32 indexScreenRun(void);
```

No docblock yet.

### menuHandleIndexInput

```c
s32 menuHandleIndexInput(void);
```

No docblock yet.

### textEntryReset

```c
void textEntryReset(void);
```

No docblock yet.

### screenLoadImage6

```c
void screenLoadImage6(void);
```

No docblock yet.

### screenDraw09Menu

```c
void screenDraw09Menu(s32 index);
```

No docblock yet.

### loadRomSpan

```c
static inline s32 loadRomSpan(u8 *start, u8 *end, u8 *dst);
```

No docblock yet.

### screenRunLoop

```c
s32 screenRunLoop(void);
```

No docblock yet.

### passwordApplyProgress

```c
void passwordApplyProgress(void);
```

No docblock yet.

### menuHandleCodeEntryInput

```c
s32 menuHandleCodeEntryInput(void);
```

No docblock yet.

### passwordEncode

```c
void passwordEncode(u32 arg0, u8 *arg1);
```

No docblock yet.

### passwordDecode

```c
s32 passwordDecode(u8 *password, s32 *outValue);
```

No docblock yet.

### bitsToggleStride

```c
u32 bitsToggleStride(u32 arg0, s32 arg1, s32 arg2);
```

No docblock yet.

### bitsXorStrideTable

```c
u32 bitsXorStrideTable(u32 value);
```

No docblock yet.

### bitsXorStrideTableInverse

```c
u32 bitsXorStrideTableInverse(u32 value);
```

No docblock yet.

### passwordFormatForLevel

```c
void passwordFormatForLevel(s32 level, s32 score, s32 time, s32 mode, s32 flags, char *out);
```

No docblock yet.

### decodePassword

```c
static inline s32 decodePassword(unsigned char *password, u32 *outValue);
```

No docblock yet.

### unpropagateBitStrideTable

```c
static inline u32 unpropagateBitStrideTable(u32 value);
```

No docblock yet.

### passwordDecodeFields

```c
s32 passwordDecodeFields(unsigned char *code, s32 *level, s32 *stage, s32 *score, s32 *lives, s32 *mode);
```

No docblock yet.

---

## Related

- Uses: [mapped_data](../../../include/game/mapped_data.md), [sys_80076000](../../../include/game/sys_80076000.md), [bt_span_1000_code_800d1ad0](../../../include/shared/bt_span_1000_code_800d1ad0.md), [code_800e9538](../../../include/span_1000/code_800e9538.md)
- Used By: none
- Related Blobs: none
