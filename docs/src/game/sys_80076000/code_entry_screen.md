<!-- cakeunbake:generated, do not edit by hand -->

[Prev](cart_transfer.md) | [Up](../../../Home.md) | [Next](controller_buttons_held.md)

# code_entry_screen

Source: `src/game/sys_80076000/code_entry_screen.c`

## Data

None.

## Functions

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

### screenRunLoop

```c
s32 screenRunLoop(void);
```

No docblock yet.

### passwordApplyProgress

```c
void passwordApplyProgress(void);
```

Take the entered password: restore the progress it holds, or switch on the secret whose code it is.

### menuHandleCodeEntryInput

```c
s32 menuHandleCodeEntryInput(void);
```

No docblock yet.

### passwordEncode

```c
inline void passwordEncode(u32 arg0, u8 *arg1);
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
inline u32 bitsXorStrideTable(u32 value);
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

- Uses: [rom_span](../../../include/game/rom_span.md), [saved_settings](../../../include/game/saved_settings.md), [sys_80076000](../../../include/game/sys_80076000.md), [bt_span_1000_code_800d1ad0](../../../include/shared/bt_span_1000_code_800d1ad0.md)
- Used By: none
- Related Blobs: none
