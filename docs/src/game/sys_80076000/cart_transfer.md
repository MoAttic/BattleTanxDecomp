<!-- cakeunbake:generated, do not edit by hand -->

[Prev](cart_commands.md) | [Up](../../../Home.md) | [Next](controller_buttons_held.md)

# cart_transfer

Source: `src/game/sys_80076000/cart_transfer.c`

## Data

None.

## Functions

### cartDisableInterrupts

```c
int cartDisableInterrupts(void);
```

No docblock yet.

### cartRestoreInterrupts

```c
void cartRestoreInterrupts(int saved);
```

No docblock yet.

### cartWriteWord

```c
void cartWriteWord(u32 addr, s32 value);
```

No docblock yet.

### cartReadWord

```c
int cartReadWord(u32 address);
```

No docblock yet.

### cartDelay

```c
void cartDelay(s32 count);
```

No docblock yet.

### cartReadByte

```c
u8 cartReadByte(u32 address);
```

No docblock yet.

### cartReadBlock

```c
void cartReadBlock(u32 src, u8 *dst, u32 length);
```

No docblock yet.

### cartStoreByteInWord

```c
void cartStoreByteInWord(u32 address, u8 value);
```

No docblock yet.

### cartReadBlockAsWords

```c
void cartReadBlockAsWords(unsigned int src, unsigned int dst, unsigned int n);
```

No docblock yet.

### cartWriteByte

```c
void cartWriteByte(u32 address, u8 value);
```

No docblock yet.

### cartWriteBlock

```c
void cartWriteBlock(u32 dest, u8 *source, u32 length);
```

No docblock yet.

### cartFill

```c
void cartFill(u32 address, u8 value, u32 length);
```

No docblock yet.

### cartCopyBytes

```c
void cartCopyBytes(u32 dst, u32 src, unsigned int size);
```

No docblock yet.

### cartTransferRanges

```c
void cartTransferRanges(u32 mode);
```

No docblock yet.

### cartCopyCartImage

```c
void cartCopyCartImage(void);
```

No docblock yet.

---

## Related

- Uses: [sys_80076000](../../../include/game/sys_80076000.md), [bt_records](../../../include/shared/bt_records.md)
- Used By: none
- Related Blobs: none
