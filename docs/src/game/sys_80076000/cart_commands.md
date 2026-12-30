<!-- cakeunbake:generated, do not edit by hand -->

[Prev](cart_boot.md) | [Up](../../../Home.md) | [Next](cart_transfer.md)

# cart_commands

Source: `src/game/sys_80076000/cart_commands.c`

## Data

None.

## Functions

### cartProbeMemorySize

```c
void cartProbeMemorySize(void);
```

No docblock yet.

### cartCommandServerLoop

```c
void cartCommandServerLoop(void);
```

No docblock yet.

### cartIssueCommand

```c
s32 cartIssueCommand(s32 command, s32 first, s32 second, s32 third);
```

No docblock yet.

### stringSize

```c
int stringSize(u8 *arg0);
```

No docblock yet.

### cartCommand101

```c
int cartCommand101(void);
```

No docblock yet.

### cartCommandString202

```c
s32 cartCommandString202(u8 *arg0, s32 arg1);
```

No docblock yet.

### cartCommandString303

```c
s32 cartCommandString303(u8 *arg0, s32 arg1, s32 unused);
```

No docblock yet.

### cartCommand404

```c
s32 cartCommand404(s32 arg0);
```

No docblock yet.

### cartReadViaCommand

```c
s32 cartReadViaCommand(s32 port, u32 destination, u32 length);
```

No docblock yet.

### cartWriteViaCommand

```c
s32 cartWriteViaCommand(s32 port, u32 source, u32 length);
```

No docblock yet.

### cartCommand707

```c
int cartCommand707(s32 arg0, s32 arg1, s32 arg2);
```

No docblock yet.

---

## Related

- Uses: [sys_80076000](../../../include/game/sys_80076000.md), [bt_records](../../../include/shared/bt_records.md)
- Used By: none
- Related Blobs: none
